/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-20     print       the first version
 */

#include "oled_thread.h"



void oled_entery(void *param){
    //int temp = *((int*)param);

    while(1){
        OLED_ShowSignedNum(2,5,seep[0],4,OLED_6X8);
        OLED_ShowSignedNum(2,20,seep[1],4,OLED_6X8);
        OLED_ShowSignedNum(2,35,seep[2],4,OLED_6X8);
        OLED_ShowSignedNum(2,50,seep[3],4,OLED_6X8);

        OLED_ShowSignedNum(40,5,motor_v[0],4,OLED_6X8);
        OLED_ShowSignedNum(40,20,motor_v[1],4,OLED_6X8);
        OLED_ShowSignedNum(40,35,motor_v[2],4,OLED_6X8);
        OLED_ShowSignedNum(40,50,motor_v[3],4,OLED_6X8);
        OLED_Update();
        rt_thread_delay(100);
    }
}

int oled_entery_init(void){
    OLED_Init();
    //static int a = 20;

    rt_thread_t oled = rt_thread_create("oled", oled_entery, NULL, 610, 20, 10);

    if (oled != RT_NULL)
       {
           rt_thread_startup(oled);
       }
    rt_kprintf("Err");
    return 0;
}
INIT_APP_EXPORT(oled_entery_init);


