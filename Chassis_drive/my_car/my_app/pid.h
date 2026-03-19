/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-13     print       the first version
 */
#ifndef MY_APP_PID_H_
#define MY_APP_PID_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include "motor.h"
#include "file_a.h"
#include "pwm.h"
typedef struct
{
  float Kp;                       //比例系数Proportional
  float Ki;                       //积分系数Integral
  float Kd;                       //微分系数Derivative

  float Ek;                       //当前误差
  float Ek1;                      //前一次误差 e(k-1)
  float Ek2;                      //再前一次误差 e(k-2)
  float LocSum;                   //累计积分位置
  float u_prev;      // 上一次的输出值
}PID_LocTypeDef;


// 控制模式枚举
typedef enum {
    CONTROL_MODE_PID = 0,    // PID闭环控制模式
    CONTROL_MODE_RC,         // 遥控开环模式
    CONTROL_MODE_STOP,        // 停止模式
    CONTROL_MODE_Count                     //计数
} control_mode_t;

extern control_mode_t current_mode;

void PID_Init_M1(void);
void PID_Init_M2(void);
void PID_Init_M3(void);
void PID_Init_M4(void);
void PID_Out_Stop(void);

// control_mode.h
#ifdef __cplusplus
extern "C" {
#endif

void set_control_mode(control_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif /* MY_APP_PID_H_ */
