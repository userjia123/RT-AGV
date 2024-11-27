/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-13     print       the first version
 */


#include "motor.h"
#include "pid.h"


int motor_entery(void *param)
{

    //Motor_advance();
    while(1)
    {
        // 写循环不要让线程空转,会占用cpu时间,导致其它线程没有运行时间
        // 还有就是驱动代码要和应用代码分层
        rt_thread_delay(10);
    }
}


void motor_entery_init()
{
    pwm_entery_init();
    rt_thread_startup(rt_thread_create("pwm_motor", motor_entery, NULL, 512, 20, 10));
}

INIT_APP_EXPORT(motor_entery_init);


