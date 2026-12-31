#include "seat_display.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

#ifdef NDEBUG
#error "The host tests require assertions"
#endif

static SeatMachine machine;
static const SeatSnapshot *const snapshot = &machine.snapshot;

static void apply(SeatEventType type, SeatLoad load, uint64_t now)
{
    SeatEvent event = {.type = type, .time_ms = now, .sequence = snapshot->last_sequence + 1U};
    event.data.sample.load = load;
    event.data.sample.measured_ms = now;
    assert(sf_seat_apply(&machine, &event));
}

static void stable(SeatLoad load, uint64_t now)
{
    apply(SF_EVENT_SAMPLE, load, now - 20U);
    apply(SF_EVENT_SAMPLE, load, now);
}

static void check(uint64_t now, SeatState state, SeatLoad load, SeatReason reason,
                  const char *left, const char *prompt)
{
    SeatDisplay view = seat_display_view(snapshot, now);
    assert(view.state == state && view.load == load && view.reason == reason);
    assert(strcmp(view.left, left) == 0 && strcmp(view.prompt, prompt) == 0);
    assert(strlen(view.prompt) <= 21 && strlen(seat_states[state]) <= 10);
    uint8_t pixels[SEAT_OLED_WIDTH];
    for (unsigned int page = 0; page < SEAT_OLED_PAGES; page++) {
        seat_display_page(&view, page, pixels);
        unsigned int lit = 0;
        for (unsigned int x = 0; x < SEAT_OLED_WIDTH; x++) {
            lit += pixels[x] != 0;
        }
        assert(lit > 0);
    }
}

static void workflow(void)
{
    assert(sf_seat_init(&machine, &seat_demo_config));
    check(0, SF_OFFLINE, SF_LOAD_UNKNOWN, SF_STARTUP, "-- ", "WAIT FOR DATA");
    stable(SF_LOAD_EMPTY, 100);
    check(100, SF_FREE, SF_LOAD_EMPTY, SF_DATA_READY, "-- ", "USER  RESERVE");
    apply(SF_EVENT_RESERVE, SF_LOAD_UNKNOWN, 200);
    check(200, SF_RESERVED, SF_LOAD_EMPTY, SF_BOOKED, "30S", "USER  CHECK IN");
    apply(SF_EVENT_CHECK_IN, SF_LOAD_UNKNOWN, 300);
    check(300, SF_RESERVED, SF_LOAD_EMPTY, SF_CHECKED_IN, "30S", "CHECKED IN  PRESS FSR");
    apply(SF_EVENT_LOAD_PENDING, SF_LOAD_UNKNOWN, 350);
    check(350, SF_RESERVED, SF_LOAD_UNKNOWN, SF_CHECKED_IN, "30S", "WAIT FOR STABLE LOAD");
    stable(SF_LOAD_PRESENT, 800);
    check(800, SF_OCCUPIED, SF_LOAD_PRESENT, SF_SEATED, "-- ", "USER  TEMP LEAVE");
    apply(SF_EVENT_LEAVE, SF_LOAD_UNKNOWN, 900);
    check(900, SF_TEMP_LEAVE, SF_LOAD_PRESENT, SF_LEAVE_REQUESTED, "20S", "RELEASE FSR");
    stable(SF_LOAD_EMPTY, 1100);
    check(1900, SF_TEMP_LEAVE, SF_LOAD_EMPTY, SF_LEAVE_REQUESTED, "19S", "PRESS FSR TO RETURN");
    stable(SF_LOAD_PRESENT, 2000);
    check(2000, SF_OCCUPIED, SF_LOAD_PRESENT, SF_RETURNED, "-- ", "USER  TEMP LEAVE");
    stable(SF_LOAD_EMPTY, 2300);
    check(2300, SF_ABNORMAL, SF_LOAD_EMPTY, SF_UNEXPECTED_EMPTY, "-- ", "USER  ACKNOWLEDGE");
    apply(SF_EVENT_ACKNOWLEDGE, SF_LOAD_UNKNOWN, 2400);
    stable(SF_LOAD_PRESENT, 2900);
    check(2900, SF_ABNORMAL, SF_LOAD_PRESENT, SF_UNAUTHORIZED_LOAD, "-- ", "RELEASE FSR");
}

static void boundaries(void)
{
    assert(sf_seat_init(&machine, &seat_demo_config));
    stable(SF_LOAD_EMPTY, 100);
    check(1099, SF_FREE, SF_LOAD_EMPTY, SF_DATA_READY, "-- ", "USER  RESERVE");
    check(1100, SF_OFFLINE, SF_LOAD_UNKNOWN, SF_DATA_STALE, "-- ", "WAIT FOR DATA");
    assert(snapshot->state == SF_FREE && snapshot->node_online);
    apply(SF_EVENT_RESERVE, SF_LOAD_UNKNOWN, 200);
    apply(SF_EVENT_DATA_LOST, SF_LOAD_UNKNOWN, 250);
    check(250, SF_OFFLINE, SF_LOAD_UNKNOWN, SF_DATA_LOST, "-- ", "WAIT FOR DATA");
    stable(SF_LOAD_EMPTY, 1200);
    check(1200, SF_RESERVED, SF_LOAD_EMPTY, SF_DATA_READY, "29S", "USER  CHECK IN");
    for (uint64_t ms = 1700; ms < 30200; ms += 500) {
        apply(SF_EVENT_SAMPLE, SF_LOAD_EMPTY, ms);
    }
    check(30199, SF_RESERVED, SF_LOAD_EMPTY, SF_DATA_READY, "01S", "USER  CHECK IN");
    apply(SF_EVENT_LOAD_PENDING, SF_LOAD_UNKNOWN, 30200);
    check(30200, SF_RESERVED, SF_LOAD_UNKNOWN, SF_DATA_READY, "00S", "WAIT FOR STABLE LOAD");
    stable(SF_LOAD_EMPTY, 30400);
    check(30400, SF_FREE, SF_LOAD_EMPTY, SF_RESERVATION_EXPIRED, "-- ", "USER  RESERVE");
}

#ifdef SF_SEAT_LED
static SeatLed color(uint64_t now)
{
    SeatDisplay view = seat_display_view(snapshot, now);
    return seat_led_color(&view, snapshot->reason_time_ms, now);
}

static void feedback(void)
{
    assert(sf_seat_init(&machine, &seat_demo_config));
    assert(color(0) == LED_OFF);
    stable(SF_LOAD_EMPTY, 100);
    assert(color(99) == LED_OFF && color(100) == LED_GREEN);
    assert(color(1099) == LED_GREEN && color(1100) == LED_OFF);
    stable(SF_LOAD_EMPTY, 1300);
    assert(color(1300) == LED_GREEN);
    apply(SF_EVENT_LOAD_PENDING, SF_LOAD_UNKNOWN, 1400);
    assert(color(1400) == LED_OFF);
    stable(SF_LOAD_EMPTY, 1600);
    apply(SF_EVENT_RESERVE, SF_LOAD_UNKNOWN, 1700);
    assert(color(1700) == LED_YELLOW);
    apply(SF_EVENT_CHECK_IN, SF_LOAD_UNKNOWN, 1800);
    stable(SF_LOAD_PRESENT, 2300);
    assert(color(2300) == LED_RED);
    apply(SF_EVENT_LEAVE, SF_LOAD_UNKNOWN, 2400);
    assert(color(2400) == LED_YELLOW);
    stable(SF_LOAD_EMPTY, 2600);
    stable(SF_LOAD_PRESENT, 3100);
    assert(color(3100) == LED_RED);
    stable(SF_LOAD_EMPTY, 3300);
    assert(color(3300) == LED_RED && color(3799) == LED_RED);
    stable(SF_LOAD_EMPTY, 3800);
    assert(color(3800) == LED_OFF && color(4299) == LED_OFF && color(4300) == LED_RED);
    apply(SF_EVENT_ACKNOWLEDGE, SF_LOAD_UNKNOWN, 4400);
    assert(color(4400) == LED_GREEN);
    stable(SF_LOAD_PRESENT, 4900);
    assert(color(4900) == LED_RED);
    apply(SF_EVENT_DATA_LOST, SF_LOAD_UNKNOWN, 5000);
    assert(color(5000) == LED_OFF);
    stable(SF_LOAD_EMPTY, 5600);
    assert(color(5600) == LED_RED && color(6600) == LED_OFF);
    puts("PASS LED: six states, stale, pending, phase, exit, loss and recovery");
}
#endif

int main(void)
{
    workflow();
    boundaries();
#ifdef SF_SEAT_LED
    feedback();
#endif
    puts("PASS seat display: six states, prompts, countdown, pending, stale and recovery");
    return 0;
}
