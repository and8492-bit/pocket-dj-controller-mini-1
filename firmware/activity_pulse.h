#ifndef ACTIVITY_PULSE_H
#define ACTIVITY_PULSE_H
#include <stdint.h>

typedef struct {
    uint32_t last_sequence;
    uint32_t last_activity;
    uint8_t lit;
} activity_pulse_t;

// Called only by the main loop. The ISR-owned sequence is read once by
// the caller; no shared flag is cleared, so concurrent events cannot be lost.
static inline uint8_t activity_pulse_update(activity_pulse_t *p,
    uint32_t sequence, uint32_t now, uint32_t duration)
{
    if (sequence != p->last_sequence) {
        p->last_sequence = sequence;
        p->last_activity = now;
        p->lit = 1;
    } else if (p->lit && (uint32_t)(now - p->last_activity) >= duration) {
        p->lit = 0;
    }
    return p->lit;
}

static inline uint8_t activity_led_update(activity_pulse_t *p,
    uint32_t fader_sequence, uint32_t now, uint32_t duration, uint8_t button_held)
{
    // Always service the fader timer, including while the button is held.
    uint8_t fader_lit = activity_pulse_update(p, fader_sequence, now, duration);
    return button_held || fader_lit;
}
#endif
