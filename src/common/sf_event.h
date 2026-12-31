#ifndef SF_EVENT_H
#define SF_EVENT_H

#include <stdint.h>

typedef enum {
    SF_LOAD_UNKNOWN,
    SF_LOAD_EMPTY,
    SF_LOAD_PRESENT
} SeatLoad;

typedef enum {
    SF_EVENT_SAMPLE,
    SF_EVENT_DATA_LOST,
    SF_EVENT_RESERVE,
    SF_EVENT_CHECK_IN,
    SF_EVENT_LEAVE,
    SF_EVENT_ACKNOWLEDGE,
    SF_EVENT_TIMEOUT,
    SF_EVENT_TICK,
    SF_EVENT_LOAD_PENDING /* 电平开始变化，先撤回旧结论，等待稳定分类。 */
} SeatEventType;

typedef struct {
    uint64_t reservation_id;
    uint64_t started_sequence; /* 同一次预约内区分不同的计时。 */
    uint64_t deadline_ms;
} SeatTimer;

/* 单座位按消费顺序编号，从 1 开始。时间均来自同一单调毫秒时钟。 */
typedef struct {
    SeatEventType type;
    uint64_t sequence;
    uint64_t time_ms; /* 管理任务处理时刻，采样排队时间不能计为新鲜时间。 */
    union {
        struct {
            uint64_t measured_ms;
            SeatLoad load; /* 单次分类结果，失效用 DATA_LOST。 */
        } sample;
        SeatTimer timeout; /* 启动该次计时时保存的标识与截止时间。 */
    } data;
} SeatEvent;

#endif
