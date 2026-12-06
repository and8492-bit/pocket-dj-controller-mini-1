#ifndef FADER_FILTER_H
#define FADER_FILTER_H
#include <stdint.h>

typedef struct {
    int32_t filtered_q8;
    uint8_t value;
    uint8_t initialized;
} fader_filter_t;

// Input is the rounded, smoothed ADC value (0..1023).
static inline uint8_t fader_quantize(int32_t adc, uint8_t previous)
{
    // At the endpoints, the two adjacent thresholds have no hysteresis:
    // 0->1 at 2 and 1->0 at 1; 127->126 at 1021 and 126->127 at 1022.
    if (adc <= 1) return 0;
    if (adc >= 1022) return 127;
    if (adc < 8) return 1;
    if (adc >= 1016) return 126;
    // Retain the existing two-count hysteresis across the rest of the range.
    int32_t up_margin = previous == 0 ? 0 : 2;
    int32_t down_margin = previous == 127 ? 0 : 2;
    if (adc >= ((int32_t)previous + 1) * 8 + up_margin ||
        adc < (int32_t)previous * 8 - down_margin)
        return adc >> 3;
    return previous;
}

static inline uint8_t fader_update(fader_filter_t *f, uint16_t raw)
{
    if (raw > 1023) raw = 1023;
    if (!f->initialized) {
        f->filtered_q8 = (int32_t)raw * 256;
        f->value = raw >> 3;
        f->initialized = 1;
    } else {
        f->filtered_q8 += ((int32_t)raw * 256 - f->filtered_q8) / 4;
    }
    int32_t adc = (f->filtered_q8 + 128) / 256;
    f->value = fader_quantize(adc, f->value);
    return f->value;
}
#endif
