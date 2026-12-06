#ifndef UIAP_BOOT_H
#define UIAP_BOOT_H

// UIAPduino Pro Micro CH32V003 V1.4 factory bootloader only.
// Adapt the manufacturer's seamless-switch setup to ch32fun/rv003usb.
// This changes the reset-start register, not the bootloader or option bytes.
static inline void uiap_prepare_reset_boot(void)
{
    // Fixed D- pull-up: briefly drive PD4 low so the host sees a detach.
    // Called before USB interrupts are enabled. usb_setup() releases PD4
    // back to floating input for normal USB MIDI operation afterwards.
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOD;
    GPIOD->BSHR = 1u << (4 + 16);
    GPIOD->CFGLR = (GPIOD->CFGLR & ~(0xfu << (4 * 4))) |
        ((GPIO_Speed_10MHz | GPIO_CNF_OUT_PP) << (4 * 4));
    Delay_Ms(20);

    const uint32_t boot_mode = 1u << 14;
    if (FLASH->STATR & boot_mode) {
        NVIC_SystemReset();
        while (1) { }
    }

    // Equivalent to the vendor's SystemReset_StartMode(Start_Mode_BOOT).
    FLASH->KEYR = FLASH_KEY1;
    FLASH->KEYR = FLASH_KEY2;
    FLASH->BOOT_MODEKEYR = FLASH_KEY1;
    FLASH->BOOT_MODEKEYR = FLASH_KEY2;
    FLASH->STATR &= ~boot_mode;
    FLASH->STATR |= boot_mode;
    FLASH->CTLR |= FLASH_CTLR_LOCK;
}
#endif
