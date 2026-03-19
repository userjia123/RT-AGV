/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-11     print       the first version
 */
#ifndef CUBEMX_HARDWARE_MOTOR_H_
#define CUBEMX_HARDWARE_MOTOR_H_

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

void motor1_Forwardrotation(void);
void motor1_rollback(void);

void motor2_Forwardrotation(void);
void motor2_rollback(void);

void motor3_Forwardrotation(void);
void motor3_rollback(void);

void motor4_Forwardrotation(void);
void motor4_rollback(void);

void motor_compare(uint16_t motor_1,uint16_t motor_2,uint16_t motor_3,uint16_t motor_4);

void Motor_advance(void);
void Motor_Backoff(void);
void Motor_left_turn(void);
void Motor_right_turn(void);
void Motor_left_translate(void);
void Motor_right_translate(void);
void Motor_Top_left(void);
void Motor_Bottom_left(void);
void Motor_Top_right(void);
void Motor_Bottom_right(void);

#endif /* CUBEMX_HARDWARE_MOTOR_H_ */
