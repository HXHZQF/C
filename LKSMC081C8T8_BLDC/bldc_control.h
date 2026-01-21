#ifndef BLDC_CONTROL_H
#define BLDC_CONTROL_H

#include <stdint.h>

void bldc_init(void);
void bldc_start(void);
void bldc_stop(void);
void bldc_update(uint8_t hall_state, uint16_t speed_ref);

#endif
