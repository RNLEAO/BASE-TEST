#include "STC32Gxx.h"
#include "zf_gpio.h"
#include "zf_delay.h"
#include "negative_pressure_stage1.h"

#define NEG_PRESSURE_PWM_PIN       P3_3
#define NEG_PRESSURE_PWM_OUT       P33

static uint8 negative_pressure_clamp_duty(uint8 duty_percent)
{
    if(0u == duty_percent)
    {
        return 0u;
    }
    if(5u > duty_percent)
    {
        return 5u;
    }
    if(10u < duty_percent)
    {
        return 10u;
    }
    return duty_percent;
}

static uint16 negative_pressure_clamp_duration(uint16 duration_ms)
{
    if(100u > duration_ms)
    {
        return 100u;
    }
    if(300u < duration_ms)
    {
        return 300u;
    }
    return duration_ms;
}

void negative_pressure_stage1_off(void)
{
    NEG_PRESSURE_PWM_OUT = 0;
}

void negative_pressure_stage1_init(void)
{
    negative_pressure_stage1_off();
    gpio_mode(NEG_PRESSURE_PWM_PIN, GPO_PP);
    negative_pressure_stage1_off();
}

void negative_pressure_stage1_burst(uint8 duty_percent, uint16 duration_ms)
{
    uint16 cycles;
    uint16 index;
    uint32 high_time_us;
    uint32 low_time_us;

    duty_percent = negative_pressure_clamp_duty(duty_percent);
    if(0u == duty_percent)
    {
        negative_pressure_stage1_off();
        return;
    }

    duration_ms = negative_pressure_clamp_duration(duration_ms);
    cycles = (uint16)(((uint32)duration_ms * 1000u) / NEG_PRESSURE_STAGE1_PWM_PERIOD_US);
    high_time_us = ((uint32)NEG_PRESSURE_STAGE1_PWM_PERIOD_US * duty_percent) / 100u;
    low_time_us = NEG_PRESSURE_STAGE1_PWM_PERIOD_US - high_time_us;

    for(index = 0u; index < cycles; index++)
    {
        NEG_PRESSURE_PWM_OUT = 1;
        delay_us(high_time_us);
        NEG_PRESSURE_PWM_OUT = 0;
        delay_us(low_time_us);
    }

    negative_pressure_stage1_off();
}
