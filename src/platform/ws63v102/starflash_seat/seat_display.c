#include "seat_display.h"

#include <string.h>

static const char *prompt(const SeatSnapshot *snapshot, bool expired)
{
    if (expired || snapshot->load == SF_LOAD_UNKNOWN) {
        return "WAIT FOR STABLE LOAD";
    }
    switch (snapshot->state) {
        case SF_FREE:
            return "USER  RESERVE";
        case SF_RESERVED:
            return snapshot->checked_in ? "CHECKED IN  PRESS FSR" : "USER  CHECK IN";
        case SF_OCCUPIED:
            return "USER  TEMP LEAVE";
        case SF_TEMP_LEAVE:
            return snapshot->departed ? "PRESS FSR TO RETURN" : "RELEASE FSR";
        case SF_ABNORMAL:
            return snapshot->load == SF_LOAD_EMPTY ? "USER  ACKNOWLEDGE" : "RELEASE FSR";
        default:
            return "WAIT FOR DATA";
    }
}

SeatDisplay seat_display_view(const SeatSnapshot *snapshot, uint64_t now)
{
    SeatDisplay view = {
        .state = SF_OFFLINE, .load = SF_LOAD_UNKNOWN, .reason = snapshot->reason,
        .left = "-- ", .prompt = "WAIT FOR DATA"
    };
    if (!snapshot->node_online || snapshot->state == SF_OFFLINE) {
        return view;
    }
    /* A stalled manager must not leave a stale FREE on the panel. */
    if (now < snapshot->last_update_time || now - snapshot->last_update_time >= seat_demo_config.stale_ms) {
        view.reason = SF_DATA_STALE;
        return view;
    }
    view.state = snapshot->state;
    view.load = snapshot->load;
    uint64_t deadline = snapshot->timer.deadline_ms;
    view.prompt = prompt(snapshot, deadline != 0 && now >= deadline);
    if (deadline != 0) {
        uint64_t seconds = deadline > now ? 1U + (deadline - now - 1U) / 1000U : 0U;
        /* The demo uses 30 s and 20 s. Never wrap a longer timer to zero. */
        if (seconds <= 99U) {
            view.left[0] = (char)('0' + seconds / 10U);
            view.left[1] = (char)('0' + seconds % 10U);
            view.left[2] = 'S';
        }
    }
    return view;
}

#ifdef SF_SEAT_LED
SeatLed seat_led_color(const SeatDisplay *view, uint64_t reason_ms, uint64_t now)
{
    switch (view->state) {
        case SF_FREE:
            return view->load == SF_LOAD_EMPTY ? LED_GREEN : LED_OFF;
        case SF_RESERVED:
        case SF_TEMP_LEAVE:
            return LED_YELLOW;
        case SF_OCCUPIED:
            return LED_RED;
        case SF_ABNORMAL:
            /* Anchor the 1 Hz blink to the transition, independent of sample updates. */
            return now >= reason_ms && (now - reason_ms) % 1000U < 500U ? LED_RED : LED_OFF;
        default:
            return LED_OFF;
    }
}
#endif

/* Vertical 5x7 columns, bit 0 at the top. Space is blank. */
static const uint8_t glyphs['_' - ' ' + 1][5] = {
    ['-' - ' '] = {0x08, 0x08, 0x08, 0x08, 0x08},
    ['0' - ' '] = {0x3E, 0x51, 0x49, 0x45, 0x3E},
    ['1' - ' '] = {0x00, 0x42, 0x7F, 0x40, 0x00},
    ['2' - ' '] = {0x62, 0x51, 0x49, 0x49, 0x46},
    ['3' - ' '] = {0x22, 0x41, 0x49, 0x49, 0x36},
    ['4' - ' '] = {0x18, 0x14, 0x12, 0x7F, 0x10},
    ['5' - ' '] = {0x27, 0x45, 0x45, 0x45, 0x39},
    ['6' - ' '] = {0x3C, 0x4A, 0x49, 0x49, 0x30},
    ['7' - ' '] = {0x01, 0x71, 0x09, 0x05, 0x03},
    ['8' - ' '] = {0x36, 0x49, 0x49, 0x49, 0x36},
    ['9' - ' '] = {0x06, 0x49, 0x49, 0x29, 0x1E},
    ['A' - ' '] = {0x7E, 0x09, 0x09, 0x09, 0x7E},
    ['B' - ' '] = {0x7F, 0x49, 0x49, 0x49, 0x36},
    ['C' - ' '] = {0x3E, 0x41, 0x41, 0x41, 0x22},
    ['D' - ' '] = {0x7F, 0x41, 0x41, 0x22, 0x1C},
    ['E' - ' '] = {0x7F, 0x49, 0x49, 0x49, 0x41},
    ['F' - ' '] = {0x7F, 0x09, 0x09, 0x09, 0x01},
    ['G' - ' '] = {0x3E, 0x41, 0x49, 0x49, 0x7A},
    ['H' - ' '] = {0x7F, 0x08, 0x08, 0x08, 0x7F},
    ['I' - ' '] = {0x41, 0x41, 0x7F, 0x41, 0x41},
    ['J' - ' '] = {0x20, 0x40, 0x41, 0x3F, 0x01},
    ['K' - ' '] = {0x7F, 0x08, 0x14, 0x22, 0x41},
    ['L' - ' '] = {0x7F, 0x40, 0x40, 0x40, 0x40},
    ['M' - ' '] = {0x7F, 0x02, 0x0C, 0x02, 0x7F},
    ['N' - ' '] = {0x7F, 0x04, 0x08, 0x10, 0x7F},
    ['O' - ' '] = {0x3E, 0x41, 0x41, 0x41, 0x3E},
    ['P' - ' '] = {0x7F, 0x09, 0x09, 0x09, 0x06},
    ['Q' - ' '] = {0x3E, 0x41, 0x51, 0x21, 0x5E},
    ['R' - ' '] = {0x7F, 0x09, 0x19, 0x29, 0x46},
    ['S' - ' '] = {0x26, 0x49, 0x49, 0x49, 0x32},
    ['T' - ' '] = {0x01, 0x01, 0x7F, 0x01, 0x01},
    ['U' - ' '] = {0x3F, 0x40, 0x40, 0x40, 0x3F},
    ['V' - ' '] = {0x1F, 0x20, 0x40, 0x20, 0x1F},
    ['W' - ' '] = {0x3F, 0x40, 0x38, 0x40, 0x3F},
    ['X' - ' '] = {0x63, 0x14, 0x08, 0x14, 0x63},
    ['Y' - ' '] = {0x07, 0x08, 0x70, 0x08, 0x07},
    ['Z' - ' '] = {0x61, 0x51, 0x49, 0x45, 0x43},
    ['_' - ' '] = {0x40, 0x40, 0x40, 0x40, 0x40}
};

static void text(uint8_t *pixels, unsigned int x, const char *label)
{
    for (; *label && x + 5U <= SEAT_OLED_WIDTH; label++, x += 6U) {
        memcpy(pixels + x, glyphs[*label - ' '], 5);
    }
}

static void title(uint8_t *pixels, const char *state, unsigned int half)
{
    /* Stretch each 4-bit half of a glyph column to one page. */
    static const uint8_t doubled[] = {
        0x00, 0x03, 0x0C, 0x0F, 0x30, 0x33, 0x3C, 0x3F,
        0xC0, 0xC3, 0xCC, 0xCF, 0xF0, 0xF3, 0xFC, 0xFF
    };
    size_t x = (SEAT_OLED_WIDTH - 12U * strlen(state) + 2U) / 2U;
    for (; *state && x <= SEAT_OLED_WIDTH - 10U; state++, x += 12U) {
        const uint8_t *glyph = glyphs[*state - ' '];
        for (unsigned int col = 0; col < 5; col++) {
            uint8_t bits = doubled[((unsigned int)glyph[col] >> (4U * half)) & 15U];
            pixels[x + 2U * col] = bits;
            pixels[x + 2U * col + 1U] = bits;
        }
    }
}

void seat_display_page(const SeatDisplay *view, unsigned int page, uint8_t pixels[SEAT_OLED_WIDTH])
{
    memset(pixels, 0, SEAT_OLED_WIDTH);
    switch (page) {
        case 0:
            text(pixels, 2, "SEAT 01");
            text(pixels, 78, "LEFT");
            text(pixels, 108, view->left);
            break;
        case 1:
        case 2:
            title(pixels, seat_states[view->state], page - 1U);
            break;
        case 3:
        case 6:
            memset(pixels, 0x08, SEAT_OLED_WIDTH);
            break;
        case 4:
            text(pixels, 2, "LOAD");
            text(pixels, 38, seat_loads[view->load]);
            break;
        case 5:
            text(pixels, 2, seat_reasons[view->reason]);
            break;
        case 7:
            text(pixels, 2, view->prompt);
            break;
    }
}
