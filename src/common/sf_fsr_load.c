#include "sf_fsr_load.h"

#include <stdbool.h>
#include <stddef.h>

SeatLoad sf_fsr_classify(int level, uint64_t run_ms)
{
    if (level == 0 && run_ms >= SF_FSR_PRESS_MS) {
        return SF_LOAD_PRESENT;
    }
    if (level == 1 && run_ms >= SF_FSR_RELEASE_MS) {
        return SF_LOAD_EMPTY;
    }
    return SF_LOAD_UNKNOWN;
}

static FsrStatus invalidate(FsrLoad *input, uint64_t now_ms)
{
    /* 时钟回退也不能让旧读数在恢复阶段重新生效。 */
    uint64_t cutoff = now_ms > input->now_ms ? now_ms : input->now_ms;
    *input = (FsrLoad){.status = SF_FSR_LOST, .now_ms = cutoff};
    return SF_FSR_LOST;
}

static bool expired(const FsrLoad *input, uint64_t now_ms)
{
    if (input->candidate == SF_LOAD_UNKNOWN) {
        return false;
    }
    return now_ms - input->measured_ms > SF_FSR_MAX_GAP_MS ||
           (input->status == SF_FSR_WAITING && now_ms - input->waiting_ms >= SF_FSR_UNSETTLED_MS);
}

FsrStatus sf_fsr_check(FsrLoad *input, uint64_t now_ms)
{
    if (input == NULL) {
        return SF_FSR_LOST;
    }
    if (now_ms < input->now_ms || expired(input, now_ms)) {
        return invalidate(input, now_ms);
    }
    input->now_ms = now_ms;
    return input->status;
}

FsrStatus sf_fsr_update(FsrLoad *input, int level, uint64_t measured_ms, uint64_t now_ms)
{
    if (input == NULL) {
        return SF_FSR_LOST;
    }
    if ((level != 0 && level != 1) || now_ms < input->now_ms || measured_ms > now_ms ||
        now_ms - measured_ms > SF_FSR_MAX_GAP_MS || expired(input, now_ms) ||
        (input->status == SF_FSR_LOST && measured_ms <= input->now_ms) ||
        (input->candidate != SF_LOAD_UNKNOWN && measured_ms <= input->measured_ms)) {
        return invalidate(input, now_ms);
    }

    SeatLoad candidate = level == 0 ? SF_LOAD_PRESENT : SF_LOAD_EMPTY;
    if (input->candidate != candidate) {
        if (input->candidate == SF_LOAD_UNKNOWN || input->status == SF_FSR_READY) {
            input->waiting_ms = measured_ms;
        }
        input->candidate = candidate;
        input->since_ms = measured_ms;
    }
    input->now_ms = now_ms;
    input->measured_ms = measured_ms;
    SeatLoad confirmed = sf_fsr_classify(level, measured_ms - input->since_ms);
    if (confirmed == SF_LOAD_UNKNOWN) {
        input->status = SF_FSR_WAITING;
    } else {
        input->stable = confirmed;
        input->confirmed_ms = measured_ms;
        input->status = SF_FSR_READY;
    }
    return input->status;
}
