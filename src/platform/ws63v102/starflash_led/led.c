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

#define LED_TAG "[StarFlash-Seat] SF-025-01"
#define LED_STACK_SIZE 4096U
#define LED_PRIORITY 24U
#define LED_INTERVAL_MS 1000U

/* HH-D01 GPIO07 drives the active-high RED input of the separate SSL board. */
#define LED_PIN GPIO_07

static bool output_configured(void)
{
    return uapi_pin_get_mode(LED_PIN) == HAL_PIO_FUNC_GPIO &&
           uapi_pin_get_pull(LED_PIN) == PIN_PULL_TYPE_DISABLE &&
           uapi_gpio_get_dir(LED_PIN) == GPIO_DIRECTION_OUTPUT;
}

static int led_task(void *arg)
{
    (void)arg;
    /* UART2 can claim GPIO07 at boot. Leave an active alternate function alone. */
    if (uapi_pin_get_mode(LED_PIN) != HAL_PIO_FUNC_GPIO) {
        osal_printk(LED_TAG " GPIO07 mux busy\r\n");
        return -1;
    }
    if (uapi_pin_set_pull(LED_PIN, PIN_PULL_TYPE_DISABLE) != ERRCODE_SUCC ||
        uapi_pin_set_mode(LED_PIN, HAL_PIO_FUNC_GPIO) != ERRCODE_SUCC ||
        uapi_gpio_set_dir(LED_PIN, GPIO_DIRECTION_OUTPUT) != ERRCODE_SUCC) {
        osal_printk(LED_TAG " GPIO07 setup failed\r\n");
        return -1;
    }

    /* V150 accepts writes only after enabling output. Start with RED off. */
    gpio_level_t level = GPIO_LEVEL_LOW;
    unsigned int sequence = 0;
    for (;;) {
        if (!output_configured()) {
            osal_printk(LED_TAG " GPIO07 configuration changed\r\n");
            return -1;
        }
        errcode_t status = uapi_gpio_set_val(LED_PIN, level);
        gpio_level_t readback = uapi_gpio_get_output_val(LED_PIN);
        if (status != ERRCODE_SUCC || readback != level) {
            osal_printk(LED_TAG " GPIO07 failed rc=0x%x cmd=%u reg=%u\r\n",
                        (unsigned int)status, (unsigned int)level, (unsigned int)readback);
            return -1;
        }
        uint32_t now = (uint32_t)uapi_tcxo_get_ms();
        if (sequence == 0) {
            osal_printk(LED_TAG " LED started pin=%u active=1 interval_ms=%u\r\n",
                        (unsigned int)LED_PIN, LED_INTERVAL_MS);
        }
        osal_printk(LED_TAG " LED seq=%u ms=%u cmd=%u reg=%u\r\n",
                    ++sequence, now, (unsigned int)level, (unsigned int)readback);
        osal_msleep(LED_INTERVAL_MS);
        level = level == GPIO_LEVEL_LOW ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW;
    }
}

static void starflash_led_entry(void)
{
    /* app_run executes before osKernelStart. Defer scheduling until setup is complete. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(led_task, NULL, "StarFlash", LED_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(LED_TAG " task creation failed\r\n");
        return;
    }

    int priority_status = osal_kthread_set_priority(task, LED_PRIORITY);
    /* LiteOS creates a detached task. Only the OSAL handle needs releasing. */
    osal_kfree(task);
    osal_kthread_unlock();

    if (priority_status != OSAL_SUCCESS) {
        osal_printk(LED_TAG " using default task priority\r\n");
    }
}

app_run(starflash_led_entry);
