#pragma once
#include <stdint.h>

void hal_init(void);
uint32_t hal_micros(void);
void hal_delay_us(uint32_t us);
uint8_t hal_read_hall(void);
void hal_pwm_set(uint8_t phase, uint8_t high_en, uint8_t low_en, uint16_t duty);
