#ifndef JOG_DECODER_H
#define JOG_DECODER_H
#include <stdint.h>

typedef struct {
    uint8_t previous;
    int8_t quarter_steps;
    uint8_t initialized;
} jog_decoder_t;

// Input bits: bit 1 = A, bit 0 = B; 1 means high (internal pull-up).
// A bounce that reverses direction cancels itself; both bits changing at
// once is ignored. "edges" is 4 for jog A or 2 for the library's 30 clicks
// / 15 pulses per turn. Both require consecutive valid phase transitions.
static inline int8_t jog_decoder_update_edges(jog_decoder_t *j,
    uint8_t state, uint8_t edges)
{
    state &= 3;
    if (!j->initialized) {
        j->previous = state;
        j->initialized = 1;
        return 0;
    }
    uint8_t previous = j->previous;
    uint8_t transition = (previous << 2) | state;
    j->previous = state;
    if ((previous ^ state) == 3) {
        j->quarter_steps = 0;
        return 0;
    }
    int8_t delta = 0;
    switch (transition) {
    case 0x1: case 0x7: case 0xe: case 0x8: delta = 1; break;
    case 0x2: case 0xb: case 0xd: case 0x4: delta = -1; break;
    default: break;
    }
    if (!delta) return 0;
    // Opposing transitions cancel partial progress (contact bounce).
    j->quarter_steps += delta;
    if (j->quarter_steps >= edges) {
        j->quarter_steps = 0;
        return 1;
    }
    if (j->quarter_steps <= -(int8_t)edges) {
        j->quarter_steps = 0;
        return -1;
    }
    return 0;
}

static inline int8_t jog_decoder_update(jog_decoder_t *j, uint8_t state)
{
    return jog_decoder_update_edges(j, state, 4);
}

static inline int8_t jog_decoder_update_half(jog_decoder_t *j, uint8_t state)
{
    return jog_decoder_update_edges(j, state, 2);
}
#endif
