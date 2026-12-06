// PDC mini 1 PCB firmware. Historical standalone demo variants are not built.
#include "ch32fun.h"
#include "rv003usb.h"
#include "button_debounce.h"
#include "board_pins.h"
#include "midi_tx.h"
#include "midi_activity_led.h"
#include "uiap_boot.h"

static midi_tx_t midi_in;
static volatile uint8_t full_layout_touch_reset_requested;
enum {
    LEFT_PLAYING = 1u << 0,
    RIGHT_PLAYING = 1u << 1,
    LEFT_NEAR_END = 1u << 2,
    RIGHT_NEAR_END = 1u << 3,
    DECK_PLAYING_MASK = LEFT_PLAYING | RIGHT_PLAYING,
    NEAR_END_SHIFT = 2,
};
// USB callbacks publish both states together. Each scan reads one snapshot.
static volatile uint8_t deck_status;

static uint8_t midi_send_ready(void)
{
    _Static_assert(sizeof(rv003usb_internal_data.eps[1].count) == sizeof(uint32_t),
        "ACK transport requires pinned RV003USB_OPTIMIZE_FLASH=1 layout");
    (void)midi_tx_collect_ack(&midi_in,
        &((volatile struct usb_endpoint *)&rv003usb_internal_data.eps[1])->count);
    return midi_in.state == MIDI_TX_FREE;
}

static void midi_send(uint8_t *msg, uint8_t len)
{
    (void)midi_tx_publish(&midi_in, msg, len);
}
#include "crossfader.h"
#include "full_layout.h"

static void scan_end_warning_led(void)
{
    uint8_t status = deck_status;
    uint8_t playing_near_end = status & (status >> NEAR_END_SHIFT) & DECK_PLAYING_MASK;
    midi_activity_led_update(playing_near_end, (uint32_t)SysTick->CNT);
}

int main(void)
{
    SystemInit();
    uiap_prepare_reset_boot();
    full_layout_init();
    midi_activity_led_init();
    crossfader_init();
    usb_setup();
    while (1) {
        scan_full_layout();
        scan_crossfader();
        scan_end_warning_led();
    }
}

void usb_handle_user_in_request(struct usb_endpoint *e, uint8_t *scratchpad,
    int endp, uint32_t sendtok, struct rv003usb_internal *ist)
{
    (void)scratchpad; (void)ist;
    uint8_t action = endp == 1 ? midi_tx_on_in(&midi_in, e->count) : MIDI_TX_EMPTY;
    if (action != MIDI_TX_EMPTY) {
        usb_send_data((const void *)midi_in.buffer, midi_in.len, 0, sendtok);
    } else {
        usb_send_empty(sendtok);
    }
}

void usb_handle_other_control_message(struct usb_endpoint *e, struct usb_urb *s,
    struct rv003usb_internal *ist)
{
    (void)e;
    uint8_t new_configuration = s->wRequestTypeLSBRequestMSB == 0x0900;
    uint8_t clear_halt = s->wRequestTypeLSBRequestMSB == 0x0102;
    if (new_configuration) deck_status = 0;
    if (new_configuration || (clear_halt && s->lValueLSBIndexMSB == 0x00010000u))
        ist->eps[1].toggle_out = 0;
    if (new_configuration || (clear_halt && s->lValueLSBIndexMSB == 0x00810000u)) {
        midi_tx_reset(&midi_in);
        ist->eps[1].toggle_in = 0;
        ist->eps[1].count = 0;
        full_layout_touch_reset_requested = 1;
    }
    LogUEvent(SysTick->CNT, s->wRequestTypeLSBRequestMSB,
        s->lValueLSBIndexMSB, s->wLength);
}

void usb_handle_user_data(struct usb_endpoint *e, int current_endpoint,
    uint8_t *data, int len, struct rv003usb_internal *ist)
{
    (void)e; (void)ist;
    if (current_endpoint != 1 || (len != 4 && len != 8)) return;

    uint8_t status = deck_status;
    for (int offset = 0; offset < len; offset += 4) {
        const uint8_t *event = data + offset;
        // djay deck feedback, cable 0 and MIDI channel 1.
        if (event[3] > 127) continue;
        uint8_t flag;
        switch (event[2]) {
        case 66: flag = LEFT_PLAYING; break;
        case 69: flag = RIGHT_PLAYING; break;
        case 73: flag = LEFT_NEAR_END; break;
        case 74: flag = RIGHT_NEAR_END; break;
        default: continue;
        }
        if (event[0] == 0x09 && event[1] == 0x90 && event[3])
            status |= flag;
        else if ((event[0] == 0x08 && event[1] == 0x80) ||
                 (event[0] == 0x09 && event[1] == 0x90 && !event[3]))
            status &= (uint8_t)~flag;
    }
    deck_status = status;
}
