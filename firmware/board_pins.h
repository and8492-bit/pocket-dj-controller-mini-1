#ifndef BOARD_PINS_H
#define BOARD_PINS_H
#include <stdint.h>

// Electrical nets and routed U1 pads in hardware/v1.1/review/pin-map.csv.
// Duplicate module pads 10/16, 11/14 and 12/15 are the SAME GPIO.
#define PDC_BOARD_PINS(X) \
    X(LEFT_JOG_A,  D, 5,  1) \
    X(LEFT_JOG_B,  D, 6,  2) \
    X(LEFT_LOAD,   C, 1,  5) \
    X(LIB_PUSH,    C, 2,  6) \
    X(LIB_A,       D, 1,  9) \
    X(LIB_B,       C, 3,  8) \
    X(RIGHT_LOAD,  C, 5, 10) \
    X(RIGHT_JOG_A, C, 6, 11) \
    X(RIGHT_JOG_B, C, 7, 12) \
    X(LEFT_CUE,    D, 2, 20) \
    X(LEFT_PLAY,   C, 4, 19) \
    X(RIGHT_CUE,   D, 0, 13) \
    X(RIGHT_PLAY,  A, 2, 17) \
    X(FADER,       A, 1, 18) \
    X(LED_D2,      C, 0,  7)

enum { BOARD_BANK_A, BOARD_BANK_C, BOARD_BANK_D, BOARD_BANK_COUNT };
#define BOARD_ENUM(name, port, bit, pad) BOARD_##name,
enum { PDC_BOARD_PINS(BOARD_ENUM) BOARD_PIN_COUNT };
#undef BOARD_ENUM

typedef struct {
    GPIO_TypeDef *port;
    uint8_t bit;
    uint8_t bank;
} board_pin_t;
#define BOARD_VALUE(name, port, bit, pad) {GPIO##port, bit, BOARD_BANK_##port},
static const board_pin_t board_pins[] = { PDC_BOARD_PINS(BOARD_VALUE) };
#undef BOARD_VALUE
#define BOARD_FADER_ADC_CHANNEL 1u
#define JOG_TOUCH_IDLE_MS 400u

static inline void board_sample(uint8_t levels[BOARD_BANK_COUNT])
{
    levels[BOARD_BANK_A] = (uint8_t)GPIOA->INDR;
    levels[BOARD_BANK_C] = (uint8_t)GPIOC->INDR;
    levels[BOARD_BANK_D] = (uint8_t)GPIOD->INDR;
}

static inline uint8_t board_high(uint8_t id,
    const uint8_t levels[BOARD_BANK_COUNT])
{
    return (uint8_t)((levels[board_pins[id].bank] >> board_pins[id].bit) & 1u);
}
#endif
