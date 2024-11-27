/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-27     print       the first version
 */
#ifndef HARDWARE_PID_H_
#define HARDWARE_PID_H_

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include "pwm.h"

typedef struct{
       int P;          // 比例系数
       float I;          // 积分系数
       int D;          // 微分系数
       float ek;       // 当前偏差
       float ek_1;     // 上一次偏差
       float integral; // 积分项
       float pwm;      // 计算出的PWM值
}pid;

extern pid pid_motor1,pid_motor2,pid_motor3,pid_motor4;

extern pid *pid_motor_1 ;
extern pid *pid_motor_2 ;
extern pid *pid_motor_3 ;
extern pid *pid_motor_4 ;



void pid_init(void);
void pid_pwm(pid* pid_motor,rt_int32_t Encoder,rt_int32_t Target);
void pid_purge(pid* pid_motor);

#endif /* HARDWARE_PID_H_ */
