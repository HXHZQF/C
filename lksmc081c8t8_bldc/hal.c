#include "hal.h"
#include <stdint.h>
#include <time.h>

static uint64_t g_start_ns;

static uint64_t hal_now_ns(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ((uint64_t)ts.tv_sec * 1000000000ull) + (uint64_t)ts.tv_nsec;
}

void hal_init(void)
{
  g_start_ns = hal_now_ns();
}

uint32_t hal_micros(void)
{
  uint64_t now = hal_now_ns();
  return (uint32_t)((now - g_start_ns) / 1000ull);
}

void hal_delay_us(uint32_t us)
{
  struct timespec ts;
  ts.tv_sec = (time_t)(us / 1000000u);
  ts.tv_nsec = (long)((us % 1000000u) * 1000u);
  nanosleep(&ts, 0);
}

uint8_t hal_read_hall(void)
{
  return 0;
}

void hal_pwm_set(uint8_t phase, uint8_t high_en, uint8_t low_en, uint16_t duty)
{
  (void)phase;
  (void)high_en;
  (void)low_en;
  (void)duty;
}
