#ifndef STARFLASH_SEAT_FLOW_H
#define STARFLASH_SEAT_FLOW_H

#include "sf_seat_state.h"
#ifdef SF_SEAT_REAL
#include "sf_fsr_load.h"
#endif

#if defined(SF_SEAT_REAL) && defined(SF_SEAT_SIMULATED)
#error "Select only one seat load source"
#endif
#if defined(SF_SEAT_FAULT) && !defined(SF_SEAT_REAL)
#error "The fault experiment requires the real FSR"
#endif

#if defined(SF_SEAT_OLED) && (!defined(SF_SEAT_REAL) || defined(SF_SEAT_FAULT))
#error "OLED requires a real FSR without fault injection"
#endif
#if defined(SF_SEAT_LED) && !defined(SF_SEAT_OLED)
#error "LED requires the OLED task"
#endif
#if defined(SF_SEAT_SLOT) && !defined(SF_SEAT_LED)
#error "EXB slot wiring requires LED support"
#endif

#define SEAT_QUEUE_DEPTH 16U
#define SEAT_TICK_MS 250U
#define SEAT_POLL_MS 10U
#define SEAT_MAX_GAP_MS 80U
#ifdef SF_SEAT_REAL
#define SEAT_SAMPLE_MS SEAT_POLL_MS
#else
#define SEAT_SAMPLE_MS 250U
#endif
/* 消抖后的按下与释放时刻计时。REAL 只响应短按，SIMULATED 保留 D-025。 */
#define SEAT_LOAD_PRESS_MS 1000U
#define SEAT_PAUSE_PRESS_MS 3000U

extern const SeatConfig seat_demo_config;
extern const char *const seat_states[];
extern const char *const seat_loads[];
extern const char *const seat_reasons[];

typedef enum { INPUT_NONE, INPUT_ACTION, INPUT_LOAD, INPUT_PAUSE } SeatInput;

typedef struct {
    bool raw_pressed;
    bool ready;
    bool pressed;
    unsigned int samples;
    uint64_t since_ms;
    uint64_t press_ms;
} SeatButton;

#ifndef SF_SEAT_REAL
typedef struct {
    bool loaded;
    bool paused;
} SeatSimulation;
#endif

typedef enum { USER_SOURCE, SIM_SOURCE, TIMER_SOURCE, IDLE_SOURCE, FSR_SOURCE, SOURCE_COUNT } SeatSource;

typedef struct {
    SeatEvent event;
    SeatSource source;
    uint64_t source_id;
    uint64_t captured_ms;
} SeatMessage;

/* 每个生产者独占自己的计数。重放同一条消息时保留 source_id。 */
typedef struct {
    uint64_t attempts;
    uint32_t dropped;
    bool sample_gap;
} SeatProducer;

typedef struct {
    SeatMachine seat;
    uint64_t last_id[SOURCE_COUNT];
    uint32_t rejected;
} SeatManager;

SeatInput seat_button_sample(SeatButton *button, bool pressed, uint64_t now);
bool seat_button_action(SeatState state, SeatEvent *event);
#ifdef SF_SEAT_REAL
/* 每次 GPIO 读取后调用。返回 true 时投递一条事件，队列失败也要继续调用。 */
bool seat_fsr_step(FsrLoad *input, int level, uint64_t measured_ms, uint64_t now_ms,
                   bool retry_loss, SeatEvent *event);
#else
void seat_sim_control(SeatSimulation *sim, SeatInput input);
bool seat_sim_sample(SeatSimulation sim, uint64_t now, SeatEvent *event);
#endif
SeatEvent seat_clock_event(SeatTimer timer, uint64_t now, uint64_t notified);
bool seat_post(SeatProducer *producer, SeatSource source, SeatEvent event, uint64_t now,
               bool (*write_copy)(SeatMessage *));
bool seat_consume(SeatManager *manager, SeatMessage *message, uint64_t now);

#endif
