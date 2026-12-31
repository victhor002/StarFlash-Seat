#include "seat_flow.h"

#include <assert.h>
#include <stdio.h>

#ifdef NDEBUG
#error "The host tests require assertions"
#endif

/* 与任务相同的读取、判定、值拷贝和消费路径。时间由测试推进。 */
static SeatManager manager;
static SeatProducer producers[SOURCE_COUNT];
static FsrLoad fsr;
static SeatMessage queued;
static bool full;
static const SeatSnapshot *const view = &manager.seat.snapshot;

static bool write_copy(SeatMessage *message)
{
    if (full) {
        return false;
    }
    queued = *message;
    full = true;
    return true;
}

static bool consume(uint64_t now)
{
    assert(full);
    full = false;
    bool result = seat_consume(&manager, &queued, now);
    assert(view->node_online == (view->state != SF_OFFLINE));
    return result;
}

static bool send(SeatSource source, SeatEvent event, uint64_t now)
{
    assert(seat_post(&producers[source], source, event, now, write_copy));
    return consume(now);
}

static bool produce(int level, uint64_t measured, uint64_t now)
{
    SeatProducer *producer = &producers[FSR_SOURCE];
    SeatEvent event;
    if (!seat_fsr_step(&fsr, level, measured, now, producer->sample_gap, &event)) {
        return false;
    }
    return seat_post(producer, FSR_SOURCE, event, now, write_copy);
}

static void sample(int level, uint64_t now)
{
    if (produce(level, now, now)) {
        assert(consume(now));
    }
}

static void hold(int level, uint64_t start, uint64_t end)
{
    for (uint64_t ms = start; ms <= end; ms += 20) {
        sample(level, ms);
    }
}

static void reset(void)
{
    assert(!full);
    manager = (SeatManager){0};
    fsr = (FsrLoad){0};
    for (unsigned int i = 0; i < SOURCE_COUNT; ++i) {
        producers[i] = (SeatProducer){0};
    }
    assert(sf_seat_init(&manager.seat, &seat_demo_config));
    assert(view->state == SF_OFFLINE && view->load == SF_LOAD_UNKNOWN);
}

static bool action(uint64_t ms)
{
    SeatEvent input = {0};
    assert(seat_button_action(view->state, &input));
    return send(USER_SOURCE, input, ms);
}

static void book(void)
{
    reset();
    hold(1, 0, 160);
    assert(view->state == SF_OFFLINE);
    sample(1, 180);
    assert(view->state == SF_FREE && action(200));
    assert(view->state == SF_RESERVED && view->timer.deadline_ms == 30200);
}

static void occupy(void)
{
    book();
    hold(1, 200, 380);
    assert(action(400) && view->checked_in && view->timer.deadline_ms == 30200);
    hold(0, 400, 800);
    assert(view->state == SF_RESERVED && view->load == SF_LOAD_UNKNOWN);
    sample(0, 820);
    assert(view->state == SF_OCCUPIED && view->reason == SF_SEATED);
}

static void leave(void)
{
    occupy();
    assert(action(840));
    hold(0, 840, 980);
    assert(view->state == SF_TEMP_LEAVE && !view->departed && view->timer.deadline_ms == 20840);
}

static void normal_flow(void)
{
    leave();
    SeatTimer old = view->timer;
    hold(1, 1000, 1380);
    assert(view->departed);
    hold(0, 1400, 1820);
    assert(view->state == SF_OCCUPIED && view->reason == SF_RETURNED);
    assert(!send(TIMER_SOURCE, (SeatEvent){.type = SF_EVENT_TIMEOUT, .data.timeout = old}, 1821));
    hold(1, 1840, 1900); /* 80 ms 松动 */
    assert(view->state == SF_OCCUPIED && view->load == SF_LOAD_UNKNOWN);
    hold(0, 1920, 12340);
    assert(view->state == SF_OCCUPIED && view->load == SF_LOAD_PRESENT);
    hold(1, 12360, 12540);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNEXPECTED_EMPTY);
    assert(action(12560) && view->state == SF_FREE);
}

static void abnormal_and_taps(void)
{
    reset();
    hold(0, 0, 420);
    assert(view->state == SF_ABNORMAL && !action(430));
    hold(1, 440, 620);
    assert(action(640) && view->state == SF_FREE);
    hold(0, 640, 960); /* 340 ms 点按 */
    assert(view->load == SF_LOAD_UNKNOWN && !action(970));
    hold(1, 980, 1200);
    assert(view->state == SF_FREE);
    hold(0, 1220, 1640);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNAUTHORIZED_LOAD);
    book();
    hold(0, 200, 620);
    assert(view->state == SF_ABNORMAL);
    hold(1, 640, 820);
    assert(action(840) && view->state == SF_RESERVED && !view->checked_in);
    assert(view->timer.deadline_ms == 30200);
}

static void deadlines(void)
{
    book();
    hold(1, 200, 30200);
    assert(view->state == SF_FREE && view->reason == SF_RESERVATION_EXPIRED);
    leave();
    hold(1, 1000, 20840);
    assert(view->state == SF_FREE && view->reason == SF_LEAVE_EXPIRED);
    leave();
    hold(0, 1000, 20840);
    assert(view->state == SF_ABNORMAL && view->reason == SF_LEAVE_EXPIRED);

    /* 截止前已开始按压，不能用旧的 EMPTY 释放预约。 */
    book();
    hold(1, 200, 30160);
    sample(0, 30180);
    assert(view->load == SF_LOAD_UNKNOWN && view->last_update_time == 30160);
    assert(send(TIMER_SOURCE, seat_clock_event(view->timer, 30200, 0), 30200));
    assert(view->state == SF_RESERVED);
    hold(0, 30200, 30600);
    assert(view->state == SF_ABNORMAL && view->reason == SF_RESERVATION_EXPIRED);

    /* 暂离到期前刚松手，等新鲜空载确认后释放。 */
    leave();
    hold(0, 1000, 20800);
    sample(1, 20820);
    assert(send(TIMER_SOURCE, seat_clock_event(view->timer, 20840, 0), 20840));
    assert(view->state == SF_TEMP_LEAVE && view->load == SF_LOAD_UNKNOWN);
    hold(1, 20840, 21000);
    assert(view->state == SF_FREE && view->reason == SF_LEAVE_EXPIRED);
}

static void offline_and_recovery(void)
{
    occupy();
    sample(-1, 840);
    assert(view->state == SF_OFFLINE && view->reason == SF_DATA_LOST);
    hold(0, 860, 1280);
    assert(view->state == SF_OCCUPIED);
    sample(1, 1361);
    assert(view->state == SF_OFFLINE && view->load == SF_LOAD_UNKNOWN);
    hold(1, 1381, 1561);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNEXPECTED_EMPTY);

    book();
    for (unsigned int i = 0; i <= 50; ++i) {
        sample((int)(i % 2), 200U + i * 20U);
    }
    assert(view->state == SF_OFFLINE && view->reason == SF_DATA_LOST);
    hold(1, 1220, 1400);
    assert(view->state == SF_RESERVED && view->timer.deadline_ms == 30200);

    for (unsigned int i = 0; i < 2; ++i) {
        if (i == 0) {
            book();
        } else {
            leave();
        }
        uint64_t end = view->timer.deadline_ms;
        hold(1, i == 0 ? 200U : 1000U, end - 1000);
        sample(0, end - 980); /* 已经 WAITING，接着任务静默。 */
        assert(send(TIMER_SOURCE, seat_clock_event(view->timer, end, 0), end));
        assert(view->state == SF_OFFLINE && view->reason == SF_DATA_STALE);
        assert(view->timer.deadline_ms == end);
        sample(1, end + 20);
        hold(1, end + 40, end + 220);
        assert(view->state == SF_FREE && view->timer.deadline_ms == 0);
    }
}

static void queue_faults(void)
{
    book();
    SeatProducer *producer = &producers[FSR_SOURCE];
    assert(produce(1, 210, 215));
    SeatMessage copy = queued;
    assert(consume(225) && view->last_update_time == 210 && manager.seat.now_ms == 225);
    assert(!seat_consume(&manager, &copy, 230));
    copy.source = SIM_SOURCE;
    assert(!seat_consume(&manager, &copy, 230));
    copy.source = USER_SOURCE;
    assert(!seat_consume(&manager, &copy, 230));
    assert(seat_post(&producers[TIMER_SOURCE], TIMER_SOURCE, (SeatEvent){.type = SF_EVENT_TICK}, 230, write_copy));
    assert(!produce(0, 240, 240)); /* LOAD_PENDING 漏投 */
    assert(!produce(0, 260, 260)); /* DATA_LOST 也漏投 */
    assert(producer->sample_gap && producer->dropped == 2);
    assert(consume(270));
    sample(0, 280);
    assert(!producer->sample_gap && view->state == SF_OFFLINE);
    hold(1, 300, 460);
    assert(view->state == SF_OFFLINE);
    sample(1, 480);
    assert(view->state == SF_RESERVED);
    assert(produce(1, 500, 500));
    assert(!produce(1, 520, 520) && producer->sample_gap);
    assert(consume(540));
    sample(1, 560);
    assert(view->state == SF_OFFLINE && producer->dropped == 3);
    hold(1, 580, 760);
    assert(produce(1, 780, 780));
    assert(!consume(1780) && view->state == SF_OFFLINE);
}

static SeatInput button(SeatButton *key, bool pressed, uint64_t start)
{
    assert(seat_button_sample(key, pressed, start) == INPUT_NONE);
    assert(seat_button_sample(key, pressed, start + 20) == INPUT_NONE);
    return seat_button_sample(key, pressed, start + 40);
}

static void real_gestures(void)
{
    SeatButton key = {0};
    assert(button(&key, true, 0) == INPUT_NONE);
    assert(button(&key, false, 2000) == INPUT_NONE);
    const unsigned int durations[] = {200, 999, 1000, 2999, 3000, 4500};
    uint64_t start = 2100;
    for (size_t i = 0; i < sizeof(durations) / sizeof(durations[0]); ++i) {
        assert(button(&key, true, start) == INPUT_NONE);
        SeatInput result = button(&key, false, start + durations[i]);
        assert(result == (durations[i] < 1000 ? INPUT_ACTION : INPUT_NONE));
        start += 5000;
    }
}

int main(void)
{
    normal_flow();
    abnormal_and_taps();
    deadlines();
    offline_and_recovery();
    queue_faults();
    real_gestures();
    puts("PASS REAL: six states, transients, deadlines, recovery, FIFO faults and gestures");
    return 0;
}
