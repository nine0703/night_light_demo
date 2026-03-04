#ifndef NIGHT_LIGHT_DEMO_LIBRARY_H
#define NIGHT_LIGHT_DEMO_LIBRARY_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint16_t adc_dark_on_threshold;
    uint16_t adc_dark_off_threshold;
    uint16_t pir_assert_ms;
    uint16_t pir_release_ms;
    uint16_t light_filter_alpha_q8;
    uint32_t hold_time_ms;
    uint32_t startup_ignore_pir_ms;
    uint16_t adc_fault_low;
    uint16_t adc_fault_high;
    uint32_t adc_fault_persist_ms;
} night_light_config_t;

typedef struct {
    bool lamp_on;
    bool env_is_dark;
    bool motion_present;
    bool adc_fault;
    uint16_t adc_raw;
    uint16_t adc_filtered;
    uint32_t uptime_ms;
} night_light_status_t;

void night_light_init(const night_light_config_t* cfg);
void night_light_tick_1ms(void);
void night_light_task_10ms(void);
void night_light_get_status(night_light_status_t* out_status);

const night_light_config_t* night_light_default_config(void);

#endif
