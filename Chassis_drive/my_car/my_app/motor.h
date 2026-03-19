/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-05-30     print       the first version
 */
#ifndef MY_APP_MOTOR_H_
#define MY_APP_MOTOR_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>


#include "pwm.h"
#include "pid.h"
void mecanum_inverse_kinematics(float vx, float vy, float wz, float motor_speeds[4]);
void motor_init(void);
/* 方向  */
#define motor1_1 GET_PIN(A,4)
#define motor1_2 GET_PIN(C,4)
#define motor2_1 GET_PIN(B,0)
#define motor2_2 GET_PIN(E,7)
#define motor3_1 GET_PIN(E,15)
#define motor3_2 GET_PIN(B,13)
#define motor4_1 GET_PIN(B,15)
#define motor4_2 GET_PIN(D,11)

void Motor1_Forward(void);
void Motor1_Stop(void);
void Motor1_Backward(void);

void Motor2_Forward(void);
void Motor2_Stop(void);
void Motor2_Backward(void);

void Motor3_Forward(void);
void Motor3_Stop(void);
void Motor3_Backward(void);

void Motor4_Forward(void);
void Motor4_Stop(void);
void Motor4_Backward(void);


/* ******************************************************************开环指令 *********************  */

void set_motion_state(float linear, float lateral, float angular);
void set_motion_state_ros(float linear, float lateral, float angular);
// 前进/后退
void move_forward(void);
void move_backward(void);

// 横移
void move_left(void);// 左移
void move_right(void);// 右移

// 旋转
void rotate_cw(void);// 顺时针旋转
void rotate_ccw(void);// 逆时针旋转

// 原地旋转组合动作
void pivot_turn_left(void);// 原地左转
void pivot_turn_right(void);// 原地右转

// 复合运动示例
void diagonal_forward_left(void);  // 前左斜向移动
void diagonal_forward_right(void);// 后右斜向移动

void motor_stop(void);
#endif /* MY_APP_MOTOR_H_ */
