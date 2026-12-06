#ifndef CROSSFADER_H
#define CROSSFADER_H
#include "fader_filter.h"

static uint8_t fader_enabled;
static fader_filter_t fader;

static uint8_t adc_wait_clear(uint32_t flag)
{
    uint32_t start = (uint32_t)SysTick->CNT;
    while (ADC1->CTLR2 & flag) {
        if ((uint32_t)((uint32_t)SysTick->CNT - start) >= 10u * DELAY_MS_TIME)
            return 0;
    }
    return 1;
}

static void crossfader_init(void)
{
    const board_pin_t *pin = &board_pins[BOARD_FADER];
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1;
    pin->port->CFGLR &= ~(0xfu << (4 * pin->bit));
    // 48 MHz / 4 = 12 MHz ADC clock.
    RCC->CFGR0 = (RCC->CFGR0 & ~(0x1fu << 11)) | RCC_ADCPRE_DIV4;
    RCC->APB2PRSTR |= RCC_APB2Periph_ADC1;
    RCC->APB2PRSTR &= ~RCC_APB2Periph_ADC1;
    ADC1->RSQR1 = 0;
    ADC1->RSQR2 = 0;
    ADC1->RSQR3 = BOARD_FADER_ADC_CHANNEL;
    ADC1->SAMPTR2 = 7u << (3 * BOARD_FADER_ADC_CHANNEL); // Long sample, B20k pot.
    ADC1->CTLR2 = ADC_ADON | ADC_EXTSEL;
    Delay_Us(10);
    ADC1->CTLR2 |= ADC_RSTCAL;
    if (!adc_wait_clear(ADC_RSTCAL)) return;
    ADC1->CTLR2 |= ADC_CAL;
    if (!adc_wait_clear(ADC_CAL)) return;
    fader_enabled = 1;
}

static void scan_crossfader(void)
{
    static uint8_t converting, sent = 255;
    static uint32_t started, last_sent;
    if (!fader_enabled) return;
    uint32_t now = (uint32_t)SysTick->CNT;
    if (converting) {
        if (ADC1->STATR & ADC_EOC) {
            fader_update(&fader, ADC1->RDATAR & 1023u);
            converting = 0;
        } else if ((uint32_t)(now - started) >= 10u * DELAY_MS_TIME) {
            // Keep USB/button operation alive if conversion ever stalls.
            fader_enabled = 0;
        }
    } else if ((uint32_t)(now - started) >= DELAY_MS_TIME) {
        started = now;
        ADC1->CTLR2 |= ADC_SWSTART;
        converting = 1;
    }
    // Called after scan_full_layout: button transitions get first use of TX.
    // Coalesce motion while busy; never block or publish an incomplete packet.
    if (fader.initialized && fader.value != sent && midi_send_ready() &&
        (uint32_t)(now - last_sent) >= 4u * DELAY_MS_TIME) {
        uint8_t msg[4] = {0x0b, 0xb0, 16, fader.value};
        midi_send(msg, 4);
        sent = fader.value;
        last_sent = now;
    }
}
#endif
