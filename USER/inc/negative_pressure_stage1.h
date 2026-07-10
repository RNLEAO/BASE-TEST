#ifndef __NEGATIVE_PRESSURE_STAGE1_H_
#define __NEGATIVE_PRESSURE_STAGE1_H_

#include "common.h"

#define NEG_PRESSURE_STAGE1_DUTY_PERCENT      (5u)
#define NEG_PRESSURE_STAGE1_BURST_TIME_MS     (100u)
#define NEG_PRESSURE_STAGE1_PWM_PERIOD_US     (10000u)

void negative_pressure_stage1_init(void);
void negative_pressure_stage1_off(void);
void negative_pressure_stage1_burst(uint8 duty_percent, uint16 duration_ms);

#endif
