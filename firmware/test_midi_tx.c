#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "midi_tx.h"

static const uint8_t forward[4] = {0x0b, 0xb0, 17, 1};
static const uint8_t reverse[4] = {0x0b, 0xb0, 17, 127};

static void check_pre_first_counter_guard(void)
{
    midi_tx_t tx = {0};
    assert(!midi_tx_collect_ack(&tx, NULL));
    assert(midi_tx_publish(&tx, forward, 4));
    assert(!midi_tx_collect_ack(&tx, NULL)); // QUEUED must not sample an old ACK.
    assert(tx.state == MIDI_TX_QUEUED);
}

static uint8_t collect_ack_value(midi_tx_t *tx, uint32_t count)
{
    volatile uint32_t counter = count;
    return midi_tx_collect_ack(tx, &counter);
}
#define midi_tx_collect_ack(tx, count) collect_ack_value(tx, count)

static void check_data(const midi_tx_t *tx, const uint8_t *data, uint8_t len)
{
    assert(tx->len == len);
    for (uint8_t i = 0; i < len; ++i) assert(tx->buffer[i] == data[i]);
}

int main(void)
{
    check_pre_first_counter_guard();
    midi_tx_t tx = {0};
    assert(midi_tx_on_in(&tx, 4) == MIDI_TX_EMPTY);
    assert(!midi_tx_publish(&tx, forward, 0));
    assert(!midi_tx_publish(&tx, forward, 3));
    assert(!midi_tx_publish(&tx, forward, 9));
    assert(midi_tx_publish(&tx, forward, 4));
    assert(!midi_tx_collect_ack(&tx, 5)); // Empty ACK before FIRST is not ours.
    assert(midi_tx_on_in(&tx, 5) == MIDI_TX_FIRST);
    for (int i = 0; i < 1000; ++i) {
        assert(midi_tx_on_in(&tx, 5) == MIDI_TX_RETRY);
        assert(!midi_tx_collect_ack(&tx, 5));
        assert(!midi_tx_publish(&tx, reverse, 4));
        check_data(&tx, forward, 4);
    }
    // ACK then another IN before main has retired: never duplicate old MIDI
    // with a new DATA toggle. The ISR parks it in ACKED and sends empty.
    assert(midi_tx_on_in(&tx, 6) == MIDI_TX_EMPTY);
    assert(tx.state == MIDI_TX_ACKED);
    assert(midi_tx_on_in(&tx, 7) == MIDI_TX_EMPTY);
    assert(midi_tx_collect_ack(&tx, 7));
    assert(!midi_tx_collect_ack(&tx, 7)); // Exactly one retirement.
    assert(midi_tx_publish(&tx, reverse, 4));
    assert(midi_tx_on_in(&tx, 8) == MIDI_TX_FIRST);
    check_data(&tx, reverse, 4);
    assert(midi_tx_collect_ack(&tx, 9)); // Main retires before another IN.
    assert(midi_tx_publish(&tx, forward, 4));
    assert(midi_tx_on_in(&tx, 9) == MIDI_TX_FIRST);
    assert(midi_tx_collect_ack(&tx, 10));

    uint8_t pair[8] = {0x0b, 0xb0, 17, 1, 0x0b, 0xb0, 19, 127};
    assert(midi_tx_publish(&tx, pair, 8));
    assert(midi_tx_on_in(&tx, UINT32_MAX) == MIDI_TX_FIRST);
    assert(midi_tx_on_in(&tx, UINT32_MAX) == MIDI_TX_RETRY);
    check_data(&tx, pair, 8);
    assert(midi_tx_collect_ack(&tx, 0)); // ACK counter wrap.
    for (uint32_t count = 0; count < 10000; ++count) {
        const uint8_t *data = count & 1 ? reverse : forward;
        assert(midi_tx_publish(&tx, data, 4));
        assert(midi_tx_on_in(&tx, count) == MIDI_TX_FIRST);
        check_data(&tx, data, 4);
        assert(midi_tx_collect_ack(&tx, count + 1));
    }
    assert(midi_tx_publish(&tx, forward, 4));
    assert(midi_tx_on_in(&tx, 100) == MIDI_TX_FIRST);
    midi_tx_reset(&tx);
    assert(midi_tx_on_in(&tx, 0) == MIDI_TX_EMPTY);
    assert(midi_tx_publish(&tx, reverse, 4));
    assert(midi_tx_on_in(&tx, 0) == MIDI_TX_FIRST);
    assert(midi_tx_collect_ack(&tx, 1));
    // Publication barrier model: USB may interrupt at every byte copied.
    for (int byte = 0; byte < 8; ++byte) {
        tx.buffer[byte] = pair[byte];
        assert(midi_tx_on_in(&tx, 2) == MIDI_TX_EMPTY);
    }
    tx.len = 8;
    assert(midi_tx_on_in(&tx, 2) == MIDI_TX_EMPTY);
    tx.state = MIDI_TX_QUEUED;
    assert(midi_tx_on_in(&tx, 2) == MIDI_TX_FIRST);
    check_data(&tx, pair, 8);
    puts("PASS: ACK loss/retry, immutable payload, late retirement, empty ACK, reversal, 8-byte transfer, wrap, reset, publication, 10000 transfers");
}
