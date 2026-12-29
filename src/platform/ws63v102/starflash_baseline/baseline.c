#include <stddef.h>

#include "app_init.h"
#include "soc_osal.h"

#define BASELINE_TAG "[StarFlash-Seat] SF-007-01"
#define HEARTBEAT_INTERVAL_MS 5000U
#define BASELINE_STACK_SIZE 4096U
#define BASELINE_PRIORITY 24U

static int baseline_task(void *arg)
{
    (void)arg;
    unsigned int sequence = 0;

    osal_printk(BASELINE_TAG " baseline started\r\n");
    for (;;) {
        osal_msleep(HEARTBEAT_INTERVAL_MS);
        osal_printk(BASELINE_TAG " heartbeat %u\r\n", ++sequence);
    }
    return 0;
}

static void starflash_baseline_entry(void)
{
    /* app_run executes before osKernelStart. Defer scheduling until setup is complete. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(baseline_task, NULL, "StarFlash", BASELINE_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(BASELINE_TAG " task creation failed\r\n");
        return;
    }

    int priority_status = osal_kthread_set_priority(task, BASELINE_PRIORITY);
    /* LiteOS creates a detached task. Only the OSAL handle needs releasing. */
    osal_kfree(task);
    osal_kthread_unlock();

    if (priority_status != OSAL_SUCCESS) {
        osal_printk(BASELINE_TAG " using default task priority\r\n");
    }
}

app_run(starflash_baseline_entry);
