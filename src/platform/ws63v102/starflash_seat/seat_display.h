#ifndef STARFLASH_SEAT_DISPLAY_H
#define STARFLASH_SEAT_DISPLAY_H

#include "seat_flow.h"

#if defined(SF_SEAT_SLOT)
#define SEAT_DISPLAY_ID "SF-D4-SLOT-01"
#elif defined(SF_SEAT_LED)
#define SEAT_DISPLAY_ID "SF-D4-LED-01"
#else
#define SEAT_DISPLAY_ID "SF-D4-OLED-01"
#endif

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

#ifdef SF_SEAT_LED
typedef enum { LED_OFF, LED_RED, LED_YELLOW, LED_GREEN } SeatLed;

SeatLed seat_led_color(const SeatDisplay *view, uint64_t reason_ms, uint64_t now);
#ifdef SF_SEAT_SLOT
void seat_slot_prepare(void);
#endif
bool seat_led_init(void);
bool seat_led_apply(SeatLed color);
#endif

/* Only SeatDisplay accesses the panel. A write failure invalidates the entire frame. */
bool seat_oled_init(void);
bool seat_oled_refresh(const SeatDisplay *view, bool *changed);
void seat_oled_stop(void);

#endif
