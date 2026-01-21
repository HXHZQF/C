#include "bldc.h"
#include "hal.h"
#include <stdint.h>

#define PHASE_A 0
#define PHASE_B 1
#define PHASE_C 2

typedef struct {
  uint8_t high;
  uint8_t low;
} commutation_t;

static const commutation_t kCommTable[6] = {
  {PHASE_A, PHASE_B},
  {PHASE_A, PHASE_C},
  {PHASE_B, PHASE_C},
  {PHASE_B, PHASE_A},
  {PHASE_C, PHASE_A},
  {PHASE_C, PHASE_B}
};

static const int8_t kHallToStep[8] = { -1, 0, 4, 5, 2, 1, 3, -1 };

typedef struct {
  uint16_t duty;
  uint32_t step_interval_us;
  uint32_t last_step_us;
  uint8_t step;
  uint8_t running;
  uint8_t use_hall;
  bldc_dir_t dir;
} bldc_state_t;

static bldc_state_t g_state;

static void bldc_apply_step(uint8_t step)
{
  const commutation_t *comm = &kCommTable[step];
  hal_pwm_set(PHASE_A, 0, 0, 0);
  hal_pwm_set(PHASE_B, 0, 0, 0);
  hal_pwm_set(PHASE_C, 0, 0, 0);
  hal_pwm_set(comm->high, 1, 0, g_state.duty);
  hal_pwm_set(comm->low, 0, 1, g_state.duty);
}

static uint8_t bldc_step_dir(uint8_t step)
{
  if (g_state.dir == BLDC_DIR_CW) {
    return step;
  }
  return (uint8_t)((6 - step) % 6);
}

void bldc_init(uint16_t duty, uint32_t step_interval_us)
{
  g_state.duty = duty;
  g_state.step_interval_us = step_interval_us;
  g_state.last_step_us = hal_micros();
  g_state.step = 0;
  g_state.running = 0;
  g_state.use_hall = 0;
  g_state.dir = BLDC_DIR_CW;
  bldc_apply_step(0);
}

void bldc_set_duty(uint16_t duty)
{
  g_state.duty = duty;
}

void bldc_set_step_interval_us(uint32_t step_interval_us)
{
  g_state.step_interval_us = step_interval_us;
}

void bldc_set_direction(bldc_dir_t dir)
{
  g_state.dir = dir;
}

void bldc_enable_hall(uint8_t enable)
{
  g_state.use_hall = enable ? 1 : 0;
}

void bldc_start(void)
{
  g_state.running = 1;
  g_state.last_step_us = hal_micros();
}

void bldc_stop(void)
{
  g_state.running = 0;
  hal_pwm_set(PHASE_A, 0, 0, 0);
  hal_pwm_set(PHASE_B, 0, 0, 0);
  hal_pwm_set(PHASE_C, 0, 0, 0);
}

void bldc_tick(void)
{
  if (!g_state.running) {
    return;
  }

  if (g_state.use_hall) {
    uint8_t hall = (uint8_t)(hal_read_hall() & 0x7);
    int8_t step = kHallToStep[hall];
    if (step >= 0) {
      g_state.step = (uint8_t)step;
      bldc_apply_step(bldc_step_dir(g_state.step));
      return;
    }
  }

  {
    uint32_t now = hal_micros();
    if ((uint32_t)(now - g_state.last_step_us) >= g_state.step_interval_us) {
      g_state.last_step_us = now;
      g_state.step = (uint8_t)((g_state.step + 1) % 6);
      bldc_apply_step(bldc_step_dir(g_state.step));
    }
  }
}
