#include <assert.h>
#include <stdio.h>
#include "fader_filter.h"

int main(void)
{
    // Adjacent endpoints: transition earlier, with no hysteresis gap.
    assert(fader_quantize(1, 0) == 0);
    assert(fader_quantize(2, 0) == 1);
    assert(fader_quantize(1, 1) == 0);
    assert(fader_quantize(2, 1) == 1);
    assert(fader_quantize(1022, 127) == 127);
    assert(fader_quantize(1021, 127) == 126);
    assert(fader_quantize(1022, 126) == 127);
    assert(fader_quantize(1021, 126) == 126);
    // A stable ADC reading stays stable; a noisy boundary can toggle.
    uint8_t left = 0, right = 127;
    for (unsigned i = 0; i < 1000; ++i) {
        left = fader_quantize(i % 2 ? 1 : 2, left);
        right = fader_quantize(i % 2 ? 1022 : 1021, right);
        assert(left == (i % 2 ? 0 : 1));
        assert(right == (i % 2 ? 127 : 126));
    }
    assert(fader_quantize(513, 63) == 63);
    assert(fader_quantize(514, 63) == 64);
    assert(fader_quantize(510, 64) == 64);
    assert(fader_quantize(509, 64) == 63);
    // Check every ADC reading and previous MIDI value. Compare the interior
    // against the prior quantizer so its behavior remains unchanged.
    for (unsigned previous = 0; previous < 128; ++previous) {
        for (int32_t adc = 0; adc <= 1023; ++adc) {
            unsigned expected = previous;
            if (adc <= 1) expected = 0;
            else if (adc >= 1022) expected = 127;
            else if (adc < 8) expected = 1;
            else if (adc >= 1016) expected = 126;
            else if (adc >= ((int32_t)previous + 1) * 8 + (previous == 0 ? 0 : 2) ||
                     adc < (int32_t)previous * 8 - (previous == 127 ? 0 : 2)) expected = adc >> 3;
            assert(fader_quantize(adc, previous) == expected);
        }
    }
    fader_filter_t initial = {0};
    assert(fader_update(&initial, 1) == 0);
    initial = (fader_filter_t){0}; assert(fader_update(&initial, 2) == 1);
    initial = (fader_filter_t){0}; assert(fader_update(&initial, 1021) == 126);
    initial = (fader_filter_t){0}; assert(fader_update(&initial, 1022) == 127);
    fader_filter_t f = {0};
    assert(fader_update(&f, 0) == 0);
    unsigned last = 0;
    unsigned seen[128] = {1};
    for (unsigned raw = 0; raw <= 1023; ++raw) {
        unsigned v = fader_update(&f, raw);
        assert(v >= last && v <= 127);
        seen[v] = 1; last = v;
    }
    for (unsigned i = 0; i < 40; ++i) fader_update(&f, 1023);
    assert(f.value == 127); seen[127] = 1;
    for (unsigned i = 0; i < 128; ++i) assert(seen[i]);
    last = 127;
    for (int raw = 1023; raw >= 0; --raw) {
        unsigned v = fader_update(&f, raw);
        assert(v <= last); last = v;
    }
    for (unsigned i = 0; i < 40; ++i) fader_update(&f, 0);
    assert(f.value == 0);
    for (unsigned i = 0; i < 40; ++i) fader_update(&f, 511);
    unsigned center = f.value;
    for (unsigned i = 0; i < 1000; ++i)
        assert(fader_update(&f, i % 2 ? 511 : 512) == center);
    for (unsigned i = 0; i < 40; ++i) fader_update(&f, 1023);
    assert(f.value == 127);
    for (unsigned i = 0; i < 40; ++i) fader_update(&f, 0);
    assert(f.value == 0);
    puts("PASS: endpoint thresholds, exhaustive quantization, full range, monotonic sweeps, stationary jitter, endpoint settling");
}
