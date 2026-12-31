#ifndef SF_SLE_FRAME_H
#define SF_SLE_FRAME_H

#include <stdbool.h>
#include <stdint.h>

#define SF_NAME "SF-SEAT-D5-01"
#define SF_SERVICE 0xABCDU
#define SF_PROPERTY 0x1122U
#define SF_WRITE 1U
#define SF_NOTIFY 2U
#define SF_FRAME_MAX 9U

typedef struct {
    uint16_t len;
    uint8_t bytes[SF_FRAME_MAX];
} sf_frame;

bool sf_target(const uint8_t *data, uint8_t len);
bool sf_encode(sf_frame *out, uint8_t kind, uint8_t seq);
bool sf_matches(const sf_frame *frame, uint8_t kind, uint8_t seq);
void sf_copy(sf_frame *out, const uint8_t *bytes, uint16_t len);

#endif
