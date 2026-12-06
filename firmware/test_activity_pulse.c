#include <assert.h>
#include <stdio.h>
#include "activity_pulse.h"
#include "button_debounce.h"

int main(void)
{
    activity_pulse_t p = {0};
    assert(!activity_pulse_update(&p, 0, 0, 60));
    assert(!activity_pulse_update(&p, 0, 1000, 60));
    assert(activity_pulse_update(&p, 1, 1000, 60));
    assert(activity_pulse_update(&p, 1, 1059, 60));
    assert(!activity_pulse_update(&p, 1, 1060, 60));
    assert(activity_pulse_update(&p, 2, 1100, 60));
    // Continuous fader messages extend the pulse; coalesced events are OK.
    assert(activity_pulse_update(&p, 9, 1150, 60));
    assert(activity_pulse_update(&p, 9, 1209, 60));
    assert(!activity_pulse_update(&p, 9, 1210, 60));
    // New event on the expiration tick keeps the LED on.
    assert(activity_pulse_update(&p, 10, 1300, 60));
    assert(activity_pulse_update(&p, 11, 1360, 60));
    assert(!activity_pulse_update(&p, 11, 1420, 60));
    // Timer and event sequence wrap independently.
    p = (activity_pulse_t){0};
    assert(activity_pulse_update(&p, UINT32_MAX, UINT32_MAX - 29, 60));
    assert(activity_pulse_update(&p, UINT32_MAX, 29, 60));
    assert(!activity_pulse_update(&p, UINT32_MAX, 30, 60));
    assert(activity_pulse_update(&p, 0, 31, 60));
    assert(!activity_pulse_update(&p, 0, 91, 60));
    // No spontaneous flash after another timer wrap while idle.
    assert(!activity_pulse_update(&p, 0, 31, 60));
    // Button-only: debounced press stays lit, debounced release goes dark
    // without a 60ms tail. No MIDI event is required for the held state.
    p = (activity_pulse_t){0};
    button_debounce_t button = {0};
    button_update(&button, 1, 100, 15);
    assert(!activity_led_update(&p, 0, 100, 60, button.stable));
    button_update(&button, 1, 115, 15);
    assert(activity_led_update(&p, 0, 115, 60, button.stable));
    assert(activity_led_update(&p, 0, 5000, 60, button.stable));
    button_update(&button, 0, 5000, 15);
    assert(activity_led_update(&p, 0, 5000, 60, button.stable));
    button_update(&button, 0, 5015, 15);
    assert(!activity_led_update(&p, 0, 5015, 60, button.stable));
    // A fader pulse that expires during a hold must not survive release.
    assert(activity_led_update(&p, 1, 5100, 60, 1));
    assert(activity_led_update(&p, 1, 5160, 60, 1));
    assert(!activity_led_update(&p, 1, 5161, 60, 0));
    // Recent fader transmission still lights the LED after button release.
    assert(activity_led_update(&p, 2, 5200, 60, 1));
    assert(activity_led_update(&p, 2, 5201, 60, 0));
    assert(!activity_led_update(&p, 2, 5260, 60, 0));
    // Fader-only behavior is unchanged.
    assert(activity_led_update(&p, 3, 5300, 60, 0));
    assert(!activity_led_update(&p, 3, 5360, 60, 0));
    puts("PASS: idle, pulse duration, retrigger, coalescing, expiry event, timer/sequence wrap");
    puts("PASS: debounced button hold/release, independent fader timer, combined operation");
}
