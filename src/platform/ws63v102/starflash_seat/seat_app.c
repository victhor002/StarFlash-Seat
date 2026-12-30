#include <stddef.h>
#include "seat_flow.h"
#include "app_init.h"
/* chip_definitions.h tests undefined macros for other SoCs before CHIP_WS63. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include "gpio.h"
#pragma GCC diagnostic pop
#include "pinctrl.h"
#include "soc_osal.h"
#include "tcxo.h"

#define TAG "[StarFlash-Seat] SF-D2-01 SIMULATED "
#define USER_PIN GPIO_13
#define STACK_BYTES 4096U

/* Verify the actual product ABI with the SDK C99 compiler. */
typedef char CheckQueueId[sizeof(unsigned long) == 4 ? 1 : -1];
typedef char CheckEventSize[sizeof(SeatEvent) == 48 ? 1 : -1];
typedef char CheckMessageSize[sizeof(SeatMessage) == 72 ? 1 : -1];

static unsigned long queue_id;
static osal_semaphore clock_wake;
static osal_timer clock_timer;
static osal_mutex shared_lock;
static SeatSnapshot published;
static SeatSimulation simulation;
static bool started;

static const char *const sources[] = {"USER", "SIMULATED", "TIMER", "IDLE"};
static const char *const loads[] = {"UNKNOWN", "EMPTY", "PRESENT"};

static bool write_message(SeatMessage *message)
{
    return osal_msg_queue_write_copy(queue_id, message, sizeof(*message), 0) == OSAL_SUCCESS;
}

static bool post(SeatProducer *producer, SeatSource source, SeatEvent event, uint64_t now)
{
    if (!seat_post(producer, source, event, now, write_message)) {
        osal_printk(TAG "ms=%llu src=%s id=%llu write_failed drops=%u\r\n",
                    (unsigned long long)now, sources[source], (unsigned long long)producer->attempts,
                    (unsigned int)producer->dropped);
        return false;
    }
    return true;
}

static void report(const SeatMessage *msg, const SeatSnapshot *view, SeatState before,
                   uint64_t now, bool accepted, unsigned int rejected)
{
    static const char *const states[] = {"OFFLINE", "FREE", "RESERVED", "OCCUPIED", "TEMP_LEAVE", "ABNORMAL"};
    static const char *const events[] = {
        "SAMPLE", "DATA_LOST", "RESERVE", "CHECK_IN", "LEAVE", "ACKNOWLEDGE", "TIMEOUT", "TICK"
    };
    static const char *const reasons[] = {
        "STARTUP", "DATA_LOST", "DATA_STALE", "DATA_READY", "BOOKED", "CHECKED_IN", "SEATED",
        "LEAVE_REQUESTED", "AUTO_LEAVE", "RETURNED", "RESERVATION_EXPIRED", "LEAVE_EXPIRED",
        "UNAUTHORIZED_LOAD", "UNEXPECTED_EMPTY", "ABNORMAL_CLEARED"
    };
    uint64_t deadline = view->timer.deadline_ms;
    unsigned int left = deadline > now ? (unsigned int)(deadline - now) : 0;
    const SeatEvent *event = &msg->event;
    const char *type = (unsigned int)event->type <= SF_EVENT_TICK ? events[event->type] : "INVALID";
    osal_printk(TAG "ms=%llu seq=%llu src=%s id=%llu at=%llu %s ok=%u load=%s %s->%s "
                "reason=%s left_ms=%u rejected=%u\r\n",
                (unsigned long long)now, (unsigned long long)event->sequence, sources[msg->source],
                (unsigned long long)msg->source_id, (unsigned long long)msg->captured_ms, type,
                (unsigned int)accepted, loads[view->load], states[before], states[view->state],
                reasons[view->reason], left, rejected);
}

static int Seat_Manager_Task(void *arg)
{
    (void)arg;
    SeatManager manager = {0};
    if (!started) {
        return -1;
    }
    if (!sf_seat_init(&manager.seat, &seat_demo_config)) {
        osal_printk(TAG "invalid seat config\r\n");
        return -1;
    }
    const SeatSnapshot *view = &manager.seat.snapshot;
    uint64_t idle_id = 0;
    uint64_t last_report = 0;
    unsigned int read_errors = 0;
    unsigned int wait_ticks = (unsigned int)osal_msecs_to_jiffies(2U * SEAT_TICK_MS);
    osal_printk(TAG "ms=%llu seq=0 OFFLINE reason=STARTUP\r\n", (unsigned long long)uapi_tcxo_get_ms());
    for (;;) {
        SeatMessage message = {0};
        unsigned int size = sizeof(message);
        int status = osal_msg_queue_read_copy(queue_id, &message, &size, wait_ticks);
        uint64_t now = uapi_tcxo_get_ms();
        if (status != OSAL_SUCCESS || size != sizeof(message) || (unsigned int)message.source >= SOURCE_COUNT) {
            /* OSAL combines timeout and read failure. Recheck both deadlines even with no producer. */
            osal_printk(TAG "ms=%llu read_miss=%u rc=%d size=%u\r\n",
                        (unsigned long long)now, ++read_errors, status, size);
            message = (SeatMessage){.source = IDLE_SOURCE, .source_id = ++idle_id,
                                    .captured_ms = now, .event.type = SF_EVENT_TICK};
        }
        SeatState before = view->state;
        SeatLoad previous = view->load;
        bool accepted = seat_consume(&manager, &message, now);
        if (osal_mutex_lock(&shared_lock) != OSAL_SUCCESS) {
            osal_printk(TAG "snapshot lock failed, manager stopped\r\n");
            return -1;
        }
        published = *view;
        osal_mutex_unlock(&shared_lock);
        if (!accepted || before != view->state || previous != view->load || message.source == USER_SOURCE ||
            message.event.type == SF_EVENT_DATA_LOST ||
            message.event.type == SF_EVENT_TIMEOUT || now - last_report >= 1000U) {
            report(&message, view, before, now, accepted, manager.rejected);
            last_report = now;
        }
        if (message.source == IDLE_SOURCE) {
            osal_msleep(SEAT_POLL_MS);
        }
    }
}

static bool user_configured(void)
{
    return uapi_pin_get_mode(USER_PIN) == HAL_PIO_FUNC_GPIO &&
           uapi_pin_get_pull(USER_PIN) == PIN_PULL_TYPE_DISABLE &&
           uapi_gpio_get_dir(USER_PIN) == GPIO_DIRECTION_INPUT;
}

static int button_task(void *arg)
{
    (void)arg;
    if (!started) {
        return -1;
    }
    SeatButton button = {0};
    SeatProducer producer = {0};
    uint64_t previous = uapi_tcxo_get_ms();
    for (;;) {
        osal_msleep(SEAT_POLL_MS);
        if (!user_configured()) {
            osal_printk(TAG "GPIO13 configuration changed, USER stopped\r\n");
            return -1;
        }
        bool pressed = uapi_gpio_get_val(USER_PIN) == GPIO_LEVEL_LOW;
        uint64_t now = uapi_tcxo_get_ms();
        uint64_t gap = now - previous;
        previous = now;
        if (gap == 0 || gap > SEAT_MAX_GAP_MS) {
            button = (SeatButton){0};
            osal_printk(TAG "USER gap=%llu rearm after release\r\n", (unsigned long long)gap);
            continue;
        }
        SeatInput input = seat_button_sample(&button, pressed, now);
        if (input == INPUT_NONE) {
            continue;
        }
        if (osal_mutex_lock(&shared_lock) != OSAL_SUCCESS) {
            osal_printk(TAG "USER lock failed\r\n");
            continue;
        }
        SeatState state = published.state;
        seat_sim_control(&simulation, input);
        SeatSimulation sim = simulation;
        osal_mutex_unlock(&shared_lock);
        SeatEvent event = {0};
        if (input != INPUT_ACTION) {
            osal_printk(TAG "ms=%llu USER load=%s paused=%u\r\n", (unsigned long long)now,
                        sim.loaded ? "PRESENT" : "EMPTY", (unsigned int)sim.paused);
        } else if (seat_button_action(state, &event)) {
            post(&producer, USER_SOURCE, event, now);
        } else {
            osal_printk(TAG "ms=%llu USER no action\r\n", (unsigned long long)now);
        }
    }
}

static int simulation_task(void *arg)
{
    (void)arg;
    if (!started) {
        return -1;
    }
    SeatProducer producer = {0};
    for (;;) {
        if (osal_mutex_lock(&shared_lock) != OSAL_SUCCESS) {
            osal_printk(TAG "simulation lock failed, sampling stopped\r\n");
            return -1;
        }
        SeatSimulation sim = simulation;
        uint64_t now = uapi_tcxo_get_ms();
        osal_mutex_unlock(&shared_lock);
        SeatEvent event;
        if (seat_sim_sample(sim, now, &event)) {
            post(&producer, SIM_SOURCE, event, now);
        }
        osal_msleep(SEAT_SAMPLE_MS);
    }
}

static void clock_callback(unsigned long data)
{
    (void)data;
    osal_sem_up(&clock_wake);
}

static int clock_task(void *arg)
{
    (void)arg;
    if (!started) {
        return -1;
    }
    SeatProducer producer = {0};
    uint64_t notified = 0;
    uint64_t previous = uapi_tcxo_get_ms();
    for (;;) {
        if (osal_timer_start(&clock_timer) != OSAL_SUCCESS) {
            osal_printk(TAG "clock start failed, sleep fallback\r\n");
            osal_msleep(SEAT_TICK_MS);
        } else if (osal_sem_down_timeout(&clock_wake, 2U * SEAT_TICK_MS) != OSAL_SUCCESS) {
            osal_printk(TAG "clock wake missed\r\n");
        }
        uint64_t now = uapi_tcxo_get_ms();
        if (now - previous < SEAT_TICK_MS / 2U) {
            continue;
        }
        previous = now;
        if (osal_mutex_lock(&shared_lock) != OSAL_SUCCESS) {
            osal_printk(TAG "clock lock failed\r\n");
            continue;
        }
        SeatTimer timer = published.timer;
        osal_mutex_unlock(&shared_lock);
        SeatEvent event = seat_clock_event(timer, now, notified);
        if (post(&producer, TIMER_SOURCE, event, now) && event.type == SF_EVENT_TIMEOUT) {
            notified = timer.started_sequence;
        }
    }
}

static void create_tasks(void)
{
    static const struct {
        const char *name;
        osal_kthread_handler entry;
        unsigned int priority;
    } tasks[] = {
        {"SeatManager", Seat_Manager_Task, 24}, {"SeatUser", button_task, 23},
        {"SeatSim", simulation_task, 25}, {"SeatClock", clock_task, 26}
    };
    const size_t task_count = sizeof(tasks) / sizeof(tasks[0]);
    size_t i = 0;
    const char *failure = "create";
    osal_kthread_lock();
    for (; i < task_count; ++i) {
        osal_task *task = osal_kthread_create(tasks[i].entry, NULL, tasks[i].name, STACK_BYTES);
        if (task == NULL) {
            break;
        }
        int result = osal_kthread_set_priority(task, tasks[i].priority);
        osal_kfree(task);
        if (result != OSAL_SUCCESS) {
            failure = "priority";
            break;
        }
    }
    started = i == task_count;
    osal_kthread_unlock();
    if (!started) {
        osal_printk(TAG "%s %s failed\r\n", tasks[i].name, failure);
        return;
    }
    for (i = 0; i < task_count; ++i) {
        osal_printk(TAG "%s OK stack=%u prio=%u\r\n", tasks[i].name, STACK_BYTES, tasks[i].priority);
    }
}

static void starflash_seat_entry(void)
{
    /* SF-007-01: app_run precedes osKernelStart. No worker may see partial setup. */
    const char *step = "GPIO13";
    if (uapi_gpio_set_dir(USER_PIN, GPIO_DIRECTION_INPUT) != ERRCODE_SUCC ||
        uapi_pin_set_pull(USER_PIN, PIN_PULL_TYPE_DISABLE) != ERRCODE_SUCC ||
        uapi_pin_set_mode(USER_PIN, HAL_PIO_FUNC_GPIO) != ERRCODE_SUCC || !user_configured()) {
        goto failed;
    }
    step = "queue";
    if (osal_msg_queue_create(NULL, SEAT_QUEUE_DEPTH, &queue_id, 0, sizeof(SeatMessage)) != OSAL_SUCCESS) {
        goto failed;
    }
    step = "mutex";
    if (osal_mutex_init(&shared_lock) != OSAL_SUCCESS) {
        goto release_queue;
    }
    step = "semaphore";
    if (osal_sem_init(&clock_wake, 0) != OSAL_SUCCESS) {
        goto release_mutex;
    }
    step = "timer";
    clock_timer.handler = clock_callback;
    clock_timer.interval = SEAT_TICK_MS;
    if (osal_timer_init(&clock_timer) != OSAL_SUCCESS) {
        goto release_sem;
    }
    step = "tasks";
    create_tasks();
    if (started) {
        osal_printk(TAG "init OK GPIO13 queue=%u bytes=%u sample_ms=%u tick_ms=%u\r\n",
                    SEAT_QUEUE_DEPTH, (unsigned int)sizeof(SeatMessage), SEAT_SAMPLE_MS, SEAT_TICK_MS);
        return;
    }
    /* Detached workers check started before accessing any released object. */
    (void)osal_timer_destroy(&clock_timer);
release_sem:
    osal_sem_destroy(&clock_wake);
release_mutex:
    osal_mutex_destroy(&shared_lock);
release_queue:
    osal_msg_queue_delete(queue_id);
failed:
    osal_printk(TAG "init failed at %s\r\n", step);
}

app_run(starflash_seat_entry);
