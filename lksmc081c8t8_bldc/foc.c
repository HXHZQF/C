#include "foc.h"
#include <math.h>

#define INV_SQRT3 0.5773502691896258f
#define SQRT3_BY2 0.8660254037844386f

static float foc_clamp(float v, float min_v, float max_v)
{
  if (v > max_v) {
    return max_v;
  }
  if (v < min_v) {
    return min_v;
  }
  return v;
}

static float foc_pi_run(foc_pi_t *pi, float err, float dt)
{
  float p = pi->kp * err;
  float i = pi->integral + pi->ki * err * dt;
  float out = p + i;

  if (out > pi->out_max) {
    out = pi->out_max;
    if (p > pi->out_max) {
      i = out - p;
    }
  } else if (out < pi->out_min) {
    out = pi->out_min;
    if (p < pi->out_min) {
      i = out - p;
    }
  }

  pi->integral = i;
  return out;
}

void foc_init(foc_ctrl_t *ctrl, float dt, float vbus)
{
  ctrl->dt = dt;
  ctrl->vbus = vbus;
  ctrl->v_limit = vbus * INV_SQRT3;
  ctrl->id.kp = 0.0f;
  ctrl->id.ki = 0.0f;
  ctrl->id.integral = 0.0f;
  ctrl->id.out_min = -ctrl->v_limit;
  ctrl->id.out_max = ctrl->v_limit;
  ctrl->iq.kp = 0.0f;
  ctrl->iq.ki = 0.0f;
  ctrl->iq.integral = 0.0f;
  ctrl->iq.out_min = -ctrl->v_limit;
  ctrl->iq.out_max = ctrl->v_limit;
}

void foc_set_vbus(foc_ctrl_t *ctrl, float vbus)
{
  ctrl->vbus = vbus;
  ctrl->v_limit = vbus * INV_SQRT3;
}

void foc_set_dt(foc_ctrl_t *ctrl, float dt)
{
  ctrl->dt = dt;
}

void foc_reset(foc_ctrl_t *ctrl)
{
  ctrl->id.integral = 0.0f;
  ctrl->iq.integral = 0.0f;
}

void foc_pi_set(foc_pi_t *pi, float kp, float ki, float out_min, float out_max)
{
  pi->kp = kp;
  pi->ki = ki;
  pi->out_min = out_min;
  pi->out_max = out_max;
  pi->integral = 0.0f;
}

void foc_run(foc_ctrl_t *ctrl, float ia, float ib, float ic, float theta,
             float id_ref, float iq_ref, float *duty_a, float *duty_b,
             float *duty_c)
{
  float i_alpha;
  float i_beta;
  float sin_t;
  float cos_t;
  float id;
  float iq;
  float vd;
  float vq;
  float v_alpha;
  float v_beta;
  float v_a;
  float v_b;
  float v_c;
  float v_max;
  float v_min;
  float v_offset;
  float da;
  float db;
  float dc;

  (void)ic;

  if (ctrl->vbus <= 0.0f) {
    *duty_a = 0.5f;
    *duty_b = 0.5f;
    *duty_c = 0.5f;
    return;
  }

  i_alpha = ia;
  i_beta = (ia + 2.0f * ib) * INV_SQRT3;

  sin_t = sinf(theta);
  cos_t = cosf(theta);

  id = i_alpha * cos_t + i_beta * sin_t;
  iq = -i_alpha * sin_t + i_beta * cos_t;

  vd = foc_pi_run(&ctrl->id, id_ref - id, ctrl->dt);
  vq = foc_pi_run(&ctrl->iq, iq_ref - iq, ctrl->dt);

  {
    float v_mag = sqrtf(vd * vd + vq * vq);
    if (v_mag > ctrl->v_limit && v_mag > 0.0f) {
      float scale = ctrl->v_limit / v_mag;
      vd *= scale;
      vq *= scale;
    }
  }

  v_alpha = vd * cos_t - vq * sin_t;
  v_beta = vd * sin_t + vq * cos_t;

  v_a = v_alpha;
  v_b = -0.5f * v_alpha + SQRT3_BY2 * v_beta;
  v_c = -0.5f * v_alpha - SQRT3_BY2 * v_beta;

  v_max = v_a;
  if (v_b > v_max) {
    v_max = v_b;
  }
  if (v_c > v_max) {
    v_max = v_c;
  }

  v_min = v_a;
  if (v_b < v_min) {
    v_min = v_b;
  }
  if (v_c < v_min) {
    v_min = v_c;
  }

  v_offset = 0.5f * (v_max + v_min);

  da = 0.5f + (v_a - v_offset) / ctrl->vbus;
  db = 0.5f + (v_b - v_offset) / ctrl->vbus;
  dc = 0.5f + (v_c - v_offset) / ctrl->vbus;

  *duty_a = foc_clamp(da, 0.0f, 1.0f);
  *duty_b = foc_clamp(db, 0.0f, 1.0f);
  *duty_c = foc_clamp(dc, 0.0f, 1.0f);
}
