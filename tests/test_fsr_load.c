#include "sf_fsr_load.h"
#include "sf_seat_state.h"

#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#ifdef NDEBUG
#error "The host tests require assertions"
#endif

/* 逐次采样的合成时钟。每次调用提供一份新读数。 */
static FsrStatus sample(FsrLoad *input, int level, uint64_t ms)
{
    return sf_fsr_update(input, level, ms, ms);
}

static void hold(FsrLoad *input, int level, uint64_t start, unsigned int duration)
{
    for (unsigned int elapsed = 0; elapsed <= duration; elapsed += 20) {
        assert(sample(input, level, start + elapsed) != SF_FSR_LOST);
    }
}

static void thresholds(void)
{
    FsrLoad input = {0};
    assert(sf_fsr_check(&input, 0) == SF_FSR_WAITING);
    assert(input.stable == SF_LOAD_UNKNOWN);
    hold(&input, 0, 0, 380);
    assert(sample(&input, 0, 399) == SF_FSR_WAITING);
    assert(input.candidate == SF_LOAD_PRESENT && input.stable == SF_LOAD_UNKNOWN);
    assert(sample(&input, 0, 400) == SF_FSR_READY);
    assert(input.stable == SF_LOAD_PRESENT && input.confirmed_ms == 400);
    hold(&input, 1, 420, 140);
    assert(sample(&input, 1, 579) == SF_FSR_WAITING);
    assert(input.candidate == SF_LOAD_EMPTY && input.stable == SF_LOAD_PRESENT);
    assert(input.confirmed_ms == 400);
    assert(sf_fsr_update(&input, 1, 580, 594) == SF_FSR_READY);
    assert(input.stable == SF_LOAD_EMPTY && input.confirmed_ms == 580);
    assert(sf_fsr_check(&input, 660) == SF_FSR_READY);
    assert(input.confirmed_ms == 580);
    assert(sf_fsr_check(&input, 661) == SF_FSR_LOST);
    assert(input.stable == SF_LOAD_UNKNOWN && input.candidate == SF_LOAD_UNKNOWN);
}

static void transients(void)
{
    FsrLoad input = {0};
    hold(&input, 1, 0, 200);
    const unsigned int taps[] = {160, 220, 340};
    uint64_t start = 220;
    for (size_t i = 0; i < sizeof(taps) / sizeof(taps[0]); ++i) {
        hold(&input, 0, start, taps[i] - 20);
        assert(input.status == SF_FSR_WAITING && input.stable == SF_LOAD_EMPTY);
        start += taps[i];
        hold(&input, 1, start, 200);
        assert(input.status == SF_FSR_READY && input.stable == SF_LOAD_EMPTY);
        start += 220;
    }
    hold(&input, 0, start, 10400);
    assert(input.stable == SF_LOAD_PRESENT);
    start += 10420;
    for (unsigned int dip = 60; dip <= 80; dip += 20) {
        hold(&input, 1, start, dip - 20);
        assert(input.status == SF_FSR_WAITING && input.stable == SF_LOAD_PRESENT);
        start += dip;
        hold(&input, 0, start, 400);
        assert(input.status == SF_FSR_READY && input.stable == SF_LOAD_PRESENT);
        start += 420;
    }
    /* 跳变一直持续时，不能用有效电平不断刷新旧结论。 */
    for (unsigned int i = 0; i < 50; ++i) {
        assert(sample(&input, (i % 2 == 0) ? 1 : 0, start + 20U * i) == SF_FSR_WAITING);
    }
    assert(input.confirmed_ms == start - 20);
    assert(sample(&input, 1, start + 1000) == SF_FSR_LOST);
    assert(input.stable == SF_LOAD_UNKNOWN);
}

static void invalid_and_recovery(void)
{
    FsrLoad input = {0};
    assert(sf_fsr_check(NULL, 0) == SF_FSR_LOST);
    assert(sample(NULL, 1, 0) == SF_FSR_LOST);
    assert(sf_fsr_classify(2, UINT64_MAX) == SF_LOAD_UNKNOWN);
    hold(&input, 1, 0, 160);
    assert(sample(&input, 1, 160) == SF_FSR_LOST);
    assert(sample(&input, 1, 150) == SF_FSR_LOST);
    assert(sample(&input, 1, 160) == SF_FSR_LOST);
    assert(sample(&input, -1, 180) == SF_FSR_LOST);
    assert(sample(&input, 2, 200) == SF_FSR_LOST);
    assert(sf_fsr_update(&input, 1, 221, 220) == SF_FSR_LOST);
    assert(sf_fsr_update(&input, 1, 230, 311) == SF_FSR_LOST);
    assert(sf_fsr_update(&input, 1, 311, 320) == SF_FSR_LOST);
    assert(sample(&input, 1, 340) == SF_FSR_WAITING);
    assert(sample(&input, 1, 420) == SF_FSR_WAITING);
    assert(sample(&input, 1, 501) == SF_FSR_LOST);
    hold(&input, 1, 521, 140);
    assert(input.stable == SF_LOAD_UNKNOWN);
    assert(sample(&input, 1, 681) == SF_FSR_READY);
    assert(sf_fsr_check(&input, 680) == SF_FSR_LOST);
    assert(sample(&input, 1, 681) == SF_FSR_LOST);
    hold(&input, 0, UINT32_MAX - 200U, 400);
    assert(input.stable == SF_LOAD_PRESENT);
    assert(sample(&input, 0, UINT64_MAX - 500) == SF_FSR_LOST);
    hold(&input, 0, UINT64_MAX - 400, 400);
    assert(input.confirmed_ms == UINT64_MAX);
    assert(sample(&input, 1, 0) == SF_FSR_LOST);
    assert(sample(&input, 1, 100) == SF_FSR_LOST);
}

static void uneven_sampling(void)
{
    FsrLoad input = {0};
    /* 相同样本数、不同时间跨度。允许的最长轮询间隔也不能提前确认。 */
    for (unsigned int i = 0; i < 5; ++i) {
        assert(sample(&input, 0, 80U * i) == SF_FSR_WAITING);
    }
    assert(sample(&input, 0, 400) == SF_FSR_READY);
    assert(sf_fsr_update(&input, 0, 400, 401) == SF_FSR_LOST);
    assert(sf_fsr_update(&input, 1, 402, 410) == SF_FSR_WAITING);
    assert(sf_fsr_update(&input, 1, 401, 411) == SF_FSR_LOST);
    assert(sf_fsr_check(&input, 1000) == SF_FSR_LOST);
    /* 反复断档、长时间静默及重新稳定。 */
    for (unsigned int i = 0; i < 5; ++i) {
        unsigned int start = 1100U + i * 200U;
        assert(sample(&input, 1, start) == SF_FSR_WAITING);
        assert(sample(&input, 1, start + 100) == SF_FSR_LOST);
    }
    hold(&input, 0, 10000, 400);
    assert(input.status == SF_FSR_READY && input.stable == SF_LOAD_PRESENT);
    assert(sf_fsr_check(&input, 20000) == SF_FSR_LOST);
    hold(&input, 1, 20020, 160);
    assert(input.status == SF_FSR_READY && input.stable == SF_LOAD_EMPTY);
}

/* 主机直送 D1 验证时间与失效契约，不涉及板端队列。 */
static void deliver(SeatMachine *seat, const FsrLoad *input)
{
    if (input->status == SF_FSR_WAITING) {
        return;
    }
    SeatEvent event = {.sequence = seat->snapshot.last_sequence + 1, .time_ms = input->now_ms};
    if (input->status == SF_FSR_LOST) {
        event.type = SF_EVENT_DATA_LOST;
    } else {
        event.type = SF_EVENT_SAMPLE;
        event.data.sample.measured_ms = input->confirmed_ms;
        event.data.sample.load = input->stable;
    }
    assert(sf_seat_apply(seat, &event));
}

static void seat_contract(void)
{
    SeatMachine seat;
    SeatConfig config = {.reservation_ms = 30000, .leave_ms = 20000, .stable_samples = 2, .stale_ms = 1000};
    FsrLoad input = {0};
    assert(sf_seat_init(&seat, &config));
    for (unsigned int ms = 0; ms <= 180; ms += 20) {
        sample(&input, 1, ms);
        deliver(&seat, &input);
        assert(seat.snapshot.state == (ms < 180 ? SF_OFFLINE : SF_FREE));
    }
    for (unsigned int ms = 200; ms <= 620; ms += 20) {
        sample(&input, 0, ms);
        deliver(&seat, &input);
        assert(seat.snapshot.state == (ms < 620 ? SF_FREE : SF_ABNORMAL));
    }
    assert(seat.snapshot.last_update_time == 620);
    assert(sample(&input, 1, 701) == SF_FSR_LOST);
    deliver(&seat, &input);
    assert(seat.snapshot.state == SF_OFFLINE && seat.snapshot.load == SF_LOAD_UNKNOWN);
    for (unsigned int ms = 721; ms <= 901; ms += 20) {
        sample(&input, 1, ms);
        deliver(&seat, &input);
        assert(seat.snapshot.state == (ms < 901 ? SF_OFFLINE : SF_ABNORMAL));
    }
    assert(seat.snapshot.load == SF_LOAD_EMPTY);
    SeatEvent tick = {.type = SF_EVENT_TICK, .sequence = seat.snapshot.last_sequence + 1, .time_ms = 1901};
    assert(sf_seat_apply(&seat, &tick));
    assert(seat.snapshot.state == SF_OFFLINE && seat.snapshot.reason == SF_DATA_STALE);
}

/* 040 只记录变化和周期报告。连续时长来自固件，不能用串口行距模拟采样。 */
static void replay(void)
{
    static const struct {
        unsigned int boot;
        unsigned int poll;
        SeatLoad load;
    } changes[] = {
        {1, 53, SF_LOAD_EMPTY},
        {1, 338, SF_LOAD_PRESENT}, {1, 487, SF_LOAD_EMPTY}, /* 轻压 */
        {1, 676, SF_LOAD_PRESENT}, {1, 850, SF_LOAD_EMPTY},
        {1, 1130, SF_LOAD_PRESENT}, {1, 1302, SF_LOAD_EMPTY},
        {1, 1550, SF_LOAD_PRESENT}, {1, 2071, SF_LOAD_EMPTY},
        {1, 2915, SF_LOAD_PRESENT}, /* 按住准备复位 */
        {2, 53, SF_LOAD_PRESENT}, {2, 451, SF_LOAD_EMPTY},
        {2, 652, SF_LOAD_PRESENT}, {2, 874, SF_LOAD_EMPTY} /* 独立复验 */
    };
    FILE *file = fopen("tests/data/fsr_gpio_040.csv", "r");
    assert(file != NULL);
    char line[128];
    assert(fgets(line, sizeof(line), file));
    assert(strcmp(line, "boot,poll,ms,raw,run_ms,edges,gaps,stage\n") == 0);
    unsigned int previous_boot = 0;
    unsigned int previous_poll = 0;
    unsigned int previous_edges = 0;
    uint64_t previous_ms = 0;
    uint64_t previous_start = 0;
    int previous_raw = 0;
    SeatLoad last = SF_LOAD_UNKNOWN;
    size_t rows = 0;
    size_t count = 0;
    size_t complete_runs = 0;
    size_t rejected_press = 0;
    size_t rejected_release = 0;
    while (fgets(line, sizeof(line), file)) {
        unsigned int boot, poll, edges, gaps;
        int raw;
        uint64_t ms, run_ms;
        char stage[32];
        assert(sscanf(line, "%u,%u,%" SCNu64 ",%d,%" SCNu64 ",%u,%u,%31s",
                      &boot, &poll, &ms, &raw, &run_ms, &edges, &gaps, stage) == 8);
        if (boot != previous_boot) {
            assert(boot == previous_boot + 1);
            previous_boot = boot;
            previous_poll = 0;
            previous_edges = 0;
            previous_ms = 0;
            last = SF_LOAD_UNKNOWN;
        }
        assert(ms > previous_ms && poll > previous_poll && edges >= previous_edges);
        assert(gaps == 0 && run_ms <= ms && (raw == 0 || raw == 1));
        /* 仅一次跳变时，两条报告的 run_ms 能定位相邻两段的起点。
         * 结束时已变为另一电平，用整个区间长度检查短脉冲的上界。 */
        uint64_t start = ms - run_ms;
        if (previous_poll != 0 && edges == previous_edges + 1) {
            assert(start > previous_ms && raw != previous_raw);
            uint64_t span = start - previous_start;
            SeatLoad result = sf_fsr_classify(previous_raw, span);
            if (previous_raw == 0 && span <= 340) {
                assert(result == SF_LOAD_UNKNOWN);
                rejected_press++;
            } else if (previous_raw == 1 && span <= 80) {
                assert(result == SF_LOAD_UNKNOWN);
                rejected_release++;
            } else {
                assert(result == (previous_raw == 0 ? SF_LOAD_PRESENT : SF_LOAD_EMPTY));
            }
            complete_runs++;
        }
        previous_start = start;
        previous_raw = raw;
        previous_ms = ms;
        previous_poll = poll;
        previous_edges = edges;
        rows++;
        SeatLoad load = sf_fsr_classify(raw, run_ms);
        if (load == SF_LOAD_UNKNOWN || load == last) {
            continue;
        }
        assert(count < sizeof(changes) / sizeof(changes[0]));
        assert(boot == changes[count].boot && poll == changes[count].poll && load == changes[count].load);
        printf("boot=%u poll=%u stage=%s ms=%" PRIu64 " load=%s\n", boot, poll, stage, ms,
               load == SF_LOAD_PRESENT ? "PRESENT" : "EMPTY");
        last = load;
        count++;
    }
    assert(feof(file) && !ferror(file));
    assert(fclose(file) == 0);
    assert(rows == 97 && count == sizeof(changes) / sizeof(changes[0]));
    assert(complete_runs == 23 && rejected_press == 4 && rejected_release == 3);
    printf("040: %zu reports, %zu complete runs, %zu short lows and %zu short highs rejected\n",
           rows, complete_runs, rejected_press, rejected_release);
}

int main(void)
{
    thresholds();
    transients();
    invalid_and_recovery();
    uneven_sampling();
    seat_contract();
    replay();
    puts("PASS FSR thresholds, transients, recovery, D1 contract and 040 replay");
    return 0;
}
