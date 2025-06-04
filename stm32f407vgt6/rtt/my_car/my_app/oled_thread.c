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

extern rt_int32_t count_3 ;
extern rt_int32_t count_4 ;
extern rt_int32_t count_5 ;
extern rt_int32_t count_8 ;

void oled_entery(void *param){
    //int temp = *((int*)param);

    while(1){
        OLED_ShowSignedNum(2,5,count_3,4,OLED_6X8);
        OLED_ShowSignedNum(2,20,count_4,4,OLED_6X8);
        OLED_ShowSignedNum(2,35,count_5,4,OLED_6X8);
        OLED_ShowSignedNum(2,50,count_8,4,OLED_6X8);


        OLED_Update();
        rt_thread_delay(20);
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


