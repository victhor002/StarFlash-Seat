#include <stdbool.h>
#include <stddef.h>
#include "sf_fsr_load.h"
#include "bearpi_fsr.h"
#include "app_init.h"
#include "gpio.h"
#include "pinctrl.h"
#include "soc_osal.h"
#include "tcxo.h"

#if CONFIG_DEBUG_UART != 0 || CONFIG_DEBUG_UART_BAUDRATE != 115200 || defined(CONFIG_DYNAMIC_UART_ID_BINDDING)
#error "BearPi diagnostics require fixed UART0 at 115200"
#endif

#define FSR_PIN GPIO_10
#define POLL_SLEEP_MS 10U
#define REPORT_MS 1000U
#define STOP_AT_MS 120000U
#define STOP_MS 1500U
#define FAIL_AT_MS 125000U

typedef struct {
    uint64_t ms;
    unsigned seq;
    int raw;
    bool injected;
} Reading;

typedef struct {
    FsrLoad load;
    uint64_t last_valid;
    uint64_t report_ms;
    unsigned seq;
    unsigned high;
    unsigned low;
    unsigned errors;
    unsigned simulated;
    unsigned lost;
#ifdef SF_FSR_SLE
    uint64_t previous_ms;
    unsigned gaps[10];
    unsigned count;
    unsigned high_mask;
#endif
} Monitor;

static unsigned long readings;
static bool started;

static bool input_mode(void)
{
    return uapi_pin_get_mode(FSR_PIN) == HAL_PIO_FUNC_GPIO &&
           uapi_gpio_get_dir(FSR_PIN) == GPIO_DIRECTION_INPUT;
}

static bool configured(void)
{
    return input_mode() && uapi_pin_get_pull(FSR_PIN) == PIN_PULL_TYPE_UP;
}

static void show_pin(const char *stage)
{
    osal_printk("F pin=%u %s mode=%u dir=%u pull=%u ms=%llu\r\n", (unsigned)FSR_PIN, stage,
                (unsigned)uapi_pin_get_mode(FSR_PIN), (unsigned)uapi_gpio_get_dir(FSR_PIN),
                (unsigned)uapi_pin_get_pull(FSR_PIN), (unsigned long long)uapi_tcxo_get_ms());
}

static bool prepare_pin(void)
{
    /* hw_init already initialized GPIO. Never take a pin from another function or output. */
    show_pin("before");
    if (!input_mode()) {
        return false;
    }
    errcode_t rc = uapi_gpio_set_dir(FSR_PIN, GPIO_DIRECTION_INPUT);
    osal_printk("F input rc=%u\r\n", (unsigned)rc);
    if (rc != ERRCODE_SUCC) {
        return false;
    }
    rc = uapi_pin_set_pull(FSR_PIN, PIN_PULL_TYPE_UP);
    osal_printk("F pull_up rc=%u\r\n", (unsigned)rc);
    show_pin("after");
    return rc == ERRCODE_SUCC && configured();
}

static int sample_task(void *arg)
{
    (void)arg;
    if (!started) {
        return 0;
    }
#ifndef SF_FSR_SLE
    uint64_t start = uapi_tcxo_get_ms();
    bool paused = false;
    bool failed = false;
#endif
    unsigned seq = 0;
    for (;;) {
        osal_msleep(POLL_SLEEP_MS);
#ifndef SF_FSR_SLE
        uint64_t now = uapi_tcxo_get_ms();
        if (!paused && now - start >= STOP_AT_MS) {
            paused = true;
            osal_printk("F inject=stop ms=%llu\r\n", (unsigned long long)now);
            osal_msleep(STOP_MS);
            osal_printk("F inject=resume ms=%llu\r\n", (unsigned long long)uapi_tcxo_get_ms());
        }
#endif
        Reading sample = {.seq = ++seq, .raw = -1};
        bool ok = configured();
        sample.ms = uapi_tcxo_get_ms();
#ifndef SF_FSR_SLE
        if (ok && !failed && sample.ms - start >= FAIL_AT_MS) {
            sample.injected = true;
            failed = true;
        }
#endif
        if (ok && !sample.injected) {
            sample.raw = (int)uapi_gpio_get_val(FSR_PIN);
        }
        if (osal_msg_queue_write_copy(readings, &sample, sizeof(sample), 0) != OSAL_SUCCESS) {
            osal_printk("F drop seq=%u\r\n", seq);
            osal_msleep(100U);
        }
        if (!ok) {
            show_pin("config_lost");
            osal_printk("F stopped config_lost UNKNOWN\r\n");
            return 0;
        }
    }
    return 0;
}

static const char *load_name(SeatLoad load)
{
    switch (load) {
        case SF_LOAD_EMPTY: return "EMPTY";
        case SF_LOAD_PRESENT: return "PRESENT";
        default: return "UNKNOWN";
    }
}

static const char *result(const FsrLoad *load)
{
    return load->status == SF_FSR_READY ? load_name(load->stable) : "UNKNOWN";
}

#ifdef SF_FSR_SLE
/* Bit 0 is the oldest level. The first gap after boot is zero. */
static void report_batch(Monitor *monitor, const Reading *sample)
{
    unsigned index = monitor->count;
    monitor->gaps[index] = monitor->previous_ms ? (unsigned)(sample->ms - monitor->previous_ms) : 0;
    monitor->previous_ms = sample->ms;
    if (sample->raw == 1) {
        monitor->high_mask |= 1U << index;
    }
    monitor->count++;
    if (monitor->count == 10) {
        const unsigned *g = monitor->gaps;
        osal_printk("B %u %llu %u %u %u %u %u %u %u %u %u %u %u\r\n",
                    sample->seq, (unsigned long long)sample->ms, monitor->high_mask,
                    g[0], g[1], g[2], g[3], g[4], g[5], g[6], g[7], g[8], g[9]);
        monitor->count = 0;
        monitor->high_mask = 0;
    }
}
#endif

/* Only the monitor owns FsrLoad. A queue timeout never refreshes a sample. */
static void observe(Monitor *monitor, const Reading *sample, uint64_t now)
{
    FsrLoad *load = &monitor->load;
    FsrStatus before = load->status;
    SeatLoad previous = load->candidate;
    const char *reason = NULL;
    if (sample == NULL) {
        sf_fsr_check(load, now);
        if (load->status == SF_FSR_LOST && before != SF_FSR_LOST) {
            reason = "expired";
        }
    } else {
        int raw = sample->raw;
        if (sample->injected) {
            monitor->simulated++;
            reason = "inject_error";
        } else if (raw == 1) {
            monitor->high++;
        } else if (raw == 0) {
            monitor->low++;
        } else {
            monitor->errors++;
            reason = "read_error";
        }
        if (sample->seq != monitor->seq + 1U) {
            reason = "missing";
            raw = -1;
        }
        monitor->seq = sample->seq;
        sf_fsr_update(load, raw, sample->ms, now);
        if (load->status == SF_FSR_LOST) {
            if (reason == NULL && before != SF_FSR_LOST) {
                reason = "timing";
            }
        } else {
            monitor->last_valid = load->measured_ms;
            if (before == SF_FSR_LOST) {
                reason = "rebuild";
            } else if (load->candidate != previous) {
                reason = "candidate";
            } else if (before != load->status) {
                reason = "stable";
            }
        }
#ifdef SF_FSR_SLE
        report_batch(monitor, sample);
#else
        osal_printk("S %u %llu %d %u\r\n", sample->seq, (unsigned long long)sample->ms,
                    sample->raw, (unsigned)load->status);
#endif
    }
    if (load->status == SF_FSR_LOST && before != SF_FSR_LOST) {
        monitor->lost++;
    }
    if (reason != NULL) {
        osal_printk("F ms=%llu seq=%u %s load=%s cand=%s run=%llu last=%llu\r\n",
                    (unsigned long long)now, monitor->seq, reason, result(load), load_name(load->candidate),
                    (unsigned long long)(load->measured_ms - load->since_ms),
                    (unsigned long long)monitor->last_valid);
    }
    if (now - monitor->report_ms >= REPORT_MS) {
        monitor->report_ms = now;
        osal_printk("H ms=%llu seq=%u hi=%u lo=%u err=%u sim=%u lost=%u load=%s last=%llu\r\n",
                    (unsigned long long)now, monitor->seq, monitor->high, monitor->low, monitor->errors,
                    monitor->simulated, monitor->lost, result(load), (unsigned long long)monitor->last_valid);
    }
}

static int monitor_task(void *arg)
{
    (void)arg;
    Monitor monitor = {0};
    unsigned ticks = (unsigned)osal_msecs_to_jiffies(40U);
    while (started) {
        Reading sample;
        unsigned size = sizeof(sample);
        int rc = osal_msg_queue_read_copy(readings, &sample, &size, ticks);
        bool received = rc == OSAL_SUCCESS && size == sizeof(sample);
        observe(&monitor, received ? &sample : NULL, uapi_tcxo_get_ms());
        if (!received) {
            osal_msleep(POLL_SLEEP_MS);
        }
    }
    return 0;
}

static bool create_task(osal_kthread_handler handler, const char *name, unsigned priority)
{
    osal_task *task = osal_kthread_create(handler, NULL, name, 4096U);
    if (task == NULL) {
        osal_printk("F create failed %s\r\n", name);
        return false;
    }
    int rc = osal_kthread_set_priority(task, priority);
    osal_kfree(task);
    osal_printk("F %s priority=%u rc=%d\r\n", name, priority, rc);
    return rc == OSAL_SUCCESS;
}

bool bearpi_fsr_start(void)
{
#ifdef SF_FSR_SLE
    osal_printk("F sdk=%s mode=GPIO_SLE UNKNOWN batch=10\r\n", SDK_VERSION);
#else
    osal_printk("SF-D5-BEARPI-FSR-01 sdk=%s mode=GPIO_DIAG UNKNOWN stop_ms=%u fail_ms=%u\r\n",
                SDK_VERSION, STOP_AT_MS, FAIL_AT_MS);
#endif
    if (!prepare_pin()) {
        osal_printk("F stopped init_failed UNKNOWN\r\n");
        return false;
    }
    if (osal_msg_queue_create(NULL, 8, &readings, 0, sizeof(Reading)) != OSAL_SUCCESS) {
        osal_printk("F stopped queue_failed UNKNOWN\r\n");
        return false;
    }
    osal_kthread_lock();
    started = create_task(monitor_task, "FsrCheck", 24) && create_task(sample_task, "FsrRead", 25);
    osal_kthread_unlock();
    if (!started) {
        osal_msg_queue_delete(readings);
        osal_printk("F stopped task_failed UNKNOWN\r\n");
    }
    return started;
}

#ifndef SF_FSR_SLE
static void bearpi_fsr_entry(void)
{
    (void)bearpi_fsr_start();
}

app_run(bearpi_fsr_entry);
#endif
