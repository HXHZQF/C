#include "bldc_control.h"
#include "mcu_hal.h"
#include "config.h"

#define PHASE_A 0U
#define PHASE_B 1U
#define PHASE_C 2U

#define STATE_OFF 0U
#define STATE_LOW 1U
#define STATE_HIGH 2U

static uint8_t running;
static uint16_t target_duty;
static uint16_t current_duty;

static void set_phase(uint8_t phase, uint8_t state, uint16_t duty)
{
    if (state == STATE_HIGH)
    {
        hal_pwm_set(phase, duty);
        hal_phase_enable(phase, 1U, 0U);
    }
    else if (state == STATE_LOW)
    {
        hal_phase_enable(phase, 0U, 1U);
    }
    else
    {
        hal_phase_enable(phase, 0U, 0U);
    }
}

static void outputs_off(void)
{
    set_phase(PHASE_A, STATE_OFF, 0);
    set_phase(PHASE_B, STATE_OFF, 0);
    set_phase(PHASE_C, STATE_OFF, 0);
}

static uint16_t map_speed_to_duty(uint16_t ref)
{
    uint32_t scaled;
    if (ref == 0)
    {
        return 0;
    }
    if (ref >= SPEED_REF_MAX)
    {
        return PWM_DUTY_MAX;
    }
    scaled = (uint32_t)ref * (uint32_t)(PWM_DUTY_MAX - PWM_DUTY_MIN);
    scaled /= SPEED_REF_MAX;
    return (uint16_t)(PWM_DUTY_MIN + scaled);
}

static void commutate(uint8_t hall, uint16_t duty)
{
    switch (hall & 0x07U)
    {
        case 0x01U:
            set_phase(PHASE_A, STATE_HIGH, duty);
            set_phase(PHASE_B, STATE_LOW, 0);
            set_phase(PHASE_C, STATE_OFF, 0);
            break;
        case 0x05U:
            set_phase(PHASE_A, STATE_HIGH, duty);
            set_phase(PHASE_C, STATE_LOW, 0);
            set_phase(PHASE_B, STATE_OFF, 0);
            break;
        case 0x04U:
            set_phase(PHASE_B, STATE_HIGH, duty);
            set_phase(PHASE_C, STATE_LOW, 0);
            set_phase(PHASE_A, STATE_OFF, 0);
            break;
        case 0x06U:
            set_phase(PHASE_B, STATE_HIGH, duty);
            set_phase(PHASE_A, STATE_LOW, 0);
            set_phase(PHASE_C, STATE_OFF, 0);
            break;
        case 0x02U:
            set_phase(PHASE_C, STATE_HIGH, duty);
            set_phase(PHASE_A, STATE_LOW, 0);
            set_phase(PHASE_B, STATE_OFF, 0);
            break;
        case 0x03U:
            set_phase(PHASE_C, STATE_HIGH, duty);
            set_phase(PHASE_B, STATE_LOW, 0);
            set_phase(PHASE_A, STATE_OFF, 0);
            break;
        default:
            outputs_off();
            break;
    }
}

void bldc_init(void)
{
    running = 0;
    target_duty = 0;
    current_duty = 0;
    outputs_off();
}

void bldc_start(void)
{
    running = 1;
    if (current_duty < PWM_DUTY_START)
    {
        current_duty = PWM_DUTY_START;
    }
    if (target_duty < current_duty)
    {
        target_duty = current_duty;
    }
}

void bldc_stop(void)
{
    running = 0;
    target_duty = 0;
    current_duty = 0;
    outputs_off();
}

void bldc_update(uint8_t hall_state, uint16_t speed_ref)
{
    if (!running)
    {
        return;
    }

    target_duty = map_speed_to_duty(speed_ref);

    if (target_duty == 0)
    {
        current_duty = 0;
        outputs_off();
        return;
    }

    if (current_duty < target_duty)
    {
        current_duty += PWM_RAMP_STEP;
        if (current_duty > target_duty)
        {
            current_duty = target_duty;
        }
    }
    else if (current_duty > target_duty)
    {
        if (current_duty > PWM_RAMP_STEP)
        {
            current_duty -= PWM_RAMP_STEP;
        }
        else
        {
            current_duty = 0;
        }
        if (current_duty < target_duty)
        {
            current_duty = target_duty;
        }
    }

    if (current_duty > PWM_DUTY_MAX)
    {
        current_duty = PWM_DUTY_MAX;
    }

    commutate(hall_state, current_duty);
}
