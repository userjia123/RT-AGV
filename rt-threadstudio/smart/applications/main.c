/*
 * Copyright (c) 2006-2024, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-12     RT-Thread    first version
 */

#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#include "Hardware/pwm.h"
#include "Hardware/OLED.h"




int main(void)
{
   //    打印时钟信息
       LOG_D("System Clock information");
       LOG_D("SYSCLK_Frequency = %d", HAL_RCC_GetSysClockFreq());
       LOG_D("HCLK_Frequency   = %d", HAL_RCC_GetHCLKFreq());
       LOG_D("PCLK1_Frequency  = %d", HAL_RCC_GetPCLK1Freq());
       LOG_D("PCLK2_Frequency  = %d", HAL_RCC_GetPCLK2Freq());


       OLED_Init();

       OLED_ShowSignedNum(2,0,2,1,OLED_8X16);
       OLED_Update();
    while (1)
    {

        rt_thread_mdelay(1000);
    }

    return RT_EOK;
}
