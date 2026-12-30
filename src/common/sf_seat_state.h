#ifndef SF_SEAT_STATE_H
#define SF_SEAT_STATE_H

#include <stdbool.h>
#include "sf_event.h"

typedef enum {
    SF_OFFLINE,
    SF_FREE,
    SF_RESERVED,
    SF_OCCUPIED,
    SF_TEMP_LEAVE,
    SF_ABNORMAL
} SeatState;

typedef enum {
    SF_STARTUP,
    SF_DATA_LOST,
    SF_DATA_STALE,
    SF_DATA_READY,
    SF_BOOKED,
    SF_CHECKED_IN,
    SF_SEATED,
    SF_LEAVE_REQUESTED,
    SF_AUTO_LEAVE,
    SF_RETURNED,
    SF_RESERVATION_EXPIRED,
    SF_LEAVE_EXPIRED,
    SF_UNAUTHORIZED_LOAD,
    SF_UNEXPECTED_EMPTY,
    SF_ABNORMAL_CLEARED
} SeatReason;

typedef struct {
    uint32_t reservation_ms;
    uint32_t leave_ms;
    uint32_t stale_ms;
    uint16_t stable_samples;
    bool auto_leave_on_empty;
    bool auto_clear_on_empty;
} SeatConfig;

typedef struct {
    SeatState state;
    SeatState last_online_state;
    SeatReason reason;
    uint64_t last_sequence;
    uint64_t last_update_time; /* 最近一次稳定样本的采集时刻，离线时保留。 */
    SeatEventType reason_event; /* 启动后发生首次转换时有效。 */
    uint64_t reason_time_ms;
    bool node_online;
    SeatLoad load; /* 窗口切换中为 UNKNOWN，不能据此释放座位。 */
    SeatTimer timer; /* deadline_ms 为 0 时没有待执行的业务超时。 */
    bool checked_in;
    bool departed;
} SeatSnapshot;

typedef struct {
    SeatConfig config;
    SeatSnapshot snapshot;
    uint64_t now_ms;
    SeatEventType current_event;
    uint64_t last_sample_ms;
    bool has_sample_cutoff;
    SeatLoad candidate;
    uint16_t consecutive;
} SeatMachine;

bool sf_seat_init(SeatMachine *seat, const SeatConfig *config);
/* 唯一写者串行调用。false 表示事件未采用，仍须读取快照检查过期变化。 */
bool sf_seat_apply(SeatMachine *seat, const SeatEvent *event);

#endif
