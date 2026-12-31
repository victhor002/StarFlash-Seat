#include "seat_display.h"

#include <string.h>
/* chip_definitions.h also tests identifiers for other SoCs. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include "i2c.h"
#pragma GCC diagnostic pop
#include "pinctrl.h"
#include "soc_osal.h"

#define OLED_TAG "[StarFlash-Seat] " SEAT_DISPLAY_ID " OLED"
#define OLED_ADDR 0x3CU
#define OLED_BAUD 100000U
#define OLED_COMMAND 0x00U
#define OLED_DATA 0x40U
/* The polling driver locks interrupts for the data portion of each write. */
#define BLOCK_WIDTH 8U

static bool oled_write(uint8_t *bytes, uint32_t length)
{
    if (uapi_pin_get_mode(GPIO_15) != PIN_MODE_2 || uapi_pin_get_mode(GPIO_16) != PIN_MODE_2) {
        osal_printk(OLED_TAG " pinmux changed\r\n");
        return false;
    }
    i2c_data_t data = { .send_buf = bytes, .send_len = length };
    errcode_t result = uapi_i2c_master_write(I2C_BUS_1, OLED_ADDR, &data);
    if (result != ERRCODE_SUCC) {
        osal_printk(OLED_TAG " write failed ctrl=0x%x rc=0x%x\r\n", (unsigned int)bytes[0], (unsigned int)result);
        return false;
    }
    return true;
}

static bool oled_setup(void)
{
    /* A reset of the host can leave the panel powered and scrolling. */
    uint8_t geometry[] = { OLED_COMMAND, 0xAE, 0x2E, 0xA8, 0x3F, 0xD3, 0x00, 0x40 };
    uint8_t scan[] = { OLED_COMMAND, 0xA1, 0xC8, 0xDA, 0x12, 0x20, 0x02 }; /* Page mode. */
    uint8_t timing[] = { OLED_COMMAND, 0xD5, 0x80, 0xD9, 0xF1, 0xDB, 0x20 };
    uint8_t pump[] = { OLED_COMMAND, 0x81, 0x7F, 0xA4, 0xA6, 0x8D, 0x14 };
    return oled_write(geometry, sizeof(geometry)) && oled_write(scan, sizeof(scan)) &&
           oled_write(timing, sizeof(timing)) && oled_write(pump, sizeof(pump));
}

/* The standalone 020 setup keeps the panel off until the first complete frame. */
static bool first_frame;
static uint8_t previous[SEAT_OLED_PAGES][SEAT_OLED_WIDTH];

bool seat_oled_init(void)
{
    if (uapi_pin_set_mode(GPIO_16, PIN_MODE_2) != ERRCODE_SUCC ||
        uapi_pin_set_mode(GPIO_15, PIN_MODE_2) != ERRCODE_SUCC) {
        osal_printk(OLED_TAG " pin setup failed\r\n");
        return false;
    }
    errcode_t result = uapi_i2c_master_init(I2C_BUS_1, OLED_BAUD, 0);
    if (result != ERRCODE_SUCC) {
        osal_printk(OLED_TAG " init failed rc=0x%x\r\n", (unsigned int)result);
        return false;
    }

    first_frame = true;
    if (!oled_setup()) {
        seat_oled_stop();
        return false;
    }
    return true;
}

void seat_oled_stop(void)
{
    (void)uapi_i2c_deinit(I2C_BUS_1);
}

static bool update_page(unsigned int page, const uint8_t *pixels, bool *changed)
{
    unsigned int begin = 0;
    unsigned int end = SEAT_OLED_WIDTH;
    if (!first_frame) {
        while (begin < end && pixels[begin] == previous[page][begin]) {
            begin++;
        }
        if (begin == end) {
            return true;
        }
        while (pixels[end - 1] == previous[page][end - 1]) {
            end--;
        }
    }
    uint8_t position[] = {
        OLED_COMMAND, (uint8_t)(0xB0U + page), (uint8_t)(begin & 0x0FU), (uint8_t)(0x10U | (begin >> 4))
    };
    if (!oled_write(position, sizeof(position))) {
        return false;
    }
    for (unsigned int x = begin; x < end; x += BLOCK_WIDTH) {
        uint8_t block[BLOCK_WIDTH + 1] = { OLED_DATA };
        unsigned int count = end - x < BLOCK_WIDTH ? end - x : BLOCK_WIDTH;
        memcpy(block + 1, pixels + x, count);
        if (!oled_write(block, count + 1)) {
            return false;
        }
    }
    memcpy(previous[page], pixels, SEAT_OLED_WIDTH);
    *changed = true;
    return true;
}

bool seat_oled_refresh(const SeatDisplay *view, bool *changed)
{
    *changed = false;
    for (unsigned int page = 0; page < SEAT_OLED_PAGES; page++) {
        uint8_t pixels[SEAT_OLED_WIDTH];
        seat_display_page(view, page, pixels);
        if (!update_page(page, pixels, changed)) {
            return false;
        }
    }
    if (first_frame) {
        uint8_t display_on[] = { OLED_COMMAND, 0xAF };
        if (!oled_write(display_on, sizeof(display_on))) {
            return false;
        }
        first_frame = false;
    }
    return true;
}
