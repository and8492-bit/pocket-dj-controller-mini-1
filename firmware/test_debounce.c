#include <assert.h>
#include <stdio.h>
#include "button_debounce.h"

static button_debounce_t button;
static unsigned presses, releases;
static uint8_t sent;

static void sample(uint8_t raw, uint32_t time, uint8_t ready)
{
    button_update(&button, raw, time, 15);
    if (ready && button.stable != sent) {
        sent = button.stable;
        if (sent) ++presses; else ++releases;
    }
}

int main(void)
{
    sample(0, 100, 1); assert(presses == 0 && releases == 0);
    sample(1, 101, 1); sample(0, 103, 1); sample(1, 105, 1);
    sample(1, 119, 1); assert(presses == 0);
    sample(1, 120, 1); assert(presses == 1);
    sample(1, 1000, 1); assert(presses == 1);
    sample(0, 1001, 1); sample(1, 1003, 1); sample(0, 1005, 1);
    sample(0, 1019, 1); assert(releases == 0);
    sample(0, 1020, 0); assert(releases == 0);
    sample(0, 1021, 1); assert(releases == 1);
    sample(1, 2000, 1); sample(0, 2010, 1); sample(0, 2025, 1);
    assert(presses == 1 && releases == 1); // Ignore a short glitch.
    sample(1, 0xfffffff8u, 1); sample(1, 6, 1); assert(presses == 1);
    sample(1, 7, 1); assert(presses == 2); // Counter wrap.
    sample(0, 20, 1); sample(0, 35, 1); assert(releases == 2);
    puts("PASS: bounce, hold, release, busy sender, glitch, timer wrap, repeat press");
}
