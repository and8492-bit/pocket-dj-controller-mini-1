#ifndef HOST_CH32FUN_H
#define HOST_CH32FUN_H
#include <stdint.h>
#define DELAY_MS_TIME 1u
#define GPIO_Speed_In 0u
#define GPIO_CNF_IN_PUPD 8u
#define GPIO_Speed_10MHz 1u
#define GPIO_CNF_OUT_PP 0u
#define RCC_APB2Periph_GPIOA 1u
#define RCC_APB2Periph_GPIOC 2u
#define RCC_APB2Periph_GPIOD 4u
#define RCC_APB2Periph_AFIO 8u
#define RCC_APB2Periph_ADC1 16u
#define RCC_ADCPRE_DIV4 (2u << 11)
#define ADC_ADON 1u
#define ADC_CAL 4u
#define ADC_RSTCAL 8u
#define ADC_EXTSEL 0x0e0000u
#define ADC_SWSTART 0x400000u
#define ADC_EOC 2u
#define FLASH_KEY1 0x45670123u
#define FLASH_KEY2 0xcdef89abu
#define FLASH_CTLR_LOCK 0x80u
typedef struct { uint32_t INDR, BSHR, CFGLR; } GPIO_TypeDef;
static GPIO_TypeDef fake_a, fake_c, fake_d;
#define GPIOA (&fake_a)
#define GPIOC (&fake_c)
#define GPIOD (&fake_d)
static struct { uint32_t APB2PCENR, CFGR0, APB2PRSTR; } fake_rcc;
static struct { uint32_t PCFR1; } fake_afio;
static struct { uint32_t CTLR2, STATR, RSQR1, RSQR2, RSQR3, SAMPTR2, RDATAR; } fake_adc;
static struct { uint32_t STATR, KEYR, BOOT_MODEKEYR, CTLR; } fake_flash;
static struct fake_tick_type { uint32_t CNT; } fake_tick;
static uint8_t auto_tick, auto_calibrate;
#define RCC (&fake_rcc)
#define AFIO (&fake_afio)
#define ADC1 (&fake_adc)
#define FLASH (&fake_flash)
static inline struct fake_tick_type *host_tick(void)
{
    if (auto_tick) ++fake_tick.CNT;
    if (auto_calibrate) fake_adc.CTLR2 &= ~(ADC_CAL | ADC_RSTCAL);
    return &fake_tick;
}
#define SysTick host_tick()
static inline void SystemInit(void) { }
static inline void Delay_Us(unsigned n) { (void)n; }
static inline void Delay_Ms(unsigned n) { (void)n; }
static inline void NVIC_SystemReset(void) { }
#endif
