#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "app_init.h"
/* SDK chip_definitions.h checks other SoC macros before CHIP_WS63. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include "gpio.h"
#pragma GCC diagnostic pop
#include "pinctrl.h"
#include "soc_osal.h"
#include "tcxo.h"

#define TAG "[StarFlash-Seat] SF-D3-GPIO-01 FSR_DIGITAL"
#define FSR_PIN GPIO_10
#define STACK_BYTES 4096U
#define TASK_PRIORITY 24U

/* Initial bench settings for observing a finger press, pending board measurements. */
#define POLL_MS 10U
#define MIN_SAMPLES 3U
#define CONFIRM_MS 30U
#define MAX_GAP_MS 80U
#define REPORT_MS 1000U

typedef enum { FSR_UNKNOWN, FSR_PRESSED, FSR_RELEASED } fsr_state_t;

typedef struct {
    gpio_level_t raw;
    unsigned int samples;
    uint64_t since_ms;
    fsr_state_t stable;
} fsr_input_t;

static bool input_configured(void)
{
    return uapi_pin_get_mode(FSR_PIN) == HAL_PIO_FUNC_GPIO &&
           uapi_pin_get_pull(FSR_PIN) == PIN_PULL_TYPE_UP &&
           uapi_gpio_get_dir(FSR_PIN) == GPIO_DIRECTION_INPUT;
}

static bool update_input(fsr_input_t *input, gpio_level_t level, uint64_t now)
{
    if (input->samples == 0 || level != input->raw) {
        input->raw = level;
        input->since_ms = now;
        input->samples = 1;
        return false;
    }
    if (input->samples < MIN_SAMPLES) {
        input->samples++;
    }
    if (input->samples < MIN_SAMPLES || now - input->since_ms < CONFIRM_MS) {
        return false;
    }

    /* A finger may already be pressing the film at startup. */
    fsr_state_t next = level == GPIO_LEVEL_LOW ? FSR_PRESSED : FSR_RELEASED;
    if (input->stable == next) {
        return false;
    }
    input->stable = next;
    return true;
}

static int fsr_task(void *arg)
{
    (void)arg;
    /* Refuse a peripheral mux or active output, especially PWM2 on the same pad. */
    if (uapi_pin_get_mode(FSR_PIN) != HAL_PIO_FUNC_GPIO ||
        uapi_gpio_get_dir(FSR_PIN) != GPIO_DIRECTION_INPUT ||
        uapi_gpio_set_dir(FSR_PIN, GPIO_DIRECTION_INPUT) != ERRCODE_SUCC ||
        uapi_pin_set_pull(FSR_PIN, PIN_PULL_TYPE_UP) != ERRCODE_SUCC || !input_configured()) {
        osal_printk(TAG " GPIO10 busy or setup failed state=UNKNOWN stopped\r\n");
        return -1;
    }
    osal_printk(TAG " GPIO10 pull=UP active=0 poll_ms=%u min_samples=%u confirm_ms=%u max_gap_ms=%u\r\n",
                POLL_MS, MIN_SAMPLES, CONFIRM_MS, MAX_GAP_MS);

    static const char *const states[] = {"UNKNOWN", "PRESSED", "RELEASED"};
    fsr_input_t input = {0};
    unsigned int poll = 0;
    unsigned int edges = 0;
    unsigned int gaps = 0;
    uint64_t previous = uapi_tcxo_get_ms();
    uint64_t last_report = previous;
    for (;;) {
        osal_msleep(POLL_MS);
        if (!input_configured()) {
            osal_printk(TAG " GPIO10 configuration changed state=UNKNOWN stopped\r\n");
            return -1;
        }
        gpio_level_t level = uapi_gpio_get_val(FSR_PIN);
        uint64_t now = uapi_tcxo_get_ms();
        poll++;
        if (now <= previous || (level != GPIO_LEVEL_LOW && level != GPIO_LEVEL_HIGH)) {
            osal_printk(TAG " poll=%u ms=%llu invalid sample state=UNKNOWN stopped\r\n",
                        poll, (unsigned long long)now);
            return -1;
        }
        uint64_t gap = now - previous;
        previous = now;
        if (gap > MAX_GAP_MS) {
            /* Never join samples across a pause. This read starts a fresh window. */
            input = (fsr_input_t){0};
            gaps++;
        }
        if (input.samples != 0 && level != input.raw) {
            edges++;
        }
        bool changed = update_input(&input, level, now);
        if (changed || gap > MAX_GAP_MS || now - last_report >= REPORT_MS) {
            const char *event = changed ? "STABLE" : "STATUS";
            if (gap > MAX_GAP_MS) {
                event = "GAP";
            }
            osal_printk(TAG " poll=%u ms=%llu gap=%llu raw=%u edges=%u run_ms=%llu event=%s state=%s gaps=%u\r\n",
                        poll, (unsigned long long)now, (unsigned long long)gap, (unsigned int)level, edges,
                        (unsigned long long)(now - input.since_ms), event, states[input.stable], gaps);
            last_report = now;
        }
    }
    return 0;
}

static void starflash_fsr_gpio_entry(void)
{
    /* app_run precedes osKernelStart. Follow the SF-007-01 scheduler guard. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(fsr_task, NULL, "SeatFSR", STACK_BYTES);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(TAG " task creation failed\r\n");
        return;
    }
    int status = osal_kthread_set_priority(task, TASK_PRIORITY);
    osal_kfree(task);
    osal_kthread_unlock();
    if (status != OSAL_SUCCESS) {
        osal_printk(TAG " using default task priority\r\n");
    }
}

app_run(starflash_fsr_gpio_entry);
