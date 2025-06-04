/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-05-30     print       the first version
 */
#ifndef MY_APP_PWM_H_
#define MY_APP_PWM_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>

#include "motor.h"
#include <math.h>
/* PWM */
#define PWM_DEV "pwm1"
#define PWM_DEV_CH1 1
#define PWM_DEV_CH2 2
#define PWM_DEV_CH3 3
#define PWM_DEV_CH4 4

void set_pwm_enable(void);


void App_PWM_Set_M1(float Duty);  //电机1 pwm占空比输出控制   Duty   Duty:-100 - 100;
void App_PWM_Set_M2(float Duty);
void App_PWM_Set_M3(float Duty);
void App_PWM_Set_M4(float Duty);

#endif /* MY_APP_PWM_H_ */
