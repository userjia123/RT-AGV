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

rt_uint8_t flag = 1;

int motor_entery(void *param)
{
    while(1)
    {
      switch (flag) {
        case 1:
            move_forward();
            break;
        case 2:
            move_forward();
            break;
        case 3:
            move_backward();
            break;
        case 4:
            move_left();
            break;
        case 5:
            move_right();
            break;
        default:
            break;
    }
        //rt_thread_delay(10);
    }
}


void motor_entery_init()
{
    motor_init();
    rt_thread_startup(rt_thread_create("pwm_motor", motor_entery, NULL, 4096, 20, 10));
}

INIT_APP_EXPORT(motor_entery_init);


static int motor_flag(int argc, char *argv[])
{
    if(argc != 2){
        rt_kprintf("Usage: %s flag\n", argv[0]);
                return -RT_ERROR;
    }

    // 将字符串转换为整数
        flag= atof(argv[1]);


        rt_kprintf("motor_flag:%d",flag);

    return 0;
}

MSH_CMD_EXPORT(motor_flag, motor_flag);

