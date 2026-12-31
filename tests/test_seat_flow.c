#include "seat_flow.h"

#include <assert.h>
#include <stdio.h>

#ifdef NDEBUG
#error "The host tests require assertions"
#endif

/* 同一投递、消费入口。用有界值拷贝 FIFO 模拟 OSAL，时间由每个场景明确推进。 */
static struct {
    SeatMessage queue[SEAT_QUEUE_DEPTH];
    unsigned int head;
    unsigned int count;
    SeatProducer producers[SOURCE_COUNT];
    SeatManager manager;
    SeatSimulation sim;
} run;
static const SeatSnapshot *const view = &run.manager.seat.snapshot;

static bool write_copy(SeatMessage *message)
{
    if (run.count == SEAT_QUEUE_DEPTH) {
        return false;
    }
    run.queue[(run.head + run.count) % SEAT_QUEUE_DEPTH] = *message;
    run.count++;
    return true;
}

static bool post(SeatSource source, SeatEvent event, uint64_t now)
{
    return seat_post(&run.producers[source], source, event, now, write_copy);
}

static bool consume(uint64_t now)
{
    assert(run.count > 0);
    SeatMessage message = run.queue[run.head];
    run.head = (run.head + 1) % SEAT_QUEUE_DEPTH;
    run.count--;
    uint64_t prior = view->last_sequence;
    bool applied = seat_consume(&run.manager, &message, now);
    assert(!applied || view->last_sequence == prior + 1);
    assert(view->node_online == (view->state != SF_OFFLINE));
    return applied;
}

static bool send(SeatSource source, SeatEvent event, uint64_t now)
{
    assert(post(source, event, now));
    return consume(now);
}

static void sample(uint64_t now)
{
    SeatEvent event;
    assert(seat_sim_sample(run.sim, now, &event));
    assert(send(SIM_SOURCE, event, now));
}

static void window(uint64_t start)
{
    sample(start);
    sample(start + SEAT_SAMPLE_MS);
    assert(view->load == SF_LOAD_UNKNOWN);
    sample(start + 2U * SEAT_SAMPLE_MS);
}

static void reset(uint64_t start)
{
    run.manager = (SeatManager){0};
    for (unsigned int i = 0; i < SOURCE_COUNT; ++i) {
        run.producers[i] = (SeatProducer){0};
    }
    run.sim = (SeatSimulation){0};
    assert(run.count == 0);
    assert(sf_seat_init(&run.manager.seat, &seat_demo_config));
    assert(view->state == SF_OFFLINE);
    window(start);
    assert(view->state == SF_FREE && view->reason == SF_DATA_READY);
}

static void press(uint64_t now)
{
    SeatEvent event = {0};
    assert(seat_button_action(view->state, &event));
    assert(send(USER_SOURCE, event, now));
}

static void book(void)
{
    reset(0);
    press(1000);
    assert(view->state == SF_RESERVED && view->timer.deadline_ms == 31000);
}

static void occupy(void)
{
    book();
    press(1250);
    assert(view->checked_in && view->timer.deadline_ms == 31000);
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(1500);
    assert(view->state == SF_OCCUPIED && view->reason == SF_SEATED);
}

static void leave(void)
{
    occupy();
    press(2500);
    assert(view->state == SF_TEMP_LEAVE && view->timer.deadline_ms == 22500);
    sample(2750);
    assert(!view->departed && view->state == SF_TEMP_LEAVE);
}

static void maintain(uint64_t until)
{
    for (uint64_t now = run.manager.seat.now_ms + SEAT_SAMPLE_MS; now <= until; now += SEAT_SAMPLE_MS) {
        sample(now);
    }
    assert(view->last_update_time == until);
}

static void clock_at(uint64_t now)
{
    SeatEvent event = seat_clock_event(view->timer, now, 0);
    assert(send(TIMER_SOURCE, event, now));
}

static void test_return(void)
{
    leave();
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(3000);
    assert(view->state == SF_TEMP_LEAVE && view->departed);
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(4000);
    assert(view->state == SF_OCCUPIED && view->reason == SF_RETURNED);
}

static void test_deadlines(void)
{
    book();
    press(2000);
    maintain(30750);
    clock_at(30999);
    assert(view->state == SF_RESERVED);
    clock_at(31000);
    assert(view->state == SF_FREE && view->reason == SF_RESERVATION_EXPIRED);
    leave();
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(3000);
    maintain(22250);
    clock_at(22501);
    assert(view->state == SF_FREE && view->reason == SF_LEAVE_EXPIRED);
    leave();
    maintain(22250);
    clock_at(22500);
    assert(view->state == SF_ABNORMAL && view->reason == SF_LEAVE_EXPIRED);
}

static void test_abnormal(void)
{
    reset(0);
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(1000);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNAUTHORIZED_LOAD);
    assert(!send(USER_SOURCE, (SeatEvent){.type = SF_EVENT_ACKNOWLEDGE}, 1600));
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(2000);
    press(2750);
    assert(view->state == SF_FREE);
    occupy();
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(3000);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNEXPECTED_EMPTY);
    press(3750);
    assert(view->state == SF_FREE);
    book();
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(1500);
    assert(view->state == SF_ABNORMAL);
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(2500);
    press(3250);
    assert(view->state == SF_RESERVED && !view->checked_in && view->timer.deadline_ms == 31000);
}

static void test_pause(void)
{
    book();
    seat_sim_control(&run.sim, INPUT_PAUSE);
    SeatEvent event;
    assert(!seat_sim_sample(run.sim, 2000, &event));
    clock_at(3499);
    assert(view->state == SF_RESERVED);
    clock_at(3500);
    assert(view->state == SF_OFFLINE && view->last_online_state == SF_RESERVED);
    seat_sim_control(&run.sim, INPUT_PAUSE);
    window(4000);
    assert(view->state == SF_RESERVED && view->timer.deadline_ms == 31000);
    maintain(28000);
    clock_at(31000);
    assert(view->state == SF_OFFLINE && view->reason == SF_DATA_STALE);
    window(32000);
    assert(view->state == SF_FREE);
    leave();
    maintain(19500);
    clock_at(22500);
    assert(view->state == SF_OFFLINE && view->last_online_state == SF_TEMP_LEAVE);
    window(23000);
    assert(view->state == SF_ABNORMAL);
}

static void test_replay(void)
{
    book();
    assert(!send(FSR_SOURCE, (SeatEvent){.type = SF_EVENT_DATA_LOST}, 1001));
    assert(view->state == SF_RESERVED);
    book();
    SeatEvent action = {0};
    assert(seat_button_action(view->state, &action));
    assert(post(USER_SOURCE, action, 1200));
    SeatMessage replay = run.queue[run.head];
    assert(write_copy(&replay));
    assert(consume(1200) && view->checked_in);
    uint64_t sequence = view->last_sequence;
    assert(!consume(1250) && view->last_sequence == sequence && run.manager.rejected == 1);
    SeatTimer old = view->timer;
    seat_sim_control(&run.sim, INPUT_LOAD);
    window(1500);
    press(2500);
    assert(!send(TIMER_SOURCE, (SeatEvent){.type = SF_EVENT_TIMEOUT, .data.timeout = old}, 2600));
    assert(view->state == SF_TEMP_LEAVE && view->timer.started_sequence != old.started_sequence);
    assert(!send(USER_SOURCE, action, 2700));
    assert(run.manager.rejected == 3);
    book();
    assert(post(USER_SOURCE, action, 1200));
    assert(!consume(4200) && !view->checked_in);
    clock_at(4200);
    assert(view->state == SF_OFFLINE);
}

static void fill(uint64_t now)
{
    for (unsigned int i = 0; i < SEAT_QUEUE_DEPTH; ++i) {
        assert(post(TIMER_SOURCE, (SeatEvent){.type = SF_EVENT_TICK}, now));
    }
}

static void test_full(void)
{
    reset(0);
    fill(600);
    SeatEvent event;
    assert(seat_sim_sample(run.sim, 600, &event));
    assert(!post(SIM_SOURCE, event, 600));
    assert(!post(SIM_SOURCE, event, 650));
    assert(!post(USER_SOURCE, (SeatEvent){.type = SF_EVENT_RESERVE}, 600));
    assert(run.producers[SIM_SOURCE].dropped == 2 && run.producers[USER_SOURCE].dropped == 1);
    assert(consume(700));
    assert(seat_sim_sample(run.sim, 750, &event));
    assert(post(SIM_SOURCE, event, 750));
    while (run.count > 1) {
        assert(consume(750));
        assert(view->state == SF_FREE);
    }
    assert(consume(800) && view->state == SF_OFFLINE && view->reason == SF_DATA_LOST);
    window(1000);
    assert(view->state == SF_FREE);
    book();
    maintain(30750);
    fill(30999);
    SeatTimer timer = view->timer;
    event = seat_clock_event(timer, 31000, 0);
    assert(event.type == SF_EVENT_TIMEOUT && !post(TIMER_SOURCE, event, 31000));
    assert(run.producers[TIMER_SOURCE].dropped == 1);
    assert(consume(31001) && view->state == SF_FREE);
    while (run.count > 0) {
        assert(consume(31001));
    }
    assert(!send(TIMER_SOURCE, event, 31002));
    assert(seat_clock_event(timer, 31003, timer.started_sequence).type == SF_EVENT_TICK);
    book();
    maintain(30750);
    /* 旧超时占满队列，D1 不采用。新计时仍到期时，下一轮重投成功。 */
    SeatTimer old = view->timer;
    old.started_sequence++;
    for (unsigned int i = 0; i < SEAT_QUEUE_DEPTH; ++i) {
        assert(post(TIMER_SOURCE, (SeatEvent){.type = SF_EVENT_TIMEOUT, .data.timeout = old}, 30999));
    }
    event = seat_clock_event(view->timer, 31000, 0);
    assert(!post(TIMER_SOURCE, event, 31000));
    while (run.count > 0) {
        assert(!consume(31001));
    }
    assert(view->state == SF_RESERVED);
    event = seat_clock_event(view->timer, 31250, 0);
    assert(event.type == SF_EVENT_TIMEOUT && send(TIMER_SOURCE, event, 31250));
    assert(view->state == SF_FREE);
}

static void test_clock(void)
{
    uint64_t base = (uint64_t)UINT32_MAX - 1500U;
    reset(base);
    press(base + 1000);
    assert(view->timer.deadline_ms == base + 31000);
    SeatEvent event;
    assert(seat_sim_sample(run.sim, base + 1250, &event));
    assert(post(SIM_SOURCE, event, base + 1250));
    assert(consume(base + 2000));
    assert(view->last_update_time == base + 1250 && run.manager.seat.now_ms == base + 2000);
    assert(!send(SIM_SOURCE, event, base + 2100));
    assert(post(SIM_SOURCE, event, base + 2200));
    assert(!consume(base + 4250) && view->state == SF_OFFLINE);
    window(base + 5000);
    assert(view->state == SF_RESERVED);
    maintain(base + 30750);
    assert(send(IDLE_SOURCE, (SeatEvent){.type = SF_EVENT_TICK}, base + 31000));
    assert(view->state == SF_FREE);
}

static SeatInput level(SeatButton *button, bool pressed, uint64_t start)
{
    assert(seat_button_sample(button, pressed, start) == INPUT_NONE);
    assert(seat_button_sample(button, pressed, start + 20) == INPUT_NONE);
    return seat_button_sample(button, pressed, start + 40);
}

static void test_button(void)
{
    SeatButton button = {0};
    assert(level(&button, true, 0) == INPUT_NONE);
    assert(level(&button, false, 4000) == INPUT_NONE);
    assert(seat_button_sample(&button, true, 4100) == INPUT_NONE);
    assert(level(&button, false, 4120) == INPUT_NONE);
    const unsigned int durations[] = {200, 999, 1000, 2999, 3000, 4500};
    const SeatInput expected[] = {INPUT_ACTION, INPUT_ACTION, INPUT_LOAD, INPUT_LOAD, INPUT_PAUSE, INPUT_PAUSE};
    uint64_t now = (uint64_t)UINT32_MAX - 100;
    for (unsigned int i = 0; i < sizeof(durations) / sizeof(durations[0]); ++i) {
        assert(level(&button, true, now) == INPUT_NONE);
        for (unsigned int t = 60; t < durations[i]; t += 20) {
            assert(seat_button_sample(&button, true, now + t) == INPUT_NONE);
        }
        assert(level(&button, false, now + durations[i]) == expected[i]);
        assert(level(&button, false, now + durations[i] + 60) == INPUT_NONE);
        now += 5000;
    }
    SeatEvent event = {0};
    assert(!seat_button_action(SF_OFFLINE, &event));
    assert(!seat_button_action(SF_TEMP_LEAVE, &event));

    reset(0);
    button = (SeatButton){0};
    assert(level(&button, false, 600) == INPUT_NONE);
    assert(level(&button, true, 700) == INPUT_NONE);
    SeatInput input = level(&button, false, 940);
    assert(input == INPUT_ACTION && seat_button_action(view->state, &event));
    assert(send(USER_SOURCE, event, 980));
    assert(view->state == SF_RESERVED && !view->checked_in);
    assert(level(&button, true, 1100) == INPUT_NONE);
    input = level(&button, false, 2300);
    assert(input == INPUT_LOAD);
    seat_sim_control(&run.sim, input);
    window(2500);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNAUTHORIZED_LOAD);
}

int main(void)
{
    test_return();
    test_deadlines();
    test_abnormal();
    test_pause();
    test_replay();
    test_full();
    test_clock();
    test_button();
    puts("PASS: 8 seat flow test groups (SIMULATED)");
    return 0;
}
