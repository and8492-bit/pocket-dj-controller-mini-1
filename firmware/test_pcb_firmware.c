#include <assert.h>
#include <stdio.h>
#include <string.h>
#define main firmware_entry
#include "pdc_mini_1_midi.c"
#undef main

static unsigned rotations, ons, offs;
static void assert_led_on(void)
{
    assert((fake_c.CFGLR & 15u) == GPIO_Speed_10MHz);
    assert(!(fake_c.BSHR & (1u << 16))); // No D2 reset write.
}
static void init(void)
{
    memset(&fake_a, 0, sizeof(fake_a)); memset(&fake_c, 0, sizeof(fake_c));
    memset(&fake_d, 0, sizeof(fake_d)); memset(&fake_adc, 0, sizeof(fake_adc));
    memset(&rv003usb_internal_data, 0, sizeof(rv003usb_internal_data));
    fake_a.INDR = fake_c.INDR = fake_d.INDR = 255;
    fake_a.CFGLR = fake_c.CFGLR = fake_d.CFGLR = 0x44444444;
    fake_tick.CNT = 0; auto_tick = auto_calibrate = 0;
    midi_in = (midi_tx_t){0}; full_layout_touch_reset_requested = 0;
    deck_status = 0;
    fader_enabled = 0;
    rotations = ons = offs = 0;
    full_layout_init(); midi_activity_led_init();
    assert(fake_c.BSHR == 1u); // D2 is HIGH immediately, without a MIDI event.
    assert_led_on();
}
static void poll_in(void)
{
    usb_handle_user_in_request(&rv003usb_internal_data.eps[1], NULL, 1, 0,
        &rv003usb_internal_data);
}
static void receive(const uint8_t *expected, uint8_t len)
{
    assert(midi_in.state == MIDI_TX_QUEUED && midi_in.len == len);
    poll_in(); assert(sent_len == len && !memcmp(sent_bytes, expected, len));
    for (unsigned i = 0; i < len; i += 4) {
        if (sent_bytes[i] == 11 && (sent_bytes[i+2] == 17 || sent_bytes[i+2] == 19)) ++rotations;
        if (sent_bytes[i] == 9 && sent_bytes[i+2] < 66) ++ons;
        if (sent_bytes[i] == 8 && sent_bytes[i+2] < 66) ++offs;
    }
    ++rv003usb_internal_data.eps[1].count;
    assert(midi_send_ready());
}
static void set_bit(GPIO_TypeDef *port, unsigned bit, unsigned high)
{
    port->INDR = (port->INDR & ~(1u << bit)) | (high << bit);
}
// Independent expected PCB wiring, not derived from the production pin table.
static void phase(unsigned encoder, uint8_t state)
{
    if (encoder == 0) { set_bit(GPIOD,5,state>>1); set_bit(GPIOD,6,state&1); }
    else if (encoder == 1) { set_bit(GPIOD,1,state>>1); set_bit(GPIOC,3,state&1); }
    else { set_bit(GPIOC,6,state>>1); set_bit(GPIOC,7,state&1); }
    scan_full_layout();
}
static void jog_unit(unsigned deck, unsigned reverse, unsigned first)
{
    uint8_t cc = deck ? 19 : 17, val = reverse ? 127 : 1;
    const uint8_t pair[8] = {9,144,(uint8_t)(60+deck),127,11,176,cc,val};
    receive(first ? pair : pair+4, first ? 8 : 4);
}
static void pitch_bend_unit(unsigned deck, unsigned reverse)
{
    const uint8_t bytes[4] = {11, 176, (uint8_t)(20 + deck), reverse ? 127 : 1};
    receive(bytes, 4);
}
static void feedback(uint8_t *events, int len)
{
    usb_handle_user_data(&rv003usb_internal_data.eps[1], 1, events, len,
        &rv003usb_internal_data);
}
static void off(unsigned deck)
{
    const uint8_t bytes[4] = {8,128,(uint8_t)(60+deck),0}; receive(bytes,4);
}
static void cycle(unsigned encoder, unsigned reverse, unsigned first)
{
    const uint8_t positive[4]={2,0,1,3}, negative[4]={1,0,2,3};
    for (unsigned i=0;i<4;++i) {
        phase(encoder,(reverse ? negative : positive)[i]);
        if (encoder==1 && i==3) {
            const uint8_t bytes[4]={11,176,18,reverse ? 127 : 1};receive(bytes,4);
        } else if (encoder!=1 && (i==1 || i==3)) {
            jog_unit(encoder==2,reverse,first && i==1);
        } else assert(midi_in.state==MIDI_TX_FREE);
    }
}
static void check_gpio_and_buttons(void)
{
    init(); scan_full_layout(); assert(midi_in.state==MIDI_TX_FREE);
    assert(fake_afio.PCFR1 & 0x04000000u);
    for (unsigned pin=3;pin<=4;++pin) assert(((fake_d.CFGLR>>(4*pin))&15)==4);
    assert(((fake_d.CFGLR>>28)&15)==4); // RESET untouched.
    assert(((fake_a.CFGLR>>4)&15)==4); // ADC not made digital.
    assert((fake_c.CFGLR&15)==1); // D2 output, not input.
    const struct {GPIO_TypeDef *port;unsigned bit,note;} cases[]={
        {GPIOC,4,66},{GPIOC,2,67},{GPIOD,2,68},{GPIOA,2,69},
        {GPIOD,0,70},{GPIOC,1,71},{GPIOC,5,72}};
    for (unsigned i=0;i<7;++i) {
        GPIO_TypeDef *port=cases[i].port;unsigned bit=cases[i].bit;
        assert(((port->CFGLR>>(4*bit))&15)==8);
        set_bit(port,bit,0);++fake_tick.CNT;scan_full_layout();
        fake_tick.CNT+=14;scan_full_layout();assert(midi_in.state==MIDI_TX_FREE);
        ++fake_tick.CNT;scan_full_layout();assert_led_on();
        uint8_t bytes[4]={9,144,(uint8_t)cases[i].note,127};receive(bytes,4);
        assert_led_on();
        fake_tick.CNT+=1000;scan_full_layout();assert(midi_in.state==MIDI_TX_FREE);
        set_bit(port,bit,1);++fake_tick.CNT;scan_full_layout();fake_tick.CNT+=15;scan_full_layout();
        bytes[3]=0;receive(bytes,4);assert_led_on();
    }
    init(); set_bit(GPIOC,4,0);full_layout_init();scan_full_layout();
    assert(midi_in.state==MIDI_TX_FREE);assert_led_on();
    puts("PASS: PCB GPIO, seven independent notes, 15ms debounce, boot hold, shared D2 high without warnings");
}
static void check_jogs_and_retry(void)
{
    init();
    for (unsigned deck=0;deck<2;++deck)
        for (unsigned reverse=0;reverse<2;++reverse)
            for(unsigned n=0;n<24;++n)cycle(deck ? 2 : 0,reverse,!reverse && !n);
    assert(rotations==192 && ons==2 && !offs);
    fake_tick.CNT=399;scan_full_layout();assert(midi_in.state==MIDI_TX_FREE);
    fake_tick.CNT=400;scan_full_layout();off(0);scan_full_layout();off(1);
    init();phase(0,2);phase(0,0);poll_in();
    const uint8_t bytes[8]={9,144,60,127,11,176,17,1};
    assert(sent_len==8 && !memcmp(sent_bytes,bytes,8));
    assert_led_on();
    fake_tick.CNT=1;phase(0,2);phase(0,3);assert(layout_encoders[0].pending==-1);
    fake_tick.CNT=500;scan_full_layout();
    for(unsigned n=0;n<20;++n){poll_in();assert(sent_len==8 && !memcmp(sent_bytes,bytes,8));}
    assert(midi_in.state==MIDI_TX_ACTIVE);
    assert_led_on(); // ACK retries cannot change D2.
    ++rv003usb_internal_data.eps[1].count;scan_full_layout();jog_unit(0,1,0);
    scan_full_layout();off(0);assert_led_on();
    init();
    for(unsigned i=0;i<100;++i){phase(0,2);phase(0,3);assert(midi_in.state==MIDI_TX_FREE);}
    phase(0,0);phase(0,3);assert(midi_in.state==MIDI_TX_FREE);
    cycle(0,0,1);fake_tick.CNT=399;phase(0,2);
    fake_tick.CNT=798;scan_full_layout();assert(midi_in.state==MIDI_TX_FREE);
    fake_tick.CNT=799;scan_full_layout();off(0);
    init();const uint8_t slow[4]={2,0,1,3};
    for(unsigned i=0;i<4;++i){fake_tick.CNT+=100;phase(0,slow[i]);if(i==1 || i==3)jog_unit(0,0,i==1);}
    fake_tick.CNT+=399;scan_full_layout();assert(midi_in.state==MIDI_TX_FREE);
    ++fake_tick.CNT;scan_full_layout();off(0);
    init();fake_tick.CNT=UINT32_MAX-20;cycle(2,0,1);
    fake_tick.CNT=378;scan_full_layout();assert(midi_in.state==MIDI_TX_FREE);
    fake_tick.CNT=379;scan_full_layout();off(1);
    // D2 stays on across idle, the former pulse expiry, and timer wrap.
    init();cycle(0,0,1);assert_led_on();
    fake_tick.CNT=59;assert_led_on();
    fake_tick.CNT=60;scan_full_layout();assert_led_on();
    fake_tick.CNT=UINT32_MAX;scan_full_layout();assert_led_on();
    fake_tick.CNT=0;scan_full_layout();assert_led_on();
    // Drained simultaneous jog inputs keep deck/note/channel independent.
    init();phase(0,2);phase(2,2);phase(0,0);phase(2,0);
    jog_unit(0,0,1);scan_full_layout();jog_unit(1,0,1);
    init();fake_tick.CNT=105;full_layout_scan_encoder(&layout_encoders[0],2,100);
    assert(layout_jog_touch[0].last_activity==100);
    puts("PASS: jog 48 events/turn/deck/direction, On-before-CC, immutable ACK retry, reversal, 400ms, slow/partial/invalid/bounce, wrap, constant D2 during 8-byte sends/retries");
}
static void check_playback_routing(void)
{
    uint8_t left_play[4] = {9, 144, 66, 127};
    uint8_t left_pause[4] = {8, 128, 66, 64};
    uint8_t swap_decks[8] = {9, 144, 66, 0, 9, 144, 69, 127};

    init();
    uint8_t unrelated[][4] = {
        {0x19, 0x90, 66, 127}, {0x09, 0x91, 66, 127},
        {0x08, 0x90, 66, 127}, {0x09, 0x90, 60, 127},
        {0x09, 0x90, 66, 128}, {0x0b, 0xb0, 66, 127},
    };
    for (unsigned i = 0; i < sizeof(unrelated) / sizeof(unrelated[0]); ++i)
        feedback(unrelated[i], 4);
    feedback(left_play, 3);
    usb_handle_user_data(NULL, 0, left_play, 4, &rv003usb_internal_data);
    assert(!deck_status);

    phase(0, 2); phase(0, 0); poll_in(); // Scratch packet still awaiting its ACK.
    const uint8_t scratch[8] = {9, 144, 60, 127, 11, 176, 17, 1};
    assert(sent_len == 8 && !memcmp(sent_bytes, scratch, 8));
    feedback(left_play, 4);
    feedback(left_play, 4); // Repeated state reports are idempotent.
    phase(0, 1); phase(0, 3);
    poll_in(); assert(sent_len == 8 && !memcmp(sent_bytes, scratch, 8));
    ++rv003usb_internal_data.eps[1].count;
    scan_full_layout(); off(0);
    scan_full_layout(); pitch_bend_unit(0, 0); // The second step was kept.

    cycle(2, 1, 1); // The right deck is still paused and uses touch + scratch.
    feedback(swap_decks, 8);
    scan_full_layout(); off(1);
    cycle(0, 1, 1);
    assert(deck_status == RIGHT_PLAYING);
    fake_tick.CNT += 400; scan_full_layout(); off(0);

    struct usb_urb clear_in = {0x0102, 0x00810000, 0};
    rv003usb_internal_data.eps[1].toggle_out = 1;
    usb_handle_other_control_message(NULL, &clear_in, &rv003usb_internal_data);
    scan_full_layout(); assert(deck_status == RIGHT_PLAYING && midi_in.state == MIDI_TX_FREE);
    assert(rv003usb_internal_data.eps[1].toggle_out == 1);
    struct usb_urb clear_out = {0x0102, 0x00010000, 0};
    usb_handle_other_control_message(NULL, &clear_out, &rv003usb_internal_data);
    assert(!rv003usb_internal_data.eps[1].toggle_out && deck_status == RIGHT_PLAYING);
    feedback(left_play, 4);
    for (unsigned i = 0; i < 512; ++i) {
        phase(0, 2); phase(2, 1);
        phase(0, 0); phase(2, 0);
        pitch_bend_unit(0, 0); scan_full_layout(); pitch_bend_unit(1, 1);
        phase(0, 1); phase(2, 2);
        phase(0, 3); phase(2, 3);
        pitch_bend_unit(0, 0); scan_full_layout(); pitch_bend_unit(1, 1);
    }
    assert(!layout_jog_touch[0].held && !layout_jog_touch[1].held);
    feedback(left_pause, 4); // Note Off is valid even with nonzero release velocity.
    cycle(0, 0, 1);
    struct usb_urb reconnect = {0x0900, 0, 0};
    rv003usb_internal_data.eps[1].toggle_out = 1;
    usb_handle_other_control_message(NULL, &reconnect, &rv003usb_internal_data);
    assert(!rv003usb_internal_data.eps[1].toggle_out);
    scan_full_layout(); off(0);
    cycle(2, 0, 1); // New configuration uses the legacy behavior until feedback.
    puts("PASS: djay playback feedback, per-deck routing, touch release after ACK, 2,048 burst steps, and USB reconnection");
}
static void check_warning_scan(uint32_t now, uint32_t expected_write)
{
    fake_tick.CNT = now;
    fake_c.BSHR = 0;
    scan_end_warning_led();
    assert(fake_c.BSHR == expected_write);
}
static void check_end_warning_led(void)
{
    uint8_t left_end[4] = {9, 144, 73, 127};
    uint8_t right_play[4] = {9, 144, 69, 127};
    uint8_t left_play_and_end[8] = {9, 144, 66, 127, 9, 144, 73, 127};
    uint8_t right_end[4] = {9, 144, 74, 127};
    uint8_t left_seek_back[4] = {9, 144, 73, 0};
    uint8_t right_pause[4] = {8, 128, 69, 64};
    const uint32_t led_high = 1u, led_low = 1u << 16;

    init();
    feedback(left_end, 4);
    feedback(right_play, 4);
    check_warning_scan(50, 0); // The left deck is stopped and the right is far from the end.
    feedback(left_play_and_end, 8);
    check_warning_scan(100, led_low);
    check_warning_scan(349, 0);
    feedback(left_end, 4); // Repeated notification does not restart the blink.
    check_warning_scan(350, led_high);
    check_warning_scan(599, 0);
    check_warning_scan(600, led_low);

    feedback(right_end, 4);
    feedback(left_seek_back, 4);
    check_warning_scan(601, 0); // The right deck keeps the warning active.
    feedback(right_pause, 4);
    check_warning_scan(602, led_high);
    check_warning_scan(603, 0);

    right_end[1] = 0x91;
    right_end[3] = 0;
    feedback(right_end, 4); // The wrong channel cannot clear the warning.
    assert(deck_status == (LEFT_PLAYING | RIGHT_NEAR_END));
    feedback(right_play, 4);
    check_warning_scan(UINT32_MAX - 100u, led_low);
    check_warning_scan(148, 0);
    check_warning_scan(149, led_high);
    check_warning_scan(399, led_low);

    struct usb_urb reconnect = {0x0900, 0, 0};
    usb_handle_other_control_message(NULL, &reconnect, &rv003usb_internal_data);
    assert(!deck_status);
    check_warning_scan(400, led_high);
    check_warning_scan(1000, 0);
    puts("PASS: end warning per playing deck, 250ms half-period, pause/seek/reconnect, and tick wrap");
}
static void check_library_and_reset(void)
{
    init();for(unsigned reverse=0;reverse<2;++reverse)for(unsigned n=0;n<24;++n)cycle(1,reverse,0);
    assert(!rotations && !ons && !offs);
    for(unsigned n=0;n<100;++n){phase(1,2);phase(1,3);assert(midi_in.state==MIDI_TX_FREE);}
    phase(1,0);phase(1,3);cycle(1,0,0);
    set_bit(GPIOC,2,0);fake_tick.CNT=1;scan_full_layout();
    fake_tick.CNT=16;phase(1,2);
    const uint8_t push[4]={9,144,67,127};receive(push,4);
    phase(1,0);phase(1,1);phase(1,3);const uint8_t lib[4]={11,176,18,1};receive(lib,4);
    assert_led_on();
    init();cycle(0,0,1);cycle(2,0,1);
    struct usb_urb request={0x0900,0,0};
    usb_handle_other_control_message(NULL,&request,&rv003usb_internal_data);
    layout_encoders[2].pending=1;scan_full_layout();off(0);scan_full_layout();off(1);
    scan_full_layout();jog_unit(1,0,1);
    request=(struct usb_urb){0x0102,0x00820000,0};
    usb_handle_other_control_message(NULL,&request,&rv003usb_internal_data);
    assert(!full_layout_touch_reset_requested);
    request.lValueLSBIndexMSB=0x00810000;
    usb_handle_other_control_message(NULL,&request,&rv003usb_internal_data);
    assert(full_layout_touch_reset_requested && midi_in.state==MIDI_TX_FREE);
    scan_full_layout();off(1);assert_led_on();
    puts("PASS: library 24 clicks/events per direction, reversal/bounce, concurrent push, USB reconfigure/endpoint reset with held touch");
}
static void feed_adc(uint16_t raw)
{
    fake_tick.CNT+=4;fake_adc.STATR=0;scan_crossfader();
    ++fake_tick.CNT;fake_adc.RDATAR=raw;fake_adc.STATR=ADC_EOC;scan_crossfader();
}
static void drain_fader(void)
{
    if(midi_in.state==MIDI_TX_QUEUED){uint8_t bytes[4]={11,176,16,midi_in.buffer[3]};receive(bytes,4);}
}
static void check_adc_transport(void)
{
    init();auto_calibrate=1;crossfader_init();auto_calibrate=0;
    assert(fader_enabled && fake_adc.RSQR3==1 && fake_adc.SAMPTR2==(7u<<3));
    assert(((fake_a.CFGLR>>4)&15)==0);
    fader=(fader_filter_t){0};feed_adc(0);assert(midi_in.state==MIDI_TX_QUEUED && midi_in.buffer[3]==0);drain_fader();
    unsigned last=0;
    for(unsigned raw=0;raw<=1023;++raw){feed_adc((uint16_t)raw);if(midi_in.state==MIDI_TX_QUEUED){assert(midi_in.buffer[3]>=last);last=midi_in.buffer[3];drain_fader();}}
    for(unsigned i=0;i<40;++i){feed_adc(1023);drain_fader();}assert(fader.value==127);
    for(int raw=1023;raw>=0;--raw){feed_adc((uint16_t)raw);if(midi_in.state==MIDI_TX_QUEUED){assert(midi_in.buffer[3]<=last);last=midi_in.buffer[3];drain_fader();}}
    for(unsigned i=0;i<40;++i){feed_adc(0);drain_fader();}assert(fader.value==0);
    phase(0,2);phase(0,0);poll_in();assert(sent_len==8);
    uint8_t saved[8];memcpy(saved,sent_bytes,8);
    for(unsigned i=0;i<40;++i)feed_adc(1023);
    poll_in();assert(sent_len==8 && !memcmp(saved,sent_bytes,8));
    ++rv003usb_internal_data.eps[1].count;assert(midi_send_ready());
    fake_tick.CNT+=4;scan_crossfader();assert(midi_in.state==MIDI_TX_QUEUED && midi_in.buffer[3]==127);drain_fader();
    fake_adc.STATR=0;fake_tick.CNT+=10;scan_crossfader();fake_tick.CNT+=10;scan_crossfader();assert(!fader_enabled);
    auto_tick=1;crossfader_init();auto_tick=0;assert(!fader_enabled); // Calibration timeout.
    set_bit(GPIOC,1,0);++fake_tick.CNT;scan_full_layout();fake_tick.CNT+=15;scan_full_layout();
    const uint8_t load[4]={9,144,71,127};receive(load,4);
    assert_led_on();
    puts("PASS: PA1/channel1 long ADC sample, monotonic full-range fader, busy TX coalescing, ADC conversion/calibration timeout keeps buttons alive");
}
int main(int argc,char **argv)
{
    if(argc==2 && !strcmp(argv[1],"--pins")) {
        puts("net,MCU,routing_U1_pad");
#define PRINT_PIN(name,port,bit,pad) printf("%s,P%s%d,%d\n",#name,#port,bit,pad);
        PDC_BOARD_PINS(PRINT_PIN)
#undef PRINT_PIN
        return 0;
    }
    check_gpio_and_buttons();check_jogs_and_retry();check_playback_routing();
    check_end_warning_led();check_library_and_reset();check_adc_transport();
    puts("PASS: production PCB firmware integration (mock GPIO/ADC/USB, no hardware accessed)");
}
