#include "sf_seat_state.h"

#include <stddef.h>

bool sf_seat_init(SeatMachine *seat, const SeatConfig *config)
{
    if (seat == NULL || config == NULL || config->reservation_ms == 0 ||
        config->leave_ms == 0 || config->stale_ms == 0 || config->stable_samples < 2) {
        return false;
    }
    *seat = (SeatMachine){.config = *config, .snapshot = {.state = SF_OFFLINE, .reason = SF_STARTUP}};
    return true;
}

static void transition(SeatMachine *seat, SeatState state, SeatReason reason)
{
    SeatSnapshot *view = &seat->snapshot;
    view->state = state;
    view->node_online = state != SF_OFFLINE;
    if (view->node_online) {
        view->last_online_state = state;
    }
    view->reason = reason;
    view->reason_event = seat->current_event;
    view->reason_time_ms = seat->now_ms;
}

static void offline(SeatMachine *seat, SeatReason reason)
{
    seat->consecutive = 0;
    seat->snapshot.load = SF_LOAD_UNKNOWN;
    transition(seat, SF_OFFLINE, reason);
}

static bool expired(const SeatMachine *seat)
{
    uint64_t deadline = seat->snapshot.timer.deadline_ms;
    return deadline != 0 && seat->now_ms >= deadline;
}

static void clear_abnormal(SeatMachine *seat)
{
    SeatState next = seat->snapshot.timer.deadline_ms == 0 ? SF_FREE : SF_RESERVED;
    transition(seat, next, SF_ABNORMAL_CLEARED);
}

static void start_leave(SeatMachine *seat, bool automatic)
{
    SeatSnapshot *view = &seat->snapshot;
    view->timer.started_sequence = view->last_sequence;
    view->timer.deadline_ms = seat->now_ms + seat->config.leave_ms;
    view->departed = automatic;
    view->checked_in = false;
    transition(seat, SF_TEMP_LEAVE, automatic ? SF_AUTO_LEAVE : SF_LEAVE_REQUESTED);
}

/* 仅在有新鲜、稳定的判定时结算。离线期间仍按原截止时间计时。 */
static void settle(SeatMachine *seat)
{
    SeatSnapshot *view = &seat->snapshot;
    if (view->load == SF_LOAD_UNKNOWN) {
        return;
    }
    bool loaded = view->load == SF_LOAD_PRESENT;
    if (expired(seat)) {
        view->timer = (SeatTimer){0};
        view->checked_in = false;
        view->departed = false;
        if (view->state != SF_ABNORMAL) {
            SeatReason reason = view->state == SF_RESERVED ? SF_RESERVATION_EXPIRED : SF_LEAVE_EXPIRED;
            transition(seat, loaded ? SF_ABNORMAL : SF_FREE, reason);
            return;
        }
    }

    switch (view->state) {
        case SF_FREE:
        case SF_RESERVED:
            if (loaded && view->checked_in) {
                view->timer.deadline_ms = 0;
                transition(seat, SF_OCCUPIED, SF_SEATED);
            } else if (loaded) {
                transition(seat, SF_ABNORMAL, SF_UNAUTHORIZED_LOAD);
            }
            break;
        case SF_OCCUPIED:
            if (!loaded) {
                if (seat->config.auto_leave_on_empty) {
                    start_leave(seat, true);
                } else {
                    view->timer = (SeatTimer){0};
                    view->checked_in = false;
                    transition(seat, SF_ABNORMAL, SF_UNEXPECTED_EMPTY);
                }
            }
            break;
        case SF_TEMP_LEAVE:
            if (!loaded) {
                view->departed = true;
            } else if (view->departed) {
                view->departed = false;
                view->checked_in = true;
                view->timer.deadline_ms = 0;
                transition(seat, SF_OCCUPIED, SF_RETURNED);
            }
            break;
        case SF_ABNORMAL:
            if (!loaded && seat->config.auto_clear_on_empty) {
                clear_abnormal(seat);
            }
            break;
        case SF_OFFLINE:
            break;
    }
}

static bool sample(SeatMachine *seat, const SeatEvent *event)
{
    SeatSnapshot *view = &seat->snapshot;
    uint64_t measured = event->data.sample.measured_ms;
    SeatLoad load = event->data.sample.load;
    if ((load != SF_LOAD_EMPTY && load != SF_LOAD_PRESENT) || measured > seat->now_ms ||
        seat->now_ms - measured >= seat->config.stale_ms ||
        (seat->has_sample_cutoff && measured <= seat->last_sample_ms)) {
        return false;
    }
    seat->has_sample_cutoff = true;
    seat->last_sample_ms = measured;
    if (load != seat->candidate) {
        seat->candidate = load;
        seat->consecutive = 0;
    }
    if (seat->consecutive < seat->config.stable_samples) {
        seat->consecutive++;
    }
    if (seat->consecutive < seat->config.stable_samples) {
        view->load = SF_LOAD_UNKNOWN;
        return true;
    }
    view->load = load;
    view->last_update_time = measured;
    if (!view->node_online) {
        SeatState prior = view->last_online_state;
        transition(seat, prior == SF_OFFLINE ? SF_FREE : prior, SF_DATA_READY);
    }
    settle(seat);
    return true;
}

static bool action(SeatMachine *seat, SeatEventType type)
{
    SeatSnapshot *view = &seat->snapshot;
    if (!view->node_online || expired(seat)) {
        settle(seat);
        return false; /* 边界上的按键不能在到期后的新状态下再次解释。 */
    }
    if (type == SF_EVENT_RESERVE && view->state == SF_FREE && view->load == SF_LOAD_EMPTY) {
        view->timer.reservation_id = view->last_sequence;
        view->timer.started_sequence = view->last_sequence;
        view->timer.deadline_ms = seat->now_ms + seat->config.reservation_ms;
        transition(seat, SF_RESERVED, SF_BOOKED);
    } else if (type == SF_EVENT_CHECK_IN && view->state == SF_RESERVED && !view->checked_in) {
        view->checked_in = true;
        transition(seat, SF_RESERVED, SF_CHECKED_IN);
    } else if (type == SF_EVENT_LEAVE && view->state == SF_OCCUPIED) {
        start_leave(seat, false);
    } else if (type == SF_EVENT_ACKNOWLEDGE && view->state == SF_ABNORMAL && view->load == SF_LOAD_EMPTY) {
        clear_abnormal(seat);
    } else {
        return false;
    }
    return true;
}

bool sf_seat_apply(SeatMachine *seat, const SeatEvent *event)
{
    if (seat == NULL || event == NULL || event->sequence <= seat->snapshot.last_sequence ||
        event->time_ms < seat->now_ms || event->time_ms > UINT64_MAX - UINT32_MAX ||
        (unsigned int)event->type > SF_EVENT_LOAD_PENDING) {
        return false;
    }
    SeatSnapshot *view = &seat->snapshot;
    seat->now_ms = event->time_ms;
    seat->current_event = event->type;
    view->last_sequence = event->sequence;
    if (event->type == SF_EVENT_DATA_LOST) {
        seat->has_sample_cutoff = true;
        seat->last_sample_ms = seat->now_ms;
        offline(seat, SF_DATA_LOST);
        return true;
    }

    /* 持续抖动不能刷新有效期。离线重建窗口也不能跨越采样中断。 */
    uint64_t reference = view->node_online ? view->last_update_time : seat->last_sample_ms;
    if ((view->node_online || seat->consecutive != 0) && seat->now_ms - reference >= seat->config.stale_ms) {
        offline(seat, SF_DATA_STALE);
    }
    switch (event->type) {
        case SF_EVENT_SAMPLE:
            return sample(seat, event);
        case SF_EVENT_LOAD_PENDING:
            /* 不能用上一个稳定值处理临界时刻的预约、解除或到期。 */
            seat->consecutive = 0;
            view->load = SF_LOAD_UNKNOWN;
            return true;
        case SF_EVENT_TIMEOUT:
            if (!expired(seat) || event->data.timeout.reservation_id != view->timer.reservation_id ||
                event->data.timeout.started_sequence != view->timer.started_sequence ||
                event->data.timeout.deadline_ms != view->timer.deadline_ms) {
                return false;
            }
            settle(seat);
            return true;
        case SF_EVENT_TICK:
            settle(seat);
            return true;
        default:
            return action(seat, event->type);
    }
}
