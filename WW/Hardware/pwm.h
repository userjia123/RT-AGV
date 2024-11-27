/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-13     print       the first version
 */
#ifndef HARDWARE_PWM_H_
#define HARDWARE_PWM_H_

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <stdlib.h>

extern rt_int32_t motor_v[4];

#define PWM_DEV "pwm1"
#define PWM_DEV_CH1 1
#define PWM_DEV_CH2 2
#define PWM_DEV_CH3 3
#define PWM_DEV_CH4 4


#define motor1_1 GET_PIN(B,0)
#define motor1_2 GET_PIN(B,1)
#define motor2_1 GET_PIN(G,6)
#define motor2_2 GET_PIN(B,14)
#define motor3_1 GET_PIN(C,4)
#define motor3_2 GET_PIN(A,7)
#define motor4_1 GET_PIN(A,6)
#define motor4_2 GET_PIN(A,4)

void set_pulse_motor(uint8_t id, rt_uint32_t pulse);
// 初始化电机
void motor_init(void);

// 控制电机前进
void Motor_advance(void );

// 控制电机后退
void Motor_backward(void);

// 控制电机左转
void Motor_left_turn(void);

// 控制电机右转
void Motor_right_turn(void);

// 控制电机左平移
void Motor_left_translate(void);

// 控制电机右平移
void Motor_right_translate(void);

// 控制电机左上平移
void Motor_Top_left(void);

// 控制电机左下平移
void Motor_Bottom_left(void);

// 控制电机右上平移
void Motor_Top_right(void);

// 控制电机右下平移
void Motor_Bottom_right(void);



// 控制电机停止
void Motor_stop(void);

//int pwm_entery_init(void);

void set_pulse_motor_pid(uint8_t id, rt_uint32_t pulse);

#endif /* HARDWARE_PWM_H_ */
