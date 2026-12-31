#ifndef STARFLASH_SEAT_DISPLAY_H
#define STARFLASH_SEAT_DISPLAY_H

#include "seat_flow.h"

#define SEAT_OLED_WIDTH 128U
#define SEAT_OLED_PAGES 8U

typedef struct {
    SeatState state;
    SeatLoad load;
    SeatReason reason;
    char left[4];
    const char *prompt;
} SeatDisplay;

SeatDisplay seat_display_view(const SeatSnapshot *snapshot, uint64_t now);
void seat_display_page(const SeatDisplay *view, unsigned int page, uint8_t pixels[SEAT_OLED_WIDTH]);

/* Only SeatDisplay accesses the panel. A write failure invalidates the entire frame. */
bool seat_oled_init(void);
bool seat_oled_refresh(const SeatDisplay *view, bool *changed);
void seat_oled_stop(void);

#endif
