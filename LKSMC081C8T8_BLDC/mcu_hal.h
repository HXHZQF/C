#ifndef MCU_HAL_H
#define MCU_HAL_H

#include <stdint.h>

void hal_init(void);
uint16_t hal_speed_ref_read(void);
uint8_t hal_hall_read(void);
void hal_pwm_set(uint8_t phase, uint16_t duty);
void hal_phase_enable(uint8_t phase, uint8_t high_en, uint8_t low_en);
void hal_delay_ms(uint32_t ms);

#endif
