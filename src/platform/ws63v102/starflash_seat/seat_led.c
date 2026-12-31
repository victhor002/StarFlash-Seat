#include "seat_display.h"

/* chip_definitions.h also tests identifiers for other SoCs. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wundef"
#include "gpio.h"
#pragma GCC diagnostic pop
#include "pinctrl.h"
#include "soc_osal.h"

#define LED_TAG "[StarFlash-Seat] " SEAT_DISPLAY_ID " LED "

/* SSL VER.A has three independent active-high transistor inputs. Only SeatLed owns these. */
#ifdef SF_SEAT_SLOT
static const pin_t pins[] = {[LED_RED] = GPIO_11, [LED_YELLOW] = GPIO_07, [LED_GREEN] = GPIO_08};

/* Keep BEEP passive and remove the SDK red pull-up before task creation. */
static bool pull_low(pin_t pin)
{
    return uapi_pin_get_mode(pin) == HAL_PIO_FUNC_GPIO && uapi_gpio_get_dir(pin) == GPIO_DIRECTION_INPUT &&
           uapi_pin_set_pull(pin, PIN_PULL_TYPE_DOWN) == ERRCODE_SUCC &&
           uapi_pin_get_pull(pin) == PIN_PULL_TYPE_DOWN && uapi_gpio_get_val(pin) == GPIO_LEVEL_LOW;
}

void seat_slot_prepare(void)
{
    bool quiet = pull_low(GPIO_10);
    bool dark = pull_low(pins[LED_RED]);
    osal_printk(LED_TAG "slot BEEP10_low=%u RED11_low=%u\r\n", (unsigned int)quiet, (unsigned int)dark);
}
#else
static const pin_t pins[] = {[LED_RED] = GPIO_07, [LED_YELLOW] = GPIO_02, [LED_GREEN] = GPIO_08};
#endif
static SeatLed active;
static unsigned int claimed;

static bool gpio_output(pin_t pin)
{
    return uapi_pin_get_mode(pin) == HAL_PIO_FUNC_GPIO && uapi_gpio_get_dir(pin) == GPIO_DIRECTION_OUTPUT;
}

static bool stop_leds(pin_t failed)
{
    bool dark = true;
    for (unsigned int i = LED_RED; i <= claimed; ++i) {
        pin_t pin = pins[i];
        if (!gpio_output(pin) || uapi_gpio_set_val(pin, GPIO_LEVEL_LOW) != ERRCODE_SUCC ||
            uapi_gpio_get_output_val(pin) != GPIO_LEVEL_LOW) {
            dark = false;
        }
    }
    osal_printk(LED_TAG "stopped pin=%u mux=%u claimed=%u cleared=%u\r\n", (unsigned int)failed,
                (unsigned int)uapi_pin_get_mode(failed), claimed, (unsigned int)dark);
    return false;
}

bool seat_led_init(void)
{
    /* Never force the mux back from UART2, even if just one of RX/TX is busy. */
    for (unsigned int i = LED_RED; i <= LED_GREEN; ++i) {
        pin_t pin = pins[i];
        unsigned int mode = uapi_pin_get_mode(pin);
        unsigned int dir = uapi_gpio_get_dir(pin);
        osal_printk(LED_TAG "pin=%u mux=%u dir=%u\r\n", (unsigned int)pin, mode, dir);
        if (mode != HAL_PIO_FUNC_GPIO || dir != GPIO_DIRECTION_INPUT) {
            return stop_leds(pin);
        }
    }
    for (unsigned int i = LED_RED; i <= LED_GREEN; ++i) {
        pin_t pin = pins[i];
        if (uapi_pin_get_mode(pin) != HAL_PIO_FUNC_GPIO || uapi_gpio_get_dir(pin) != GPIO_DIRECTION_INPUT ||
            uapi_pin_set_pull(pin, PIN_PULL_TYPE_DISABLE) != ERRCODE_SUCC ||
            uapi_gpio_set_dir(pin, GPIO_DIRECTION_OUTPUT) != ERRCODE_SUCC) {
            return stop_leds(pin);
        }
        claimed = i;
        /* V150 rejects set_val in input mode. Clear each output before enabling the next. */
        if (!gpio_output(pin) || uapi_gpio_set_val(pin, GPIO_LEVEL_LOW) != ERRCODE_SUCC ||
            uapi_gpio_get_output_val(pin) != GPIO_LEVEL_LOW) {
            return stop_leds(pin);
        }
    }
    return true;
}

bool seat_led_apply(SeatLed color)
{
#ifdef SF_SEAT_SLOT
    if (uapi_pin_get_mode(GPIO_10) != HAL_PIO_FUNC_GPIO || uapi_gpio_get_dir(GPIO_10) != GPIO_DIRECTION_INPUT ||
        uapi_pin_get_pull(GPIO_10) != PIN_PULL_TYPE_DOWN || uapi_gpio_get_val(GPIO_10) != GPIO_LEVEL_LOW) {
        return stop_leds(GPIO_10);
    }
#endif
    for (unsigned int i = LED_RED; i <= LED_GREEN; ++i) {
        pin_t pin = pins[i];
        gpio_level_t expected = i == active ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW;
        if (!gpio_output(pin) || uapi_pin_get_pull(pin) != PIN_PULL_TYPE_DISABLE ||
            uapi_gpio_get_output_val(pin) != expected) {
            return stop_leds(pin);
        }
    }
    if (active == color) {
        return true;
    }
    if (active != LED_OFF) {
        pin_t pin = pins[active];
        if (uapi_gpio_set_val(pin, GPIO_LEVEL_LOW) != ERRCODE_SUCC ||
            uapi_gpio_get_output_val(pin) != GPIO_LEVEL_LOW) {
            return stop_leds(pin);
        }
    }
    if (color != LED_OFF) {
        pin_t pin = pins[color];
        if (!gpio_output(pin) || uapi_gpio_set_val(pin, GPIO_LEVEL_HIGH) != ERRCODE_SUCC ||
            uapi_gpio_get_output_val(pin) != GPIO_LEVEL_HIGH) {
            return stop_leds(pin);
        }
    }
    active = color;
    return true;
}
