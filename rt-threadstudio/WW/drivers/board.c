/*
 * Copyright (c) 2006-2024, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-15     RealThread   first version
 */

#include <rtthread.h>
#include <board.h>
#include <drv_common.h>

RT_WEAK void rt_hw_board_init()
{
    extern void hw_board_init(char *clock_src, int32_t clock_src_freq, int32_t clock_target_freq);

    /* Heap initialization */
#if defined(RT_USING_HEAP)
    rt_system_heap_init((void *) HEAP_BEGIN, (void *) HEAP_END);
#endif

    hw_board_init(BSP_CLOCK_SOURCE, BSP_CLOCK_SOURCE_FREQ_MHZ, BSP_CLOCK_SYSTEM_FREQ_MHZ);

    /* Set the shell console output device */
#if defined(RT_USING_DEVICE) && defined(RT_USING_CONSOLE)
    rt_console_set_device(RT_CONSOLE_DEVICE_NAME);
#endif

    /* Board underlying hardware initialization */
#ifdef RT_USING_COMPONENTS_INIT
    rt_components_board_init();
#endif

}

//void HAL_TIM_MspPostInit(TIM_HandleTypeDef* htim)
//{
//  GPIO_InitTypeDef GPIO_InitStruct = {0};
//  if(htim->Instance==TIM1)
//  {
//  /* USER CODE BEGIN TIM1_MspPostInit 0 */
//
//  /* USER CODE END TIM1_MspPostInit 0 */
//
//    __HAL_RCC_GPIOE_CLK_ENABLE();
//    /**TIM1 GPIO Configuration
//    PE9     ------> TIM1_CH1
//    PE11     ------> TIM1_CH2
//    PE13     ------> TIM1_CH3
//    PE14     ------> TIM1_CH4
//    */
//    GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_11|GPIO_PIN_13|GPIO_PIN_14;
//    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
//    GPIO_InitStruct.Pull = GPIO_NOPULL;
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//    GPIO_InitStruct.Alternate = GPIO_AF1_TIM1;
//    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
//
//  /* USER CODE BEGIN TIM1_MspPostInit 1 */
//
//  /* USER CODE END TIM1_MspPostInit 1 */
//  }
//
//}
///**
//* @brief TIM_Base MSP De-Initialization
//* This function freeze the hardware resources used in this example
//* @param htim_base: TIM_Base handle pointer
//* @retval None
//*/
//void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef* htim_base)
//{
//  if(htim_base->Instance==TIM1)
//  {
//  /* USER CODE BEGIN TIM1_MspDeInit 0 */
//
//  /* USER CODE END TIM1_MspDeInit 0 */
//    /* Peripheral clock disable */
//    __HAL_RCC_TIM1_CLK_DISABLE();
//  /* USER CODE BEGIN TIM1_MspDeInit 1 */
//
//  /* USER CODE END TIM1_MspDeInit 1 */
//  }
//
//}
