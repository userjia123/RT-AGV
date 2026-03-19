/*
 * Copyright (c) 2006-2024, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-08     RT-Thread    first version
 */

//rtt
#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>
#include <rtdevice.h>
#include <board.h>


//初始配置
#include "main.h"
//#include "dma.h"
//#include "tim.h"
//#include "usart.h"
//#include "gpio.h"

//工程文件
//#include "Motor.h"






int main(void)
{

       //    打印时钟信息
       LOG_D("System Clock information");
       LOG_D("SYSCLK_Frequency = %d", HAL_RCC_GetSysClockFreq());
       LOG_D("HCLK_Frequency   = %d", HAL_RCC_GetHCLKFreq());
       LOG_D("PCLK1_Frequency  = %d", HAL_RCC_GetPCLK1Freq());
       LOG_D("PCLK2_Frequency  = %d", HAL_RCC_GetPCLK2Freq());

//    Motor_advance();

    return RT_EOK;
}
