#pragma once
#include <stdint.h>

typedef enum {
  BLDC_DIR_CW = 0,
  BLDC_DIR_CCW = 1
} bldc_dir_t;

void bldc_init(uint16_t duty, uint32_t step_interval_us);
void bldc_set_duty(uint16_t duty);
void bldc_set_step_interval_us(uint32_t step_interval_us);
void bldc_set_direction(bldc_dir_t dir);
void bldc_enable_hall(uint8_t enable);
void bldc_start(void);
void bldc_stop(void);
void bldc_tick(void);
