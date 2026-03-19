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
    int temp = *((int*)param);
    rt_kprintf("value is %d",temp);
    while(1){
        OLED_ShowSignedNum(20,0,temp,2,OLED_8X16);
        OLED_Update();
        rt_thread_delay(100);
    }
}

int oled_entery_init(void){
    OLED_Init();
    static int a = 20;

    rt_thread_t oled = rt_thread_create("oled", oled_entery, (void*)&a, 610, 20, 10);

    if (oled != RT_NULL)
       {
           rt_thread_startup(oled);
       }
    rt_kprintf("Err");
    return 0;
}
INIT_APP_EXPORT(oled_entery_init);


