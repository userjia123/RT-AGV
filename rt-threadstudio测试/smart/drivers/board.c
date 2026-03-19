/*
 * Copyright (c) 2006-2024, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-12     RealThread   first version
 */

#include <rtthread.h>
#include <board.h>
#include <drv_common.h>


////hal库宏
//#define P1_Pin GPIO_PIN_8
//#define P1_GPIO_Port GPIOA
//#define P2_Pin GPIO_PIN_9
//#define P2_GPIO_Port GPIOA
//#define P3_Pin GPIO_PIN_10
//#define P3_GPIO_Port GPIOA
//#define P4_Pin GPIO_PIN_11
//#define P4_GPIO_Port GPIOA




__weak void rt_hw_board_init()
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

//void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle)
//{
//
//  GPIO_InitTypeDef GPIO_InitStruct = {0};
//  if(timHandle->Instance==TIM1)
//  {
//  /* USER CODE BEGIN TIM1_MspPostInit 0 */
//
//  /* USER CODE END TIM1_MspPostInit 0 */
//
//    __HAL_RCC_GPIOA_CLK_ENABLE();
//    /**TIM1 GPIO Configuration
//    PA8     ------> TIM1_CH1
//    PA9     ------> TIM1_CH2
//    PA10     ------> TIM1_CH3
//    PA11     ------> TIM1_CH4
//    */
//    GPIO_InitStruct.Pin = P1_Pin|P2_Pin|P3_Pin|P4_Pin;
//    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
//    GPIO_InitStruct.Pull = GPIO_NOPULL;
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//    GPIO_InitStruct.Alternate = GPIO_AF1_TIM1;
//    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
//
//  /* USER CODE BEGIN TIM1_MspPostInit 1 */
//
//  /* USER CODE END TIM1_MspPostInit 1 */
//  }
//
//}

//void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef* tim_pwmHandle)
//{
//
//  if(tim_pwmHandle->Instance==TIM1)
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
//}



