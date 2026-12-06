#ifndef MIDI_TX_H
#define MIDI_TX_H
#include <stdint.h>

enum { MIDI_TX_FREE, MIDI_TX_QUEUED, MIDI_TX_ACTIVE, MIDI_TX_ACKED };
enum { MIDI_TX_EMPTY, MIDI_TX_FIRST, MIDI_TX_RETRY };

typedef struct {
    volatile uint32_t sent_ack_count;
    volatile uint8_t state;
    volatile uint8_t len;
    volatile uint8_t buffer[8];
} midi_tx_t;

// Main loop is the only producer/retirer. USB ISR may move ACTIVE -> ACKED,
// but must never send the old payload with a new DATA toggle after its ACK.
// Every field shared with the assembly-entered ISR is volatile (including
// payload), and QUEUED is published last. No interrupt masking or waiting.
static inline uint8_t midi_tx_collect_ack(midi_tx_t *tx,
    volatile uint32_t *ack_counter)
{
    uint8_t state = tx->state;
    // Read state BEFORE the hardware counter. If FIRST interrupts between a
    // stale counter read and the state read, an earlier empty ACK could otherwise
    // be mistaken for acknowledgment of a payload that has only just been sent.
    if (state == MIDI_TX_ACKED ||
        (state == MIDI_TX_ACTIVE && *ack_counter != tx->sent_ack_count)) {
        tx->state = MIDI_TX_FREE;
        return 1;
    }
    return 0;
}

// Call collect_ack before publish. A buffer being copied is still FREE and
// invisible to USB; the ISR sends an empty packet until publication finishes.
static inline uint8_t midi_tx_publish(midi_tx_t *tx, const uint8_t *msg,
    uint8_t len)
{
    if (tx->state != MIDI_TX_FREE || !len || len > 8 || (len & 3u)) return 0;
    for (uint8_t i = 0; i < len; ++i) tx->buffer[i] = msg[i];
    tx->len = len;
    tx->state = MIDI_TX_QUEUED;
    return 1;
}

// USB ISR only. rv003usb increments the endpoint count on received ACKs,
// including ACKs of empty packets. Snapshot it on FIRST, not at enqueue time.
static inline uint8_t midi_tx_on_in(midi_tx_t *tx, uint32_t ack_count)
{
    uint8_t state = tx->state;
    if (state == MIDI_TX_QUEUED) {
        tx->sent_ack_count = ack_count;
        tx->state = MIDI_TX_ACTIVE;
        return MIDI_TX_FIRST;
    }
    if (state == MIDI_TX_ACTIVE) {
        if (ack_count == tx->sent_ack_count) return MIDI_TX_RETRY;
        tx->state = MIDI_TX_ACKED;
    }
    return MIDI_TX_EMPTY;
}

// Invoke on USB reconfiguration, not after an arbitrary timeout: guessing an
// ACK by elapsed time would allow silent loss and DATA-toggle desynchronization.
static inline void midi_tx_reset(midi_tx_t *tx)
{
    tx->state = MIDI_TX_FREE;
}
#endif
