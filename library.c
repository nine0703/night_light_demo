#include "library.h"
#include "board_stc8g1k08a.h"

static night_light_config_t g_cfg;
static night_light_status_t g_status;

static uint32_t g_last_motion_ms;
static uint16_t g_pir_high_ms;
static uint16_t g_pir_low_ms;
static uint16_t g_adc_fault_ms;

static uint16_t iir_filter_q8(uint16_t prev, uint16_t input, uint16_t alpha_q8)
{
    uint32_t acc = (uint32_t)alpha_q8 * input + (uint32_t)(256u - alpha_q8) * prev;
    return (uint16_t)(acc >> 8);
}

const night_light_config_t* night_light_default_config(void)
{
    static const night_light_config_t cfg = {
        1600,
        1900,
        50,
        200,
        26,
        30000,
        3000,
        8,
        4090,
        3000,
    };
    return &cfg;
}

void night_light_init(const night_light_config_t* cfg)
{
    if (cfg != 0) {
        g_cfg = *cfg;
    } else {
        g_cfg = *night_light_default_config();
    }

    g_status.lamp_on = false;
    g_status.env_is_dark = false;
    g_status.motion_present = false;
    g_status.adc_fault = false;
    g_status.adc_raw = 0;
    g_status.adc_filtered = 0;
    g_status.uptime_ms = 0;

    g_last_motion_ms = 0;
    g_pir_high_ms = 0;
    g_pir_low_ms = 0;
    g_adc_fault_ms = 0;

    board_set_lamp(false);
}

void night_light_tick_1ms(void)
{
    g_status.uptime_ms++;
}

static void update_motion_state_10ms(void)
{
    bool pir_high = board_read_pir_pin();

    if (pir_high) {
        if (g_pir_high_ms < 60000u) {
            g_pir_high_ms += 10u;
        }
        g_pir_low_ms = 0;
    } else {
        if (g_pir_low_ms < 60000u) {
            g_pir_low_ms += 10u;
        }
        g_pir_high_ms = 0;
    }

    if (!g_status.motion_present && g_pir_high_ms >= g_cfg.pir_assert_ms) {
        g_status.motion_present = true;
        if (g_status.uptime_ms > g_cfg.startup_ignore_pir_ms) {
            g_last_motion_ms = g_status.uptime_ms;
        }
    }

    if (g_status.motion_present && g_pir_low_ms >= g_cfg.pir_release_ms) {
        g_status.motion_present = false;
    }

    if (g_status.motion_present && g_status.uptime_ms > g_cfg.startup_ignore_pir_ms) {
        g_last_motion_ms = g_status.uptime_ms;
    }
}

static void update_light_state_10ms(void)
{
    uint16_t adc = board_read_light_adc();
    g_status.adc_raw = adc;

    if (g_status.adc_filtered == 0u) {
        g_status.adc_filtered = adc;
    } else {
        g_status.adc_filtered = iir_filter_q8(g_status.adc_filtered, adc, g_cfg.light_filter_alpha_q8);
    }

    if (!g_status.env_is_dark) {
        if (g_status.adc_filtered <= g_cfg.adc_dark_on_threshold) {
            g_status.env_is_dark = true;
        }
    } else {
        if (g_status.adc_filtered >= g_cfg.adc_dark_off_threshold) {
            g_status.env_is_dark = false;
        }
    }

    if ((adc <= g_cfg.adc_fault_low) || (adc >= g_cfg.adc_fault_high)) {
        if (g_adc_fault_ms < 60000u) {
            g_adc_fault_ms += 10u;
        }
    } else {
        g_adc_fault_ms = 0u;
    }

    g_status.adc_fault = (g_adc_fault_ms >= g_cfg.adc_fault_persist_ms);
}

static void update_lamp_state(void)
{
    bool should_on = false;

    if (!g_status.adc_fault && g_status.env_is_dark) {
        if ((g_status.uptime_ms - g_last_motion_ms) <= g_cfg.hold_time_ms) {
            should_on = true;
        }
    }

    g_status.lamp_on = should_on;
    board_set_lamp(should_on);
}

void night_light_task_10ms(void)
{
    update_motion_state_10ms();
    update_light_state_10ms();
    update_lamp_state();
}

void night_light_get_status(night_light_status_t* out_status)
{
    if (out_status != 0) {
        *out_status = g_status;
    }
}
