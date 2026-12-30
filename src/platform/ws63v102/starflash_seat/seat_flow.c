#include "seat_flow.h"

#define DEBOUNCE_MS 30U
#define MIN_SAMPLES 3U

const SeatConfig seat_demo_config = {
    .reservation_ms = 30000, .leave_ms = 20000, .stale_ms = 3000, .stable_samples = 3,
    .auto_leave_on_empty = false, .auto_clear_on_empty = false
};

/* 沿用 SF-014-01 的候选电平、样本数、时间和上电释放门槛。只在释放时分派一次。 */
SeatInput seat_button_sample(SeatButton *button, bool pressed, uint64_t now)
{
    if (button->samples == 0 || pressed != button->raw_pressed) {
        button->raw_pressed = pressed;
        button->since_ms = now;
        button->samples = 1;
        return INPUT_NONE;
    }
    if (button->samples < MIN_SAMPLES) {
        button->samples++;
    }
    if (button->samples < MIN_SAMPLES || now - button->since_ms < DEBOUNCE_MS) {
        return INPUT_NONE;
    }
    if (!button->ready) {
        button->ready = !pressed;
        return INPUT_NONE;
    }
    if (pressed == button->pressed) {
        return INPUT_NONE;
    }
    button->pressed = pressed;
    if (pressed) {
        button->press_ms = now;
        return INPUT_NONE;
    }
    uint64_t duration = now - button->press_ms;
    if (duration >= SEAT_PAUSE_PRESS_MS) {
        return INPUT_PAUSE;
    }
    return duration >= SEAT_LOAD_PRESS_MS ? INPUT_LOAD : INPUT_ACTION;
}

/* 入队前冻结意图。排队期间状态变化也不能把签到改成新预约。 */
bool seat_button_action(SeatState state, SeatEvent *event)
{
    switch (state) {
        case SF_FREE:
            event->type = SF_EVENT_RESERVE;
            break;
        case SF_RESERVED:
            event->type = SF_EVENT_CHECK_IN;
            break;
        case SF_OCCUPIED:
            event->type = SF_EVENT_LEAVE;
            break;
        case SF_ABNORMAL:
            event->type = SF_EVENT_ACKNOWLEDGE;
            break;
        default:
            return false;
    }
    return true;
}

void seat_sim_control(SeatSimulation *sim, SeatInput input)
{
    if (input == INPUT_LOAD) {
        sim->loaded = !sim->loaded;
    } else if (input == INPUT_PAUSE) {
        sim->paused = !sim->paused;
    }
}

bool seat_sim_sample(SeatSimulation sim, uint64_t now, SeatEvent *event)
{
    if (sim.paused) {
        return false;
    }
    *event = (SeatEvent){.type = SF_EVENT_SAMPLE, .data.sample = {
        .measured_ms = now, .load = sim.loaded ? SF_LOAD_PRESENT : SF_LOAD_EMPTY
    }};
    return true;
}

SeatEvent seat_clock_event(SeatTimer timer, uint64_t now, uint64_t notified)
{
    if (timer.deadline_ms != 0 && now >= timer.deadline_ms && timer.started_sequence != notified) {
        return (SeatEvent){.type = SF_EVENT_TIMEOUT, .data.timeout = timer};
    }
    return (SeatEvent){.type = SF_EVENT_TICK};
}

bool seat_post(SeatProducer *producer, SeatSource source, SeatEvent event, uint64_t now,
               bool (*write_copy)(SeatMessage *))
{
    /* 不允许跨丢样拼出连续窗口。失效通知也丢失时，下次继续投递失效。 */
    if (producer->sample_gap) {
        event = (SeatEvent){.type = SF_EVENT_DATA_LOST};
    }
    SeatMessage message = {
        .event = event, .source = source, .source_id = ++producer->attempts, .captured_ms = now
    };
    bool written = write_copy(&message);
    producer->sample_gap = !written && source == SIM_SOURCE;
    if (!written) {
        producer->dropped++;
    }
    return written;
}

bool seat_consume(SeatManager *manager, SeatMessage *message, uint64_t now)
{
    SeatSource source = message->source;
    SeatEvent *event = &message->event;
    const SeatSnapshot *view = &manager->seat.snapshot;
    if ((unsigned int)source >= SOURCE_COUNT || message->source_id <= manager->last_id[source] ||
        message->captured_ms > now) {
        manager->rejected++;
        return false;
    }
    manager->last_id[source] = message->source_id;
    if (source == USER_SOURCE && (message->captured_ms < view->reason_time_ms ||
        now - message->captured_ms >= manager->seat.config.stale_ms)) {
        manager->rejected++;
        return false;
    }
    event->sequence = view->last_sequence + 1;
    event->time_ms = now;
    bool accepted = sf_seat_apply(&manager->seat, event);
    if (!accepted) {
        manager->rejected++;
    }
    return accepted;
}
