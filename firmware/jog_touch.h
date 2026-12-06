#ifndef JOG_TOUCH_H
#define JOG_TOUCH_H
#include <stdint.h>

// Synthetic touch preserves the evaluated ver1 400ms mapping.
// Rotation quantities/deadlines are unchanged. Only the first unit CC carries
// an additional Note On; idle releases must wait for every queued CC's ACK.
typedef struct {
    uint32_t last_activity;
    uint8_t held;
    uint8_t reset_release;
} jog_touch_t;

static inline void jog_touch_activity(jog_touch_t *touch, uint32_t now)
{
    touch->last_activity = now;
}

static inline uint8_t jog_touch_release_due(const jog_touch_t *touch,
    uint32_t now, uint32_t idle_ticks, int16_t pending)
{
    return touch->reset_release || (touch->held && !pending &&
        (uint32_t)(now - touch->last_activity) >= idle_ticks);
}

static inline void jog_touch_reset(jog_touch_t *touch)
{
    // The host may have received On before a USB reset. Release it explicitly
    // before any new On/CC, rather than pretending the host reset its mapping.
    touch->reset_release |= touch->held;
    touch->held = 0;
}

static inline uint8_t jog_touch_packet(const jog_touch_t *touch, uint8_t note,
    uint8_t cc, uint8_t value, uint8_t msg[8])
{
    uint8_t offset = touch->held ? 0 : 4;
    if (offset) {
        msg[0] = 0x09; msg[1] = 0x90; msg[2] = note; msg[3] = 127;
    }
    msg[offset] = 0x0b; msg[offset + 1] = 0xb0;
    msg[offset + 2] = cc; msg[offset + 3] = value;
    return (uint8_t)(offset + 4);
}
#endif
