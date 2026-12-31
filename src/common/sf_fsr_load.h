#ifndef SF_FSR_LOAD_H
#define SF_FSR_LOAD_H

#include "sf_event.h"

/* GPIO10 手按演示试验值，单位 ms。依据见实验 040、041。 */
#define SF_FSR_PRESS_MS 400U
#define SF_FSR_RELEASE_MS 160U
#define SF_FSR_MAX_GAP_MS 80U
#define SF_FSR_UNSETTLED_MS 1000U

typedef enum {
    SF_FSR_WAITING, /* 等待连续同值，不能刷新业务样本时间。 */
    SF_FSR_READY,   /* 可投 SAMPLE，使用 stable 和 confirmed_ms。 */
    SF_FSR_LOST     /* 失效，打断业务连续性。 */
} FsrStatus;

/* 单个采集任务持有。启动时清零，同一会话使用单调 64 位毫秒。 */
typedef struct {
    SeatLoad candidate;
    SeatLoad stable; /* WAITING 时仅作历史，失效即清除。 */
    uint64_t since_ms;      /* 当前连续电平的起点 */
    uint64_t measured_ms;   /* 最近一次有效采样 */
    uint64_t confirmed_ms;  /* 最近一次达到门限的采样 */
    uint64_t waiting_ms;    /* 首次等待起点，反复跳变不重置 */
    uint64_t now_ms;        /* 检查时钟，失效时兼作恢复截止 */
    FsrStatus status;
} FsrLoad;

/* 对同一电平已连续保持的时长分类。未达门限或电平非法时返回 UNKNOWN。 */
SeatLoad sf_fsr_classify(int level, uint64_t run_ms);

/* 每次读取调用一次，读取失败传 -1。超出允许间隔的首个样本丢弃。 */
FsrStatus sf_fsr_update(FsrLoad *input, int level, uint64_t measured_ms, uint64_t now_ms);
/* 无新读数时检查有效期。只检查状态，不产生新的采样证据。 */
FsrStatus sf_fsr_check(FsrLoad *input, uint64_t now_ms);

#endif
