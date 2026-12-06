#include <assert.h>
#include <stdio.h>
#include "jog_decoder.h"

static void run_cycle(jog_decoder_t *j, const uint8_t states[4], int8_t direction)
{
    for (int i = 0; i < 3; ++i)
        assert(jog_decoder_update(j, states[i]) == 0);
    assert(jog_decoder_update(j, states[3]) == direction);
}

int main(void)
{
    const uint8_t forward[4] = {1, 3, 2, 0};
    const uint8_t reverse[4] = {2, 3, 1, 0};
    jog_decoder_t j = {0};
    assert(jog_decoder_update(&j, 3) == 0);
    assert(jog_decoder_update(&j, 3) == 0);
    assert(jog_decoder_update(&j, 3) == 0);
    const uint8_t from_three[4] = {2, 0, 1, 3};
    run_cycle(&j, from_three, 1);
    run_cycle(&j, from_three, 1);
    j = (jog_decoder_t){0};
    assert(jog_decoder_update(&j, 0) == 0);
    run_cycle(&j, forward, 1);
    run_cycle(&j, reverse, -1);
    // Contact bounce alternates adjacent phases but never counts a cycle.
    for (int i = 0; i < 100; ++i) {
        assert(jog_decoder_update(&j, 1) == 0);
        assert(jog_decoder_update(&j, 0) == 0);
    }
    run_cycle(&j, forward, 1);
    // Simultaneous A/B change is invalid and discards partial progress.
    assert(jog_decoder_update(&j, 1) == 0);
    assert(j.quarter_steps == 1);
    assert(jog_decoder_update(&j, 2) == 0);
    assert(j.quarter_steps == 0);
    j = (jog_decoder_t){0};
    assert(jog_decoder_update(&j, 0) == 0);
    run_cycle(&j, forward, 1);
    // A partial reversal should not turn into a spurious step.
    assert(jog_decoder_update(&j, 1) == 0);
    assert(jog_decoder_update(&j, 3) == 0);
    assert(jog_decoder_update(&j, 1) == 0);
    assert(jog_decoder_update(&j, 0) == 0);
    run_cycle(&j, reverse, -1);
    puts("PASS: startup phase, 24-cycle quadrature steps, both directions, bounce, invalid transitions, reversal");

    jog_decoder_t library = {0};
    assert(jog_decoder_update_half(&library, 0) == 0);
    // Generic half-cycle helper (the PCB library itself now uses four edges).
    assert(jog_decoder_update_half(&library, 1) == 0);
    assert(jog_decoder_update_half(&library, 3) == 1);
    assert(jog_decoder_update_half(&library, 2) == 0);
    assert(jog_decoder_update_half(&library, 0) == 1);
    assert(jog_decoder_update_half(&library, 2) == 0);
    assert(jog_decoder_update_half(&library, 3) == -1);
    assert(jog_decoder_update_half(&library, 1) == 0);
    assert(jog_decoder_update_half(&library, 0) == -1);
    // Adjacent phase chatter and a single forward/back movement do not count.
    for (int i = 0; i < 100; ++i) {
        assert(jog_decoder_update_half(&library, 1) == 0);
        assert(jog_decoder_update_half(&library, 0) == 0);
    }
    // Invalid double transition clears a partial click.
    assert(jog_decoder_update_half(&library, 1) == 0);
    assert(library.quarter_steps == 1);
    assert(jog_decoder_update_half(&library, 2) == 0);
    assert(library.quarter_steps == 0);
    puts("PASS: generic half-cycle decoder emits once per two valid transitions");

    jog_decoder_t boosted = {0};
    assert(jog_decoder_update_half(&boosted, 0) == 0);
    assert(jog_decoder_update_half(&boosted, 1) == 0);
    assert(jog_decoder_update_half(&boosted, 3) == 1);
    assert(jog_decoder_update_half(&boosted, 2) == 0);
    assert(jog_decoder_update_half(&boosted, 0) == 1);
    assert(jog_decoder_update_half(&boosted, 2) == 0);
    assert(jog_decoder_update_half(&boosted, 3) == -1);
    assert(jog_decoder_update_half(&boosted, 1) == 0);
    assert(jog_decoder_update_half(&boosted, 0) == -1);
    puts("PASS: boosted jog emits two MIDI steps per electrical cycle in both directions");
}
