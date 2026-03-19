/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-05-30     print       the first version
 */

#include "my_motor_thread.h"

//rt_uint8_t flag = 1;
//extern float vle_x ,vle_y ,vle_z;
int motor_entery(void *param)
{

    while(1)
    {
        //set_motion_state(vle_x*10,vle_y*10,vle_z*10);
        //set_motion_state()
        rt_thread_delay(200);
    }
}


void motor_entery_init()
{
    /* 电机使能函数必须打开!!! */
    motor_init();

    //move_forward();
    rt_thread_startup(rt_thread_create("pwmmotor", motor_entery, NULL, 1024, 20, 10));
}

INIT_APP_EXPORT(motor_entery_init);


static int motor_flag(int argc, char *argv[])
{
    if(argc != 2){
        rt_kprintf("Usage: %s flag\n", argv[0]);
                return -RT_ERROR;
    }

    // 将字符串转换为整数
        //flag= atof(argv[1]);


        //rt_kprintf("motor_flag:%d",flag);

    return 0;
}

//MSH_CMD_EXPORT(motor_flag, motor_flag);

