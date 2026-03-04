#include "library.h"
#include "board_stc8g1k08a.h"

void main(void)
{
    uint8_t task_div_10ms = 0;

    board_clock_init();
    board_gpio_init();
    board_adc_init();
    board_timer0_init_1ms();

    night_light_init(0);
    board_enable_global_irq();

    while (1) {
        if (board_take_1ms_flag()) {
            night_light_tick_1ms();

            task_div_10ms++;
            if (task_div_10ms >= 10u) {
                task_div_10ms = 0;
                night_light_task_10ms();
            }
        }
    }
}
