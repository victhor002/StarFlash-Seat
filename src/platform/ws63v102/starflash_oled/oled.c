#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "app_init.h"
/* chip_definitions.h also tests identifiers for other SoCs. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include "i2c.h"
#pragma GCC diagnostic pop
#include "pinctrl.h"
#include "soc_osal.h"

#define OLED_TAG "[StarFlash-Seat] SF-020-01 OLED"
#define OLED_STACK_SIZE 4096U
#define OLED_PRIORITY 24U
#define OLED_ADDR 0x3CU
#define OLED_BAUD 100000U
#define OLED_WIDTH 128U
#define OLED_PAGES 8U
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

/* One vertical byte per column. Enlarge each 5x7 letter to 40x56, centered vertically. */
static uint8_t pattern_column(unsigned int page, unsigned int x, bool show_b)
{
    static const uint8_t letter_a[] = { 0x7E, 0x09, 0x09, 0x09, 0x7E };
    static const uint8_t letter_b[] = { 0x7F, 0x49, 0x49, 0x49, 0x36 };
    if (x == 0 || x == OLED_WIDTH - 1) {
        return 0xFF;
    }
    uint8_t pixels = 0;
    if (page == 0) {
        pixels = 0x01;
    } else if (page == OLED_PAGES - 1) {
        pixels = 0x80;
    }
    if (x >= 44 && x < 84) {
        const uint8_t *letter = show_b ? letter_b : letter_a;
        unsigned int column = letter[(x - 44) / 8];
        if ((column << 1) & (1U << page)) {
            pixels |= 0x0F;
        }
        if (column & (1U << page)) {
            pixels |= 0xF0;
        }
    }
    unsigned int marker = show_b ? 104 : 8;
    if (x >= marker && x < marker + 16 && (page == 3 || page == 4)) {
        pixels = 0xFF;
    }
    return pixels;
}

static bool draw_frame(bool show_b)
{
    uint8_t block[BLOCK_WIDTH + 1] = { OLED_DATA };
    for (unsigned int page = 0; page < OLED_PAGES; page++) {
        uint8_t position[] = { OLED_COMMAND, (uint8_t)(0xB0 + page), 0x00, 0x10 };
        if (!oled_write(position, sizeof(position))) {
            return false;
        }
        for (unsigned int x = 0; x < OLED_WIDTH; x += BLOCK_WIDTH) {
            for (unsigned int i = 0; i < BLOCK_WIDTH; i++) {
                block[i + 1] = pattern_column(page, x + i, show_b);
            }
            if (!oled_write(block, sizeof(block))) {
                osal_printk(OLED_TAG " page=%u x=%u\r\n", page, x);
                return false;
            }
        }
    }
    return true;
}

static int oled_task(void *arg)
{
    (void)arg;
    osal_printk(OLED_TAG " started i2c=1 sda=15 scl=16 addr=0x%x hz=%u\r\n", OLED_ADDR, OLED_BAUD);
    osal_msleep(200);
    if (uapi_pin_set_mode(GPIO_16, PIN_MODE_2) != ERRCODE_SUCC ||
        uapi_pin_set_mode(GPIO_15, PIN_MODE_2) != ERRCODE_SUCC) {
        osal_printk(OLED_TAG " pin setup failed\r\n");
        return -1;
    }
    errcode_t result = uapi_i2c_master_init(I2C_BUS_1, OLED_BAUD, 0);
    if (result != ERRCODE_SUCC) {
        osal_printk(OLED_TAG " init failed rc=0x%x\r\n", (unsigned int)result);
        return -1;
    }

    /* Keep the panel off until all 1024 bytes of the first frame have been written. */
    uint8_t display_on[] = { OLED_COMMAND, 0xAF };
    if (oled_setup() && draw_frame(false) && oled_write(display_on, sizeof(display_on))) {
        unsigned int frame = 1;
        bool show_b = false;
        do {
            osal_printk(OLED_TAG " frame=%u pattern=%s\r\n", frame, show_b ? "B-right" : "A-left");
            osal_msleep(2000);
            frame++;
            show_b = !show_b;
        } while (draw_frame(show_b));
    }
    osal_printk(OLED_TAG " stopped\r\n");
    (void)uapi_i2c_deinit(I2C_BUS_1);
    return -1;
}

static void starflash_oled_entry(void)
{
    /* app_run executes before osKernelStart. Keep task creation and priority setup together. */
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(oled_task, NULL, "StarFlash", OLED_STACK_SIZE);
    if (task == NULL) {
        osal_kthread_unlock();
        osal_printk(OLED_TAG " task creation failed\r\n");
        return;
    }
    int priority_status = osal_kthread_set_priority(task, OLED_PRIORITY);
    osal_kfree(task);
    osal_kthread_unlock();
    if (priority_status != OSAL_SUCCESS) {
        osal_printk(OLED_TAG " using default task priority\r\n");
    }
}

app_run(starflash_oled_entry);
