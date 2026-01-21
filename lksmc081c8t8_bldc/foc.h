#pragma once
#include <stdint.h>

typedef struct {
  float kp;
  float ki;
  float integral;
  float out_min;
  float out_max;
} foc_pi_t;

typedef struct {
  float dt;
  float vbus;
  float v_limit;
  foc_pi_t id;
  foc_pi_t iq;
} foc_ctrl_t;

void foc_init(foc_ctrl_t *ctrl, float dt, float vbus);
void foc_set_vbus(foc_ctrl_t *ctrl, float vbus);
void foc_set_dt(foc_ctrl_t *ctrl, float dt);
void foc_reset(foc_ctrl_t *ctrl);
void foc_pi_set(foc_pi_t *pi, float kp, float ki, float out_min, float out_max);
void foc_run(foc_ctrl_t *ctrl, float ia, float ib, float ic, float theta,
             float id_ref, float iq_ref, float *duty_a, float *duty_b,
             float *duty_c);
