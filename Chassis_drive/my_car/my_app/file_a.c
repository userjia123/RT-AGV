/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-13     print       the first version
 */

#include "file_a.h"


/*  信号量  */
rt_sem_t encoder_sem = RT_NULL; //编码器信号
rt_sem_t ros_sem = RT_NULL; //ros信号
void init_sems(void){

    // 创建编码器信号量，初始值为 0
    encoder_sem = rt_sem_create("encoder_sem", 0, RT_IPC_FLAG_PRIO);
    if(encoder_sem == RT_NULL){
        rt_kprintf("Failed to create encoder semaphore.\n");
    }

    // 创建蓝牙信号量，初始值为 0
       ros_sem = rt_sem_create("ros_sem", 0, RT_IPC_FLAG_PRIO);
       if (ros_sem == RT_NULL)
       {
           rt_kprintf("Failed to create ros_sem semaphore.\n");
       }

}

INIT_APP_EXPORT(init_sems);

rt_mq_t speed_mq;  // 目标速度消息队列
rt_mq_t encoder_mq;  // 实际速度消息队列
//rt_mq_t pwm_mq;  // pid输出pwm消息队列

SpeedData current_data;//接收消息队列数据
Encoder_SpeedData Encoder_current_data;//接收消息队列数据
//Motor_Pwm pwm_data; //接收pwm消息数据

// 初始化消息队列
void init_speed_mq(void) {

    /* ros->pid */
    speed_mq = rt_mq_create("speed_mq", sizeof(SpeedData), 10, RT_IPC_FLAG_PRIO);
    if (speed_mq == RT_NULL) {
        rt_kprintf("Failed to create message queue.\n");
    }

    /* 编码器->pid  */
    encoder_mq = rt_mq_create("encoder_mq", sizeof(Encoder_SpeedData), 10, RT_IPC_FLAG_PRIO);
       if (encoder_mq == RT_NULL) {
           rt_kprintf("Failed to encoder create message queue.\n");
       }

//   /* pid->motor  */
//       pwm_mq = rt_mq_create("pwm_mq", sizeof(Motor_Pwm), 10, RT_IPC_FLAG_PRIO);
//         if (pwm_mq == RT_NULL) {
//             rt_kprintf("Failed to pwm_mq create message queue.\n");
//         }
}

INIT_APP_EXPORT(init_speed_mq);



