#include "frame.h"
#include <string.h>

bool sf_target(const uint8_t *data, uint8_t len)
{
    bool found = false;
    if (!data) {
        return false;
    }
    for (unsigned int i = 0; i < len;) {
        unsigned int size = data[i++];
        if (!size || size > len - i) {
            return false;
        }
        if (data[i] == 0x0B) { /* SLE complete local name */
            if (found || size != sizeof(SF_NAME) || memcmp(data + i + 1, SF_NAME, size - 1)) {
                return false;
            }
            found = true;
        }
        i += size;
    }
    return found;
}

void sf_copy(sf_frame *out, const uint8_t *bytes, uint16_t len)
{
    *out = (sf_frame){ .len = bytes ? len : 0 };
    if (bytes && len <= SF_FRAME_MAX) {
        memcpy(out->bytes, bytes, len);
    }
}

bool sf_encode(sf_frame *out, uint8_t kind, uint8_t seq)
{
    if (!out || (kind != SF_WRITE && kind != SF_NOTIFY)) {
        return false;
    }
    *out = (sf_frame){ 9, {0x53, 0x46, 1, kind, seq, 0, 0xFF, 0x5A, 0xA5} };
    if (seq & 1) {
        if (kind == SF_WRITE) {
            *out = (sf_frame){ 9, {0x53, 0x46, 1, kind, seq, 0x11, 0x22, 0x33, 0x44} };
        } else {
            *out = (sf_frame){ 7, {0x53, 0x46, 1, kind, seq, 0xAA, 0x55} };
        }
    }
    return true;
}

bool sf_matches(const sf_frame *frame, uint8_t kind, uint8_t seq)
{
    sf_frame expected;
    return frame && sf_encode(&expected, kind, seq) && frame->len == expected.len &&
           memcmp(frame->bytes, expected.bytes, expected.len) == 0;
}
