/* Host simulation. Compile with the sdkv102 GPIO, pinctrl and TCXO headers. */
#include <assert.h>
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
#include "gpio.h"
#include "pinctrl.h"
#include "tcxo.h"

#define APP_INIT_H
#define __SOC_OSAL_H__
#define CONFIG_DEBUG_UART 0
#define CONFIG_DEBUG_UART_BAUDRATE 115200
#define SDK_VERSION "host"
#define OSAL_SUCCESS 0
#define app_run(fn) static void (*entry)(void) = fn
#define osal_printk printf

typedef int (*osal_kthread_handler)(void *);
typedef int osal_task;
static osal_task task;
static unsigned created, deleted, fail_create;
static pin_mode_t mode;
static gpio_direction_t direction;
static pin_pull_t pull;
static errcode_t dir_rc, pull_rc;
static uint64_t clock_ms;
static jmp_buf done;
static unsigned samples, injected, stops;

uint64_t uapi_tcxo_get_ms(void) { return clock_ms; }
pin_mode_t uapi_pin_get_mode(pin_t pin) { assert(pin == GPIO_10); return mode; }
pin_pull_t uapi_pin_get_pull(pin_t pin) { assert(pin == GPIO_10); return pull; }
gpio_direction_t uapi_gpio_get_dir(pin_t pin) { assert(pin == GPIO_10); return direction; }
gpio_level_t uapi_gpio_get_val(pin_t pin) { assert(pin == GPIO_10); return GPIO_LEVEL_HIGH; }
errcode_t uapi_gpio_set_dir(pin_t pin, gpio_direction_t dir)
{
    assert(pin == GPIO_10 && dir == GPIO_DIRECTION_INPUT);
    return dir_rc;
}
errcode_t uapi_pin_set_pull(pin_t pin, pin_pull_t value)
{
    assert(pin == GPIO_10 && value == PIN_PULL_TYPE_UP);
    if (!pull_rc) {
        pull = value;
    }
    return pull_rc;
}
static void osal_kthread_lock(void) {}
static void osal_kthread_unlock(void) {}
static void osal_kfree(osal_task *t) { assert(t == &task); }
static osal_task *osal_kthread_create(osal_kthread_handler fn, void *arg, const char *name, unsigned size)
{
    assert(fn && !arg && name && size == 4096);
    return ++created == fail_create ? NULL : &task;
}
static int osal_kthread_set_priority(osal_task *t, unsigned priority)
{
    assert(t && (priority == 24 || priority == 25));
    return 0;
}
static int osal_msg_queue_create(const char *name, unsigned depth, unsigned long *id, unsigned flags, unsigned size)
{
    assert(!name && depth && !flags && size);
    *id = 1;
    return 0;
}
static void osal_msg_queue_delete(unsigned long id) { assert(id == 1); deleted++; }
static unsigned osal_msecs_to_jiffies(unsigned ms) { return ms / 10; }
static int osal_msg_queue_read_copy(unsigned long id, void *buf, unsigned *size, unsigned ticks)
{
    assert(id && buf && *size && ticks);
    clock_ms += ticks * 10;
    return -1;
}
static int osal_msg_queue_write_copy(unsigned long id, void *buf, unsigned size, unsigned ticks);
static void osal_msleep(unsigned ms)
{
    if (ms == 1500) {
        stops++;
    }
    clock_ms += ms == 10 ? 20 : ms;
    if (clock_ms > 126000) {
        longjmp(done, 1);
    }
}

#include "bearpi_fsr.c"

#ifdef SF_FSR_SLE
static void entry(void)
{
    assert(bearpi_fsr_start() == (fail_create == 0));
}
#endif

static int osal_msg_queue_write_copy(unsigned long id, void *buf, unsigned size, unsigned ticks)
{
    const Reading *sample = buf;
    assert(id == 1 && size == sizeof(*sample) && !ticks);
    assert(sample->seq == ++samples && sample->ms == clock_ms);
    if (sample->injected) {
        assert(sample->raw == -1 && clock_ms == FAIL_AT_MS);
        injected++;
    } else {
        assert(sample->raw == 1);
    }
    return 0;
}

static void platform(void)
{
    mode = PIN_MODE_2;
    assert(!prepare_pin());
    mode = PIN_MODE_0;
    direction = GPIO_DIRECTION_OUTPUT;
    assert(!prepare_pin());
    direction = GPIO_DIRECTION_INPUT;
    dir_rc = 1;
    assert(!prepare_pin());
    dir_rc = 0;
    pull_rc = 1;
    assert(!prepare_pin());
    pull_rc = 0;
    fail_create = 2;
    entry();
    assert(!started && deleted == 1);
    assert(sample_task(NULL) == 0 && monitor_task(NULL) == 0);
    created = 0;
    fail_create = 0;
    entry();
    assert(started && created == 2 && configured());
    if (setjmp(done) == 0) {
        sample_task(NULL);
        assert(0);
    }
#ifdef SF_FSR_SLE
    assert(stops == 0 && injected == 0 && samples == 6300);
#else
    assert(stops == 1 && injected == 1 && samples == 6225);
#endif
    pull = PIN_PULL_TYPE_DISABLE;
    assert(!configured());
}

static void feed(Monitor *m, int level, uint64_t ms)
{
    Reading sample = {.ms = ms, .raw = level, .seq = m->seq + 1};
    observe(m, &sample, ms);
}

static void timing(void)
{
    Monitor m = {0};
    uint64_t base = (uint64_t)UINT32_MAX - 200;
    assert(strcmp(result(&m.load), "UNKNOWN") == 0);
    for (unsigned t = 0; t < 400; t += 20) {
        feed(&m, 0, base + t);
        assert(m.load.status == SF_FSR_WAITING);
    }
    feed(&m, 0, base + 400);
    assert(strcmp(result(&m.load), "PRESENT") == 0);
    feed(&m, 1, base + 423);
    assert(m.load.stable == SF_LOAD_PRESENT && strcmp(result(&m.load), "UNKNOWN") == 0);
    feed(&m, 1, base + 503);
    feed(&m, 1, base + 582);
    assert(m.load.status == SF_FSR_WAITING);
    feed(&m, 1, base + 583);
    assert(strcmp(result(&m.load), "EMPTY") == 0);
    observe(&m, NULL, base + 663);
    assert(m.load.status == SF_FSR_READY && m.last_valid == base + 583);
    observe(&m, NULL, base + 664);
    observe(&m, NULL, base + 1700);
    assert(m.lost == 1 && m.load.status == SF_FSR_LOST && m.last_valid == base + 583);
    for (unsigned t = 0; t <= 400; t += 20) {
        feed(&m, 0, base + 1800 + t);
        assert(m.load.status == (t < 400 ? SF_FSR_WAITING : SF_FSR_READY));
    }
    feed(&m, -1, base + 2220);
    assert(m.errors == 1 && m.lost == 2 && m.load.stable == SF_LOAD_UNKNOWN);
    feed(&m, 1, base + 2240);
    Reading fault = {.seq = m.seq + 1, .ms = base + 2260, .raw = -1, .injected = true};
    observe(&m, &fault, fault.ms);
    assert(m.errors == 1 && m.simulated == 1 && m.lost == 3);
    feed(&m, 1, base + 2280);
    Reading gap = {.seq = m.seq + 2, .ms = base + 2300, .raw = 1};
    observe(&m, &gap, gap.ms);
    assert(m.lost == 4 && m.last_valid == base + 2280);
    feed(&m, 1, base + 2320);
    feed(&m, 1, base + 2401);
    assert(m.lost == 5);
    feed(&m, 0, base + 2421);
    Reading late = {.seq = m.seq + 1, .ms = base + 2441, .raw = 0};
    observe(&m, &late, late.ms + 81);
    assert(m.lost == 6 && m.last_valid == base + 2421);
    feed(&m, 0, base + 2600);
    feed(&m, 0, 5);
    assert(m.load.status == SF_FSR_LOST && m.lost == 7);
}

int main(void)
{
    platform();
    timing();
#ifdef SF_FSR_SLE
    Monitor batch = {0};
    for (unsigned i = 0; i < 9; i++) {
        feed(&batch, i % 2, 100 + i * 20);
    }
    assert(batch.count == 9 && batch.high_mask == 0xAA);
    assert(batch.gaps[0] == 0 && batch.gaps[8] == 20);
    feed(&batch, 1, 280);
    assert(batch.count == 0 && batch.high_mask == 0);
    feed(&batch, 0, 301);
    assert(batch.gaps[0] == 21 && batch.count == 1);
    puts("PASS BearPi GPIO with SLE, continuous sampling and batch boundaries");
#else
    puts("PASS BearPi GPIO, task startup, pause, error, freshness, recovery and wrap");
#endif
    return 0;
}
