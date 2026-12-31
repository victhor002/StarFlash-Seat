#include <stddef.h>
#include <stdint.h>

#include "app_init.h"
#include "soc_osal.h"
#include "preserve.h"

#define BOOT_TAG "SF-D5-BEARPI-01"
#define REPORT_MS 1000U
#define TASK_STACK_SIZE 4096U
#define TASK_PRIORITY 24U

#if CONFIG_DEBUG_UART != 0 || CONFIG_DEBUG_UART_BAUDRATE != 115200 || defined(CONFIG_DYNAMIC_UART_ID_BINDDING)
#error "BearPi boot probe requires fixed debug UART0 at 115200"
#endif

static int bearpi_task(void *arg)
{
    (void)arg;
    unsigned int sequence = 0;
    const unsigned long ticks_per_second = osal_msecs_to_jiffies(1000U);

    /* This native target does not call show_reboot_info(). Count from the last cold boot. */
    system_boot_status_init();
    osal_printk(BOOT_TAG " start sdk=%s boot=%u\r\n", SDK_VERSION, get_cpu_utils_reset_count() + 1U);
    for (;;) {
        osal_msleep(REPORT_MS);
        unsigned int uptime = (unsigned int)(osal_get_jiffies() / ticks_per_second);
        osal_printk(BOOT_TAG " seq=%u uptime_s=%u\r\n", ++sequence, uptime);
    }
    return 0;
}

static void bearpi_entry(void)
{
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(bearpi_task, NULL, "BearPiBoot", TASK_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(BOOT_TAG " task creation failed\r\n");
        return;
    }

    int status = osal_kthread_set_priority(task, TASK_PRIORITY);
    osal_kfree(task);
    osal_kthread_unlock();
    if (status != OSAL_SUCCESS) {
        osal_printk(BOOT_TAG " using default task priority\r\n");
    }
}

app_run(bearpi_entry);
