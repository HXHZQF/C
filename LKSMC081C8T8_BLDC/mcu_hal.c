#include "mcu_hal.h"
#include "config.h"

static uint16_t pwm_duty[3];
static uint8_t pwm_high_en[3];
static uint8_t pwm_low_en[3];
static uint16_t speed_ref;
static uint8_t hall_state;

void hal_init(void)
{
    uint8_t i;
    for (i = 0; i < 3; ++i)
    {
        pwm_duty[i] = 0;
        pwm_high_en[i] = 0;
        pwm_low_en[i] = 0;
    }
    speed_ref = 0;
    hall_state = 0;
}

uint16_t hal_speed_ref_read(void)
{
    return speed_ref;
}

uint8_t hal_hall_read(void)
{
    return hall_state;
}

void hal_pwm_set(uint8_t phase, uint16_t duty)
{
    if (phase < 3)
    {
        if (duty > PWM_DUTY_MAX)
        {
            duty = PWM_DUTY_MAX;
        }
        pwm_duty[phase] = duty;
    }
}

void hal_phase_enable(uint8_t phase, uint8_t high_en, uint8_t low_en)
{
    if (phase < 3)
    {
        pwm_high_en[phase] = high_en ? 1U : 0U;
        pwm_low_en[phase] = low_en ? 1U : 0U;
    }
}

void hal_delay_ms(uint32_t ms)
{
    volatile uint32_t i;
    for (i = 0; i < ms * 1000U; ++i)
    {
    }
}
