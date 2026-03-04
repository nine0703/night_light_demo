# night-light-demo

STC8G1K08A night light firmware (C language).

## Features
- PIR motion detection with assert/release debounce
- Ambient light ADC filtering + hysteresis threshold
- Lamp hold-on timer after last motion
- Startup PIR mask window
- ADC fault detection (stuck low/high) and fail-safe lamp off

## File layout
- `main.c`: scheduler loop (1ms tick, 10ms control task)
- `board_stc8g1k08a.[ch]`: board/HAL layer, GPIO/ADC/T0 ISR
- `library.[ch]`: application control logic and parameter model

## Default pin mapping
- PIR input: `P3.2`
- Light sensor ADC: `P1.5` (ADC channel 5)
- Lamp output: `P5.4` (high = on)

Adjust pin mapping in `board_stc8g1k08a.c` to match your PCB.

## Control strategy
Lamp turns on only when:
1. ambient is dark (`adc_filtered <= adc_dark_on_threshold`), and
2. no ADC fault, and
3. motion happened within `hold_time_ms`.

Lamp turns off when any condition is not met.

## Production tuning checklist
1. Measure ADC in bright and dark scenes (at least 30 samples each).
2. Set `adc_dark_on_threshold`/`adc_dark_off_threshold` with enough hysteresis margin.
3. Set `hold_time_ms` by product UX target (for example 20s~60s).
4. Set `pir_assert_ms` and `pir_release_ms` to reject chatter.
5. Keep `adc_fault_*` so broken sensor or short/open fails safely.

## Note
This code targets STC8 toolchains using `STC8G.H` (Keil C51 style SFR/sbit).
