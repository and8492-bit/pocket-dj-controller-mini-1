#ifndef MIDI_ACTIVITY_LED_H
#define MIDI_ACTIVITY_LED_H
#include "board_pins.h"

static uint32_t led_last_toggle;
static uint8_t led_warning_active;
static uint8_t led_on;

static void midi_activity_led_write(uint8_t on)
{
    const board_pin_t *pin = &board_pins[BOARD_LED_D2];
    pin->port->BSHR = 1u << (pin->bit + (on ? 0u : 16u));
    led_on = on;
}

static void midi_activity_led_init(void)
{
    // D2/PC0 drives both LEDs. Preload HIGH before enabling the output.
    const board_pin_t *pin = &board_pins[BOARD_LED_D2];
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOC;
    led_warning_active = 0;
    midi_activity_led_write(1);
    pin->port->CFGLR = (pin->port->CFGLR & ~(0xfu << (4 * pin->bit))) |
        ((GPIO_Speed_10MHz | GPIO_CNF_OUT_PP) << (4 * pin->bit));
}

static void midi_activity_led_update(uint8_t warning, uint32_t now)
{
    if (!warning) {
        if (led_warning_active) {
            led_warning_active = 0;
            midi_activity_led_write(1);
        }
        return;
    }
    if (!led_warning_active) {
        led_warning_active = 1;
        led_last_toggle = now;
        midi_activity_led_write(0);
    } else if ((uint32_t)(now - led_last_toggle) >= 250u * DELAY_MS_TIME) {
        led_last_toggle = now;
        midi_activity_led_write(!led_on);
    }
}
#endif
