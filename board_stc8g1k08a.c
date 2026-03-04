#include "board_stc8g1k08a.h"

#include <STC8G.H>

/*
 * Pin mapping (adjust if your PCB differs):
 * PIR input      : P3.2
 * Light ADC      : P1.5 / ADC channel 5
 * Lamp output    : P5.4 (high = on)
 */

sbit PIR_PIN = P3 ^ 2;
sbit LAMP_PIN = P5 ^ 4;

static volatile uint8_t g_t0_1ms_ticks;

void board_clock_init(void)
{
    /* Default IRC is enough for this control task; keep startup robust. */
}

void board_gpio_init(void)
{
    P3M0 &= (uint8_t)~0x04;
    P3M1 |= 0x04;

    P5M0 |= 0x10;
    P5M1 &= (uint8_t)~0x10;
    LAMP_PIN = 0;

    P1M0 |= 0x20;
    P1M1 |= 0x20;
}

void board_timer0_init_1ms(void)
{
    AUXR |= 0x80;
    TMOD &= 0xF0;
    TL0 = 0x18;
    TH0 = 0xFC;
    ET0 = 1;
    TR0 = 1;
}

void board_adc_init(void)
{
    ADCCFG = 0x20;
    ADC_CONTR = 0x80;
}

void board_enable_global_irq(void)
{
    EA = 1;
}

bool board_read_pir_pin(void)
{
    return (PIR_PIN != 0);
}

uint16_t board_read_light_adc(void)
{
    uint16_t val;

    ADC_CONTR &= (uint8_t)~0x0F;
    ADC_CONTR |= 0x05;
    ADC_CONTR |= 0x40;

    while ((ADC_CONTR & 0x20) == 0) {
    }
    ADC_CONTR &= (uint8_t)~0x20;

    val = ((uint16_t)ADC_RES << 8) | ADC_RESL;
    return val;
}

void board_set_lamp(bool on)
{
    LAMP_PIN = on ? 1 : 0;
}

bool board_take_1ms_flag(void)
{
    if (g_t0_1ms_ticks == 0u) {
        return false;
    }

    g_t0_1ms_ticks--;
    return true;
}

void timer0_isr(void) interrupt 1
{
    TL0 = 0x18;
    TH0 = 0xFC;
    if (g_t0_1ms_ticks < 250u) {
        g_t0_1ms_ticks++;
    }
}
