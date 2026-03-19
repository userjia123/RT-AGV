/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define BUZZER_Pin GPIO_PIN_8
#define BUZZER_GPIO_Port GPIOF
#define M3_A_Pin GPIO_PIN_0
#define M3_A_GPIO_Port GPIOA
#define M3_B_Pin GPIO_PIN_1
#define M3_B_GPIO_Port GPIOA
#define M_4IN2_Pin GPIO_PIN_4
#define M_4IN2_GPIO_Port GPIOA
#define M2_A_Pin GPIO_PIN_5
#define M2_A_GPIO_Port GPIOA
#define M_4IN1_Pin GPIO_PIN_6
#define M_4IN1_GPIO_Port GPIOA
#define M_3IN2_Pin GPIO_PIN_7
#define M_3IN2_GPIO_Port GPIOA
#define M_3IN1_Pin GPIO_PIN_4
#define M_3IN1_GPIO_Port GPIOC
#define M_1IN1_Pin GPIO_PIN_0
#define M_1IN1_GPIO_Port GPIOB
#define M_1IN2_Pin GPIO_PIN_1
#define M_1IN2_GPIO_Port GPIOB
#define M_2IN2_Pin GPIO_PIN_14
#define M_2IN2_GPIO_Port GPIOB
#define M_2IN1_Pin GPIO_PIN_6
#define M_2IN1_GPIO_Port GPIOG
#define LED_R_Pin GPIO_PIN_7
#define LED_R_GPIO_Port GPIOG
#define M4_A_Pin GPIO_PIN_6
#define M4_A_GPIO_Port GPIOC
#define M4_B_Pin GPIO_PIN_7
#define M4_B_GPIO_Port GPIOC
#define PWM_1_Pin GPIO_PIN_8
#define PWM_1_GPIO_Port GPIOA
#define PWM_2_Pin GPIO_PIN_9
#define PWM_2_GPIO_Port GPIOA
#define PWM_3_Pin GPIO_PIN_10
#define PWM_3_GPIO_Port GPIOA
#define PWM_4_Pin GPIO_PIN_11
#define PWM_4_GPIO_Port GPIOA
#define LED_L_Pin GPIO_PIN_12
#define LED_L_GPIO_Port GPIOA
#define M2_B_Pin GPIO_PIN_3
#define M2_B_GPIO_Port GPIOB
#define M1_A_Pin GPIO_PIN_4
#define M1_A_GPIO_Port GPIOB
#define M1_B_Pin GPIO_PIN_5
#define M1_B_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
