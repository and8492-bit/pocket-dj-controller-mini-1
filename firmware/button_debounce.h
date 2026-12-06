#ifndef BUTTON_DEBOUNCE_H
#define BUTTON_DEBOUNCE_H
#include <stdint.h>

typedef struct {
    uint32_t changed_at;
    uint8_t candidate;
    uint8_t stable;
} button_debounce_t;

static inline void button_update(button_debounce_t *b, uint8_t pressed,
                                 uint32_t now, uint32_t interval)
{
    if (pressed != b->candidate) {
        b->candidate = pressed;
        b->changed_at = now;
    }
    if ((uint32_t)(now - b->changed_at) >= interval)
        b->stable = b->candidate;
}
#endif
