#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "app_init.h"
/* SDK chip_definitions.h tests undefined macros for other SoCs before CHIP_WS63. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include "gpio.h"
#pragma GCC diagnostic pop
#include "pinctrl.h"
#include "soc_osal.h"
#include "tcxo.h"

#define BUTTON_TAG "[StarFlash-Seat] SF-014-01"
#define BUTTON_STACK_SIZE 4096U
#define BUTTON_PRIORITY 24U
#define POLL_DELAY_MS 10U
#define DEBOUNCE_MS 30U
#define MIN_SAMPLES 3U
#define LONG_PRESS_MS 1000U
#define REPORT_MS 1000U
#define MAX_GAP_MS 80U

/* HH-D01 S2 shorts GPIO13 to ground. R18 provides the external pull-up. */
#define USER_PIN GPIO_13

typedef struct {
    gpio_level_t raw;
    uint32_t since_ms;
    uint32_t samples;
    bool ready;
    bool pressed;
    bool long_reported;
    uint32_t press_ms;
} button_state_t;

static bool input_configured(void)
{
    return uapi_pin_get_mode(USER_PIN) == HAL_PIO_FUNC_GPIO &&
           uapi_pin_get_pull(USER_PIN) == PIN_PULL_TYPE_DISABLE &&
           uapi_gpio_get_dir(USER_PIN) == GPIO_DIRECTION_INPUT;
}

static const char *button_sample(button_state_t *state, gpio_level_t level, uint32_t now)
{
    if (state->samples == 0 || level != state->raw) {
        state->raw = level;
        state->since_ms = now;
        state->samples = 1;
        return "RAW";
    }
    if (state->samples < MIN_SAMPLES) {
        state->samples++;
    }
    if (state->samples < MIN_SAMPLES || now - state->since_ms < DEBOUNCE_MS) {
        return NULL;
    }

    /* Require a stable release after reset, even if USER was held during boot. */
    if (!state->ready) {
        state->ready = level == GPIO_LEVEL_HIGH;
        return state->ready ? "READY" : NULL;
    }
    bool pressed = level == GPIO_LEVEL_LOW;
    if (pressed != state->pressed) {
        state->pressed = pressed;
        if (pressed) {
            state->press_ms = now;
            state->long_reported = false;
            return "PRESS";
        }
        return "RELEASE";
    }
    if (pressed && !state->long_reported && now - state->press_ms >= LONG_PRESS_MS) {
        state->long_reported = true;
        return "LONG";
    }
    return NULL;
}

static int button_task(void *arg)
{
    (void)arg;
    osal_printk(BUTTON_TAG " USER started pin=13 active=0 debounce_ms=%u long_ms=%u\r\n",
                DEBOUNCE_MS, LONG_PRESS_MS);
    /* main initializes PINCTRL, GPIO and TCXO before app_run. Disable output first. */
    if (uapi_gpio_set_dir(USER_PIN, GPIO_DIRECTION_INPUT) != ERRCODE_SUCC ||
        uapi_pin_set_pull(USER_PIN, PIN_PULL_TYPE_DISABLE) != ERRCODE_SUCC ||
        uapi_pin_set_mode(USER_PIN, HAL_PIO_FUNC_GPIO) != ERRCODE_SUCC || !input_configured()) {
        osal_printk(BUTTON_TAG " GPIO13 setup failed\r\n");
        return -1;
    }

    button_state_t state = {0};
    unsigned int sequence = 0;
    unsigned int poll = 0;
    uint32_t previous = (uint32_t)uapi_tcxo_get_ms();
    uint32_t last_report = previous;
    for (;;) {
        osal_msleep(POLL_DELAY_MS);
        if (!input_configured()) {
            osal_printk(BUTTON_TAG " GPIO13 configuration changed\r\n");
            return -1;
        }
        gpio_level_t level = uapi_gpio_get_val(USER_PIN);
        uint32_t now = (uint32_t)uapi_tcxo_get_ms();
        uint32_t gap = now - previous;
        previous = now;
        poll++;
        if (gap == 0 || gap > MAX_GAP_MS) {
            osal_printk(BUTTON_TAG " INVALID poll=%u ms=%u gap=%u\r\n", poll, now, gap);
            return -1;
        }
        const char *event = button_sample(&state, level, now);
        if (now - last_report >= REPORT_MS) {
            last_report = now;
            if (event == NULL) {
                event = "STATUS";
            }
        }
        if (event != NULL) {
            osal_printk(BUTTON_TAG " seq=%u poll=%u ms=%u raw=%u event=%s\r\n",
                        ++sequence, poll, now, (unsigned int)level, event);
        }
    }
    return 0;
}

static void starflash_button_entry(void)
{
    /* app_run executes before osKernelStart. Defer scheduling until setup is complete. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(button_task, NULL, "StarFlash", BUTTON_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(BUTTON_TAG " task creation failed\r\n");
        return;
    }

    int priority_status = osal_kthread_set_priority(task, BUTTON_PRIORITY);
    /* LiteOS creates a detached task. Only the OSAL handle needs releasing. */
    osal_kfree(task);
    osal_kthread_unlock();

    if (priority_status != OSAL_SUCCESS) {
        osal_printk(BUTTON_TAG " using default task priority\r\n");
    }
}

app_run(starflash_button_entry);
