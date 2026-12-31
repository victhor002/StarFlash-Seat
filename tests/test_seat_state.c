#include "sf_seat_state.h"

#include <assert.h>
#include <inttypes.h>
#include <stdio.h>

#ifdef NDEBUG
#error "The host tests require assertions"
#endif

static const SeatConfig demo = {
    .reservation_ms = 30000, .leave_ms = 20000, .stale_ms = 3000, .stable_samples = 3
};

static SeatMachine seat;
static const SeatSnapshot *const view = &seat.snapshot;

static bool send(SeatEvent event)
{
    static const char *const states[] = {"OFFLINE", "FREE", "RESERVED", "OCCUPIED", "TEMP_LEAVE", "ABNORMAL"};
    static const char *const events[] = {
        "SAMPLE", "DATA_LOST", "RESERVE", "CHECK_IN", "LEAVE", "ACKNOWLEDGE", "TIMEOUT", "TICK", "LOAD_PENDING"
    };
    static const char *const reasons[] = {
        "STARTUP", "DATA_LOST", "DATA_STALE", "DATA_READY", "BOOKED", "CHECKED_IN", "SEATED",
        "LEAVE_REQUESTED", "AUTO_LEAVE", "RETURNED", "RESERVATION_EXPIRED", "LEAVE_EXPIRED",
        "UNAUTHORIZED_LOAD", "UNEXPECTED_EMPTY", "ABNORMAL_CLEARED"
    };
    SeatReason before = view->reason;
    event.sequence = view->last_sequence + 1;
    bool accepted = sf_seat_apply(&seat, &event);
    assert(view->node_online == (view->state != SF_OFFLINE));
    if (before != view->reason) {
        assert(view->reason_time_ms == event.time_ms);
        assert(view->reason_event == event.type);
        printf("  t=%" PRIu64 " seq=%" PRIu64 " event=%s state=%s reason=%s\n",
               event.time_ms, event.sequence, events[event.type], states[view->state], reasons[view->reason]);
    }
    return accepted;
}

static bool input(SeatEventType type, uint64_t time)
{
    return send((SeatEvent){.type = type, .time_ms = time});
}

static bool reading(uint64_t time, uint64_t measured, SeatLoad load)
{
    return send((SeatEvent){.type = SF_EVENT_SAMPLE, .time_ms = time,
                            .data.sample = {.measured_ms = measured, .load = load}});
}

static bool timeout(uint64_t time, SeatTimer timer)
{
    return send((SeatEvent){.type = SF_EVENT_TIMEOUT, .time_ms = time, .data.timeout = timer});
}

static void stable(uint64_t start, SeatLoad load)
{
    for (uint64_t i = 0; i < seat.config.stable_samples; ++i) {
        assert(reading(start + i, start + i, load));
    }
    assert(view->load == load);
}

static void maintain_until(uint64_t end, SeatLoad load)
{
    for (uint64_t time = seat.now_ms + 1000; time <= end; time += 1000) {
        assert(reading(time, time, load));
    }
}

static void reserve(void)
{
    assert(sf_seat_init(&seat, &demo));
    stable(0, SF_LOAD_EMPTY);
    assert(view->state == SF_FREE && view->reason == SF_DATA_READY);
    assert(input(SF_EVENT_RESERVE, 10));
    assert(view->state == SF_RESERVED && view->timer.deadline_ms == 30010);
    assert(!input(SF_EVENT_RESERVE, 11));
}

static void occupy(void)
{
    reserve();
    assert(input(SF_EVENT_CHECK_IN, 12));
    assert(view->state == SF_RESERVED && view->checked_in);
    assert(!input(SF_EVENT_CHECK_IN, 13));
    stable(20, SF_LOAD_PRESENT);
    assert(view->state == SF_OCCUPIED && view->reason == SF_SEATED);
    assert(view->timer.deadline_ms == 0);
}

static void leave(void)
{
    occupy();
    assert(input(SF_EVENT_LEAVE, 30));
    assert(view->state == SF_TEMP_LEAVE && view->timer.deadline_ms == 20030);
    assert(!input(SF_EVENT_LEAVE, 31));
}

static void test_invalid(void)
{
    SeatConfig config = demo;
    config.stable_samples = 1;
    assert(!sf_seat_init(&seat, &config));
    config = demo;
    config.stale_ms = 0;
    assert(!sf_seat_init(&seat, &config));
    assert(!sf_seat_init(NULL, &demo));
    assert(!sf_seat_init(&seat, NULL));
    assert(sf_seat_init(&seat, &demo));
    assert(!sf_seat_apply(&seat, NULL));
    assert(!input((SeatEventType)99, 10));
    assert(!input((SeatEventType)-1, 10));
    assert(!input(SF_EVENT_TICK, UINT64_MAX));
    assert(!input(SF_EVENT_RESERVE, 10));
    assert(!input(SF_EVENT_TICK, 9));
    SeatEvent replay = {.type = SF_EVENT_TICK, .sequence = 1, .time_ms = 15};
    assert(!sf_seat_apply(&seat, &replay));
    assert(view->last_sequence == 1 && seat.now_ms == 10);
    assert(!reading(10, 11, SF_LOAD_EMPTY));
    assert(!reading(10, 10, SF_LOAD_UNKNOWN));
    assert(!reading(3010, 10, SF_LOAD_EMPTY));
    assert(view->state == SF_OFFLINE && view->reason == SF_STARTUP);
}

static void test_window(void)
{
    assert(sf_seat_init(&seat, &demo));
    assert(reading(0, 0, SF_LOAD_EMPTY));
    assert(!reading(1, 0, SF_LOAD_EMPTY));
    assert(reading(2, 2, SF_LOAD_EMPTY));
    assert(reading(3002, 3002, SF_LOAD_EMPTY));
    assert(view->state == SF_OFFLINE);
    stable(3003, SF_LOAD_EMPTY);
    assert(view->state == SF_FREE);
    assert(reading(3010, 3009, SF_LOAD_PRESENT));
    assert(!input(SF_EVENT_RESERVE, 3010));
    assert(view->state == SF_FREE && view->load == SF_LOAD_UNKNOWN);
    assert(reading(4000, 4000, SF_LOAD_EMPTY));
    assert(reading(5000, 5000, SF_LOAD_PRESENT));
    assert(input(SF_EVENT_TICK, 6005));
    assert(view->state == SF_OFFLINE && view->reason == SF_DATA_STALE);
    assert(view->last_online_state == SF_FREE && view->last_update_time == 3005);
}

static void test_return(void)
{
    leave();
    SeatTimer old = view->timer;
    stable(40, SF_LOAD_PRESENT);
    assert(view->state == SF_TEMP_LEAVE && !view->departed);
    stable(50, SF_LOAD_EMPTY);
    assert(view->departed);
    stable(60, SF_LOAD_PRESENT);
    assert(view->state == SF_OCCUPIED && view->reason == SF_RETURNED);
    assert(input(SF_EVENT_LEAVE, 70));
    stable(80, SF_LOAD_EMPTY);
    maintain_until(20070, SF_LOAD_EMPTY);
    assert(!timeout(20030, old));
    assert(view->state == SF_TEMP_LEAVE);
    assert(timeout(20070, view->timer));
    assert(view->state == SF_FREE && view->reason == SF_LEAVE_EXPIRED);
    assert(view->timer.reservation_id == 0);
}

static void test_timeout_identity(void)
{
    reserve();
    SeatTimer original = view->timer;
    assert(!timeout(20, original));
    assert(input(SF_EVENT_CHECK_IN, 21));
    stable(30, SF_LOAD_PRESENT);
    maintain_until(10010, SF_LOAD_PRESENT);
    assert(input(SF_EVENT_LEAVE, 10010));
    assert(view->timer.deadline_ms == original.deadline_ms);
    maintain_until(30000, SF_LOAD_PRESENT);
    assert(!timeout(30010, original)); /* 同一预约、相同截止时刻，旧的预约计时。 */
    SeatTimer wrong = view->timer;
    wrong.reservation_id++;
    assert(!timeout(30010, wrong));
    wrong = view->timer;
    wrong.deadline_ms--;
    assert(!timeout(30010, wrong));
    assert(view->state == SF_TEMP_LEAVE);
    assert(timeout(30010, view->timer));
    assert(view->state == SF_ABNORMAL && view->reason == SF_LEAVE_EXPIRED);
    assert(!timeout(30010, original));
}

static void test_expiration(void)
{
    reserve();
    SeatTimer old = view->timer;
    maintain_until(30009, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_TICK, 30009));
    assert(view->state == SF_RESERVED);
    assert(!input(SF_EVENT_CHECK_IN, 30010));
    assert(view->state == SF_FREE && view->reason == SF_RESERVATION_EXPIRED);
    assert(input(SF_EVENT_RESERVE, 30011));
    assert(!timeout(30012, old));
    assert(input(SF_EVENT_CHECK_IN, 30013));
    maintain_until(59000, SF_LOAD_EMPTY);
    assert(reading(60010, 60010, SF_LOAD_PRESENT));
    assert(timeout(60011, view->timer));
    assert(view->state == SF_RESERVED && view->load == SF_LOAD_UNKNOWN);
    assert(reading(60011, 60011, SF_LOAD_PRESENT));
    assert(reading(60012, 60012, SF_LOAD_PRESENT));
    assert(view->state == SF_ABNORMAL && view->reason == SF_RESERVATION_EXPIRED);
    assert(!view->checked_in);
}

static void test_offline_priority(void)
{
    reserve();
    maintain_until(27010, SF_LOAD_EMPTY);
    assert(reading(27010, 27010, SF_LOAD_EMPTY));
    SeatTimer timer = view->timer;
    assert(timeout(30010, timer));
    assert(view->state == SF_OFFLINE && view->reason == SF_DATA_STALE);
    assert(view->last_online_state == SF_RESERVED && view->last_update_time == 27010);
    assert(view->timer.deadline_ms == timer.deadline_ms);
    assert(!input(SF_EVENT_CHECK_IN, 30011));
    stable(30012, SF_LOAD_PRESENT);
    assert(view->state == SF_ABNORMAL && view->reason == SF_RESERVATION_EXPIRED);

    leave();
    stable(40, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_DATA_LOST, 50));
    assert(!reading(60, 49, SF_LOAD_PRESENT));
    assert(input(SF_EVENT_TICK, 21000));
    assert(view->state == SF_OFFLINE && view->last_online_state == SF_TEMP_LEAVE);
    stable(21001, SF_LOAD_EMPTY);
    assert(view->state == SF_FREE && view->reason == SF_LEAVE_EXPIRED);

    leave();
    stable(40, SF_LOAD_EMPTY);
    maintain_until(17030, SF_LOAD_EMPTY);
    assert(reading(17030, 17030, SF_LOAD_EMPTY));
    assert(timeout(20030, view->timer));
    assert(view->state == SF_OFFLINE && view->departed);
    stable(20031, SF_LOAD_PRESENT);
    assert(view->state == SF_ABNORMAL && view->reason == SF_LEAVE_EXPIRED);
}

static void test_recovery(void)
{
    reserve();
    assert(input(SF_EVENT_CHECK_IN, 12));
    assert(input(SF_EVENT_DATA_LOST, 20));
    assert(!input(SF_EVENT_RESERVE, 21));
    stable(30, SF_LOAD_PRESENT);
    assert(view->state == SF_OCCUPIED);
    assert(input(SF_EVENT_TICK, 3032));
    assert(view->state == SF_OFFLINE && view->last_online_state == SF_OCCUPIED);
    stable(3035, SF_LOAD_PRESENT);
    assert(view->state == SF_OCCUPIED && view->reason == SF_DATA_READY);
    stable(3040, SF_LOAD_EMPTY);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNEXPECTED_EMPTY);
    assert(input(SF_EVENT_DATA_LOST, 3050));
    stable(3060, SF_LOAD_EMPTY);
    assert(view->state == SF_ABNORMAL);
    assert(input(SF_EVENT_ACKNOWLEDGE, 3070));
    assert(view->state == SF_FREE);
}

static void test_abnormal(void)
{
    assert(sf_seat_init(&seat, &demo));
    stable(0, SF_LOAD_PRESENT);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNAUTHORIZED_LOAD);
    assert(!input(SF_EVENT_ACKNOWLEDGE, 3));
    assert(!input(SF_EVENT_CHECK_IN, 4));
    stable(5, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_ACKNOWLEDGE, 8));
    assert(view->state == SF_FREE && view->reason == SF_ABNORMAL_CLEARED);
    stable(9, SF_LOAD_PRESENT);
    assert(view->state == SF_ABNORMAL && view->reason == SF_UNAUTHORIZED_LOAD);
    assert(sf_seat_init(&seat, &demo));
    stable(0, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_RESERVE, 10));
    stable(20, SF_LOAD_PRESENT);
    assert(view->state == SF_ABNORMAL && view->timer.deadline_ms == 30010);
    stable(30, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_ACKNOWLEDGE, 40));
    assert(view->state == SF_RESERVED && !view->checked_in);
    stable(50, SF_LOAD_PRESENT);
    maintain_until(30010, SF_LOAD_PRESENT);
    assert(input(SF_EVENT_TICK, 30010));
    assert(view->state == SF_ABNORMAL && view->timer.reservation_id == 0);
    stable(30020, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_ACKNOWLEDGE, 30030));
    assert(view->state == SF_FREE);
}

static void test_config(void)
{
    SeatConfig config = demo;
    config.auto_clear_on_empty = true;
    config.auto_leave_on_empty = true;
    config.stable_samples = 2;
    config.leave_ms = 500;
    assert(sf_seat_init(&seat, &config));
    stable(0, SF_LOAD_PRESENT);
    stable(2, SF_LOAD_EMPTY);
    assert(view->state == SF_FREE);
    assert(input(SF_EVENT_RESERVE, 4));
    assert(input(SF_EVENT_CHECK_IN, 5));
    stable(6, SF_LOAD_PRESENT);
    stable(8, SF_LOAD_EMPTY);
    assert(view->state == SF_TEMP_LEAVE && view->reason == SF_AUTO_LEAVE);
    assert(input(SF_EVENT_TICK, 509)); /* 模拟队列满后漏投业务超时，周期复核兜底。 */
    assert(view->state == SF_FREE && view->reason == SF_LEAVE_EXPIRED);
}

static void test_deadline_edges(void)
{
    reserve();
    assert(input(SF_EVENT_CHECK_IN, 12));
    maintain_until(30000, SF_LOAD_EMPTY);
    assert(timeout(30010, view->timer));
    assert(view->state == SF_FREE && !view->checked_in);

    leave();
    stable(40, SF_LOAD_EMPTY);
    maintain_until(20000, SF_LOAD_EMPTY);
    stable(20027, SF_LOAD_PRESENT);
    assert(view->state == SF_OCCUPIED && view->reason == SF_RETURNED);

    leave();
    stable(40, SF_LOAD_EMPTY);
    maintain_until(20000, SF_LOAD_EMPTY);
    stable(20028, SF_LOAD_PRESENT);
    assert(view->state == SF_ABNORMAL && view->reason == SF_LEAVE_EXPIRED);
}

static void test_delayed_sample(void)
{
    uint64_t start = UINT32_MAX - 2;
    assert(sf_seat_init(&seat, &demo));
    stable(start, SF_LOAD_EMPTY);
    assert(input(SF_EVENT_RESERVE, start + 3));
    assert(view->timer.deadline_ms == start + 30003);
    assert(reading(start + 2000, start + 500, SF_LOAD_EMPTY));
    assert(view->last_update_time == start + 500);
    assert(input(SF_EVENT_TICK, start + 3499));
    assert(view->state == SF_RESERVED);
    assert(reading(start + 3500, start + 3500, SF_LOAD_EMPTY));
    assert(view->state == SF_OFFLINE && view->last_online_state == SF_RESERVED);
    assert(reading(start + 3501, start + 3501, SF_LOAD_EMPTY));
    assert(view->state == SF_OFFLINE);
    assert(reading(start + 3502, start + 3502, SF_LOAD_EMPTY));
    assert(view->state == SF_RESERVED && view->timer.deadline_ms == start + 30003);
}

int main(void)
{
    test_invalid();
    test_window();
    test_return();
    test_timeout_identity();
    test_expiration();
    test_offline_priority();
    test_recovery();
    test_abnormal();
    test_config();
    test_deadline_edges();
    test_delayed_sample();
    puts("PASS: 11 seat state test groups");
    return 0;
}
