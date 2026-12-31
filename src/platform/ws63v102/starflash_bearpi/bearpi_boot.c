#include <stddef.h>
#include <stdint.h>

#include "app_init.h"
#include "soc_osal.h"

#define BOOT_TAG "SF-D5-BEARPI-02"
#define REPORT_MS 1000U
#define TASK_STACK_SIZE 4096U
#define TASK_PRIORITY 24U

#if CONFIG_DEBUG_UART != 0 || CONFIG_DEBUG_UART_BAUDRATE != 115200 || defined(CONFIG_DYNAMIC_UART_ID_BINDDING)
#error "BearPi boot probe requires fixed debug UART0 at 115200"
#endif

/* Count only while SRAM survives reset. The SDK's AON probe faults on RevA01. */
static volatile struct {
    uint32_t count;
    uint32_t inverse;
} boot_record __attribute__((section(".bearpi_boot")));

static unsigned int next_boot_count(void)
{
    uint32_t count = boot_record.count;
    if (boot_record.inverse != ~count || count == UINT32_MAX) {
        count = 0;
    }
    ++count;
    boot_record.count = count;
    boot_record.inverse = ~count;
    return count;
}

static int bearpi_task(void *arg)
{
    (void)arg;
    unsigned int sequence = 0;
    const unsigned long ticks_per_second = osal_msecs_to_jiffies(1000U);

    osal_printk(BOOT_TAG " start sdk=%s boot=%u\r\n", SDK_VERSION, next_boot_count());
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
