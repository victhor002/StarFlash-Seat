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
#include "pwm.h"
#include "soc_osal.h"
#include "tcxo.h"

#define BUZZER_TAG "[StarFlash-Seat] SF-028-01"
#define BUZZER_STACK_SIZE 4096U
#define BUZZER_PRIORITY 24U

/* HH-D01 J6-9 -> SSL VER.A BEEP. Avoid the GPIO09 boot strap. */
#define BUZZER_PIN GPIO_10
#define BUZZER_CHANNEL 2U
#define BUZZER_GROUP 1U
#define BUZZER_MODE PIN_MODE_1

/* WS63 pwm_port_clock_enable selects the 80 MHz PLL. The API reports 40 MHz. */
#define HALF_PERIOD_TICKS 14815U
#define BURST_CYCLES 324U
#define STOP_AFTER_MS 130U

static bool gpio_low(void)
{
    return uapi_pin_get_mode(BUZZER_PIN) == HAL_PIO_FUNC_GPIO &&
           uapi_pin_get_pull(BUZZER_PIN) == PIN_PULL_TYPE_DISABLE &&
           uapi_gpio_get_dir(BUZZER_PIN) == GPIO_DIRECTION_OUTPUT &&
           uapi_gpio_get_output_val(BUZZER_PIN) == GPIO_LEVEL_LOW;
}

static bool drive_low(void)
{
    /* V150 requires output enabled before a write. Attempt the write even on error. */
    errcode_t mode = uapi_pin_set_mode(BUZZER_PIN, HAL_PIO_FUNC_GPIO);
    errcode_t dir = uapi_gpio_set_dir(BUZZER_PIN, GPIO_DIRECTION_OUTPUT);
    errcode_t value = uapi_gpio_set_val(BUZZER_PIN, GPIO_LEVEL_LOW);
    return mode == ERRCODE_SUCC && dir == ERRCODE_SUCC && value == ERRCODE_SUCC && gpio_low();
}

static bool short_burst(void)
{
    const pwm_config_t config = {
        .low_time = HALF_PERIOD_TICKS,
        .high_time = HALF_PERIOD_TICKS,
        .offset_time = 0,
        .cycles = BURST_CYCLES,
        .repeat = false,
    };
    errcode_t status = uapi_pwm_open(BUZZER_CHANNEL, &config);
    if (status != ERRCODE_SUCC) {
        osal_printk(BUZZER_TAG " open failed rc=0x%x\r\n", (unsigned int)status);
        return false;
    }

    /* Keep the GPIO latch low while PWM owns the pad. No printing during the burst. */
    uint32_t start = (uint32_t)uapi_tcxo_get_ms();
    bool mux = uapi_pin_set_mode(BUZZER_PIN, BUZZER_MODE) == ERRCODE_SUCC &&
               uapi_pin_get_mode(BUZZER_PIN) == BUZZER_MODE;
    bool started = mux && uapi_pwm_start_group(BUZZER_GROUP) == ERRCODE_SUCC;
    if (started) {
        osal_msleep(STOP_AFTER_MS);
    }
    bool still_pwm = uapi_pin_get_mode(BUZZER_PIN) == BUZZER_MODE;
    errcode_t stop = uapi_pwm_stop_group(BUZZER_GROUP);
    bool low = drive_low();
    uint32_t end = (uint32_t)uapi_tcxo_get_ms();
    /* V151 close looks up the channel in the group, so clear the group last. */
    errcode_t close = uapi_pwm_close(BUZZER_CHANNEL);
    osal_printk(BUZZER_TAG " burst ms=%u..%u mux=%d started=%d held=%d stop=0x%x low=%d close=0x%x\r\n",
                start, end, mux, started, still_pwm, (unsigned int)stop, low, (unsigned int)close);
    return started && still_pwm && stop == ERRCODE_SUCC && low && close == ERRCODE_SUCC;
}

static int buzzer_task(void *arg)
{
    (void)arg;
    if (uapi_pin_get_mode(BUZZER_PIN) != HAL_PIO_FUNC_GPIO ||
        uapi_pin_set_pull(BUZZER_PIN, PIN_PULL_TYPE_DISABLE) != ERRCODE_SUCC || !drive_low()) {
        osal_printk(BUZZER_TAG " GPIO10 busy or setup failed\r\n");
        return -1;
    }
    osal_printk(BUZZER_TAG " ready pin=10 mode=1 ch=2 group=1 low=1 wait_ms=3000\r\n");
    osal_msleep(3000);
    if (!gpio_low() || uapi_pwm_init() != ERRCODE_SUCC) {
        osal_printk(BUZZER_TAG " pin changed or PWM init failed\r\n");
        return -1;
    }

    const uint8_t channel = BUZZER_CHANNEL;
    uint32_t reported = uapi_pwm_get_frequency(channel);
    osal_printk(BUZZER_TAG " api_hz=%u half_ticks=%u cycles=%u repeat=0\r\n",
                reported, HALF_PERIOD_TICKS, BURST_CYCLES);
    if (reported != 40000000U || !gpio_low()) {
        uapi_pwm_deinit();
        osal_printk(BUZZER_TAG " clock or pin check failed\r\n");
        return -1;
    }
    if (uapi_pwm_set_group(BUZZER_GROUP, &channel, 1) != ERRCODE_SUCC) {
        osal_printk(BUZZER_TAG " group busy\r\n");
        return -1;
    }
    bool ok = short_burst();
    errcode_t clear = uapi_pwm_clear_group(BUZZER_GROUP);
    uapi_pwm_deinit();
    osal_msleep(3000);
    bool low = gpio_low();
    ok = ok && clear == ERRCODE_SUCC && low;
    osal_printk(BUZZER_TAG " done ms=%u clear=0x%x low=%d ok=%d\r\n",
                (uint32_t)uapi_tcxo_get_ms(), (unsigned int)clear, low, ok);
    return ok ? 0 : -1;
}

static void starflash_buzzer_entry(void)
{
    /* app_run executes before osKernelStart. Defer scheduling until setup is complete. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(buzzer_task, NULL, "StarFlash", BUZZER_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(BUZZER_TAG " task creation failed\r\n");
        return;
    }

    int priority_status = osal_kthread_set_priority(task, BUZZER_PRIORITY);
    /* LiteOS creates a detached task. Only the OSAL handle needs releasing. */
    osal_kfree(task);
    osal_kthread_unlock();

    if (priority_status != OSAL_SUCCESS) {
        osal_printk(BUZZER_TAG " using default task priority\r\n");
    }
}

app_run(starflash_buzzer_entry);
