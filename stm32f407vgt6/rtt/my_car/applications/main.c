/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-05-28     RT-Thread    first version
 */

#include <rtthread.h>
#include <board.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#define LED0_PIN    GET_PIN(B,2)

int main(void)
{
    rt_pin_mode(LED0_PIN, PIN_MODE_OUTPUT);
    int count = 1;

    //    打印时钟信息
        LOG_D("System Clock information");
        LOG_D("SYSCLK_Frequency = %d", HAL_RCC_GetSysClockFreq());
        LOG_D("HCLK_Frequency   = %d", HAL_RCC_GetHCLKFreq());
        LOG_D("PCLK1_Frequency  = %d", HAL_RCC_GetPCLK1Freq());
        LOG_D("PCLK2_Frequency  = %d", HAL_RCC_GetPCLK2Freq());

    while (count++)
    {
        //LOG_D("Hello RT-Thread!");
        rt_pin_write(LED0_PIN, count % 2);
        rt_thread_mdelay(1000);
    }

    return RT_EOK;
}
