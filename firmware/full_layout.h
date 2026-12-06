#ifndef FULL_LAYOUT_H
#define FULL_LAYOUT_H
#include "board_pins.h"
#include "jog_decoder.h"
#include "jog_touch.h"

typedef struct {
    uint8_t input;
    uint8_t note;
    button_debounce_t debounce;
    uint8_t sent;
} layout_button_t;
static layout_button_t layout_buttons[] = {
    {BOARD_LEFT_PLAY, 66, {0}, 0},
    {BOARD_LIB_PUSH, 67, {0}, 0},
    {BOARD_LEFT_CUE, 68, {0}, 0},
    {BOARD_RIGHT_PLAY, 69, {0}, 0},
    {BOARD_RIGHT_CUE, 70, {0}, 0},
    {BOARD_LEFT_LOAD, 71, {0}, 0},
    {BOARD_RIGHT_LOAD, 72, {0}, 0},
};
typedef struct {
    uint8_t a, b;
    jog_decoder_t decoder;
    int16_t pending;
    uint8_t cc, edges;
} layout_encoder_t;
static layout_encoder_t layout_encoders[] = {
    {BOARD_LEFT_JOG_A, BOARD_LEFT_JOG_B, {0}, 0, 17, 2},
    {BOARD_LIB_A, BOARD_LIB_B, {0}, 0, 18, 4}, // 24 pulses / 24 detents.
    {BOARD_RIGHT_JOG_A, BOARD_RIGHT_JOG_B, {0}, 0, 19, 2},
};
static jog_touch_t layout_jog_touch[2];
#define JOG_TOUCH_IDLE_TICKS (JOG_TOUCH_IDLE_MS * DELAY_MS_TIME)

static uint8_t layout_phase(const layout_encoder_t *encoder,
    const uint8_t levels[BOARD_BANK_COUNT])
{
    return (uint8_t)((board_high(encoder->a, levels) << 1) |
        board_high(encoder->b, levels));
}

static void full_layout_init(void)
{
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC |
        RCC_APB2Periph_GPIOD | RCC_APB2Periph_AFIO;
    // ch32fun equivalent of pinV32_DisconnectDebug(PD_1), before pull-up.
    AFIO->PCFR1 |= 0x04000000u;
    for (uint8_t i = 0; i < BOARD_FADER; ++i) {
        const board_pin_t *pin = &board_pins[i];
        uint32_t shift = 4u * pin->bit;
        pin->port->BSHR = 1u << pin->bit;
        pin->port->CFGLR = (pin->port->CFGLR & ~(0xfu << shift)) |
            ((GPIO_Speed_In | GPIO_CNF_IN_PUPD) << shift);
    }
    uint8_t levels[BOARD_BANK_COUNT];
    board_sample(levels);
    for (uint8_t i = 0; i < sizeof(layout_buttons)/sizeof(layout_buttons[0]); ++i) {
        layout_button_t *button = &layout_buttons[i];
        uint8_t pressed = !board_high(button->input, levels);
        button->debounce = (button_debounce_t){0};
        button->debounce.candidate = button->debounce.stable = pressed;
        button->sent = pressed; // No invented press at boot.
    }
    for (uint8_t i = 0; i < 3; ++i) {
        layout_encoder_t *encoder = &layout_encoders[i];
        encoder->decoder = (jog_decoder_t){0};
        encoder->pending = 0;
        (void)jog_decoder_update_edges(&encoder->decoder,
            layout_phase(encoder, levels), encoder->edges);
    }
    layout_jog_touch[0] = layout_jog_touch[1] = (jog_touch_t){0};
}

static void full_layout_scan_encoder(layout_encoder_t *encoder, uint8_t state,
    uint32_t now)
{
    uint8_t previous = encoder->decoder.previous;
    int8_t step = jog_decoder_update_edges(&encoder->decoder, state,
        encoder->edges);
    uint8_t transition = previous ^ state;
    if (encoder->cc != 18 && (transition == 1 || transition == 2))
        // Same timestamp as the idle check; a later SysTick can underflow it.
        jog_touch_activity(&layout_jog_touch[encoder->cc == 19], now);
    if (step > 0 && encoder->pending < 127) ++encoder->pending;
    else if (step < 0 && encoder->pending > -127) --encoder->pending;
}

static void scan_full_layout(void)
{
    if (full_layout_touch_reset_requested) {
        full_layout_touch_reset_requested = 0;
        jog_touch_reset(&layout_jog_touch[0]);
        jog_touch_reset(&layout_jog_touch[1]);
    }
    uint32_t now = (uint32_t)SysTick->CNT;
    uint8_t levels[BOARD_BANK_COUNT];
    board_sample(levels);
    for (uint8_t i = 0; i < sizeof(layout_buttons)/sizeof(layout_buttons[0]); ++i) {
        layout_button_t *button = &layout_buttons[i];
        button_update(&button->debounce, !board_high(button->input, levels),
            now, 15u * DELAY_MS_TIME);
    }
    for (uint8_t i = 0; i < 3; ++i)
        full_layout_scan_encoder(&layout_encoders[i],
            layout_phase(&layout_encoders[i], levels), now);

    if (!midi_send_ready()) return; // Collect ACK before considering release.
    uint8_t playing = deck_status & DECK_PLAYING_MASK;
    for (uint8_t i = 0; i < sizeof(layout_buttons)/sizeof(layout_buttons[0]); ++i) {
        layout_button_t *button = &layout_buttons[i];
        if (button->debounce.stable != button->sent) {
            uint8_t msg[4] = {9, 0x90, button->note,
                button->debounce.stable ? 127 : 0};
            midi_send(msg, 4);
            button->sent = button->debounce.stable;
            return;
        }
    }
    for (uint8_t deck = 0; deck < 2; ++deck) {
        jog_touch_t *touch = &layout_jog_touch[deck];
        // Release a held touch before sending pitch bend, even mid-rotation.
        if ((touch->held && (playing & (1u << deck))) ||
            jog_touch_release_due(touch, now, JOG_TOUCH_IDLE_TICKS,
                layout_encoders[deck ? 2 : 0].pending)) {
            uint8_t msg[4] = {8, 0x80, (uint8_t)(60 + deck), 0};
            midi_send(msg, 4);
            touch->held = touch->reset_release = 0;
            return;
        }
    }
    for (uint8_t i = 0; i < 3; ++i) {
        layout_encoder_t *encoder = &layout_encoders[i];
        if (!encoder->pending) continue;
        uint8_t value = encoder->pending > 0 ? 1 : 127;
        uint8_t deck = encoder->cc == 19;
        uint8_t is_jog = encoder->cc != 18;
        uint8_t pitch_bend = is_jog && (playing & (1u << deck));
        if (is_jog && !pitch_bend) {
            uint8_t packet[8];
            uint8_t len = jog_touch_packet(&layout_jog_touch[deck],
                (uint8_t)(60 + deck), encoder->cc, value, packet);
            midi_send(packet, len); // On then CC, no added timing delay.
            layout_jog_touch[deck].held = 1;
        } else {
            uint8_t cc = pitch_bend ? (uint8_t)(20 + deck) : encoder->cc;
            uint8_t msg[4] = {11, 0xb0, cc, value};
            midi_send(msg, 4);
        }
        encoder->pending += encoder->pending > 0 ? -1 : 1;
        return;
    }
}
#endif
