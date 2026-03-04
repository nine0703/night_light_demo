#ifndef NIGHT_LIGHT_DEMO_BOARD_STC8G1K08A_H
#define NIGHT_LIGHT_DEMO_BOARD_STC8G1K08A_H

#include <stdint.h>
#include <stdbool.h>

void board_clock_init(void);
void board_gpio_init(void);
void board_timer0_init_1ms(void);
void board_adc_init(void);

void board_enable_global_irq(void);

bool board_read_pir_pin(void);
uint16_t board_read_light_adc(void);
void board_set_lamp(bool on);
bool board_take_1ms_flag(void);

#endif
