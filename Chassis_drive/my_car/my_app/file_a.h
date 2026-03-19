/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-13     print       the first version
 */
#ifndef MY_APP_FILE_A_H_
#define MY_APP_FILE_A_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>


// 定义数据结构(目标速度消息队列)
typedef struct {
    float x;
    float y;
    float z;
} SpeedData;

extern rt_mq_t speed_mq; //初始化消息队列



// 定义数据结构(目标速度消息队列)
typedef struct {
    float M1;
    float M2;
    float M3;
    float M4;

} Encoder_SpeedData;





//// 定义数据结构(目标速度消息队列)
//typedef struct {
//    float pwm1;
//    float pwm2;
//    float pwm3;
//    float pwm4;
//
//} Motor_Pwm;




extern rt_mq_t speed_mq; //初始化消息队列
extern rt_mq_t encoder_mq;  // 实际速度消息队列
//extern rt_mq_t pwm_mq;  // pid输出pwm消息队列


extern rt_sem_t encoder_sem;  //编码器信号
extern rt_sem_t ros_sem; //ros信号

//extern rt_mq_t speed_mq;  // 消息队列
extern SpeedData current_data;//接收消息队列数据
extern Encoder_SpeedData Encoder_current_data;//接收消息队列数据
//extern Motor_Pwm pwm_data; //接收pwm消息数据



#endif /* MY_APP_FILE_A_H_ */
