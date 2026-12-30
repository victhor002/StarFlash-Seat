#include <stddef.h>

#include "adc.h"
#include "adc_porting.h"
#include "app_init.h"
#include "chip_core_irq.h"
#include "los_hwi.h"
#include "soc_osal.h"
#include "tcxo.h"

#define LDR_TAG "[StarFlash-Seat] SF-011-01"
/* Isolated DCL PHO_RES to HH-D01 IO10. The kit socket routes to a boot strap. */
#define LDR_CHANNEL ADC_CHANNEL_3
#define LDR_STACK_SIZE 4096U
#define LDR_PRIORITY 24U
#define SCAN_WINDOW_MS 20U
#define REPORT_DELAY_MS 500U
#define V154_FIFO_WORDS 2U
#define ADC_MIN_MV 300U
#define ADC_MAX_MV 3300U

typedef struct {
    unsigned int callbacks;
    unsigned int channel;
    unsigned int length;
    bool copied;
    uint32_t mv[V154_FIFO_WORDS];
} ldr_result_t;

/* V154 invokes the callback synchronously from channel disable, in this task. */
static ldr_result_t g_result;

static void ldr_callback(uint8_t channel, uint32_t *buffer, uint32_t length, bool *next)
{
    (void)next;
    g_result.callbacks++;
    g_result.channel = channel;
    g_result.length = length;
    if (channel != LDR_CHANNEL || buffer == NULL || length != V154_FIFO_WORDS) {
        return;
    }
    g_result.mv[0] = buffer[0];
    g_result.mv[1] = buffer[1];
    g_result.copied = true;
}

static bool in_measurement_range(uint32_t mv)
{
    return mv >= ADC_MIN_MV && mv <= ADC_MAX_MV;
}

static bool ldr_scan(unsigned int sequence)
{
    const adc_scan_config_t config = {0};
    UINT32 before = 0;
    UINT32 after = 0;
    g_result = (ldr_result_t){0};

    /* V154 power-on resets the ADC and drains hardware FIFO, but keeps its RAM slots. */
    uapi_adc_power_en(AFE_GADC_MODE, true);
    uint32_t start = (uint32_t)uapi_tcxo_get_ms();
    UINT32 irq_status = LOS_HwiRespCntGet(LSADC_IRQNR, &before);
    errcode_t status = uapi_adc_auto_scan_ch_enable(LDR_CHANNEL, config, ldr_callback);
    if (status != ERRCODE_SUCC) {
        uapi_adc_power_en(AFE_GADC_MODE, false);
        osal_printk(LDR_TAG " seq=%u ms=%u enable failed=0x%x\r\n", sequence, start, status);
        return false;
    }

    osal_msleep(SCAN_WINDOW_MS);
    irq_status |= LOS_HwiRespCntGet(LSADC_IRQNR, &after);
    status = uapi_adc_auto_scan_ch_disable(LDR_CHANNEL);
    uint32_t end = (uint32_t)uapi_tcxo_get_ms();
    if (status != ERRCODE_SUCC || uapi_adc_auto_scan_is_enabled()) {
        uapi_adc_auto_scan_disable();
        osal_printk(LDR_TAG " seq=%u ms=%u stop failed=0x%x\r\n", sequence, end, status);
        return false;
    }
    uapi_adc_power_en(AFE_GADC_MODE, false);

    /* A callback alone can replay both slots. IRQ activity is window-level evidence only. */
    UINT32 interrupts = after - before;
    if (irq_status != LOS_OK || interrupts == 0 || end == start ||
        g_result.callbacks != 1 || !g_result.copied) {
        osal_printk(LDR_TAG " seq=%u ms=%u dt=%u INVALID irq_rc=0x%x irq=%u cb=%u ch=%u n=%u\r\n",
            sequence, end, end - start, irq_status, interrupts, g_result.callbacks, g_result.channel, g_result.length);
        return true;
    }

    uint32_t first = g_result.mv[0];
    uint32_t second = g_result.mv[1];
    const char *range = in_measurement_range(first) && in_measurement_range(second) ? "IN" : "OUT";
    osal_printk(LDR_TAG " seq=%u ms=%u dt=%u irq=%u cb=1 ch=%u n=%u mV=%u,%u range=%s\r\n",
        sequence, end, end - start, interrupts, g_result.channel, g_result.length, first, second, range);
    return true;
}

static int ldr_task(void *arg)
{
    (void)arg;
    osal_printk(LDR_TAG " LDR started ch=%u irq=%u\r\n", (unsigned int)LDR_CHANNEL, (unsigned int)LSADC_IRQNR);
    errcode_t status = uapi_adc_init(ADC_CLOCK_NONE);
    if (status != ERRCODE_SUCC || uapi_adc_is_using()) {
        osal_printk(LDR_TAG " init failed or busy rc=0x%x\r\n", status);
        return OSAL_FAILURE;
    }
    /* Unlike V154 scan setup, open_channel propagates pin configuration errors. */
    status = uapi_adc_open_channel(LDR_CHANNEL);
    if (status != ERRCODE_SUCC) {
        osal_printk(LDR_TAG " open failed=0x%x\r\n", status);
        (void)uapi_adc_deinit();
        return OSAL_FAILURE;
    }
    unsigned int sequence = 0;
    while (ldr_scan(++sequence)) {
        osal_msleep(REPORT_DELAY_MS);
    }
    (void)uapi_adc_close_channel(LDR_CHANNEL);
    (void)uapi_adc_deinit();
    return OSAL_FAILURE;
}

static void starflash_ldr_entry(void)
{
    /* As in SF-007-01, app_run executes before osKernelStart. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(ldr_task, NULL, "StarFlash", LDR_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(LDR_TAG " task creation failed\r\n");
        return;
    }

    int priority_status = osal_kthread_set_priority(task, LDR_PRIORITY);
    osal_kfree(task);
    osal_kthread_unlock();
    if (priority_status != OSAL_SUCCESS) {
        osal_printk(LDR_TAG " using default task priority\r\n");
    }
}

app_run(starflash_ldr_entry);
