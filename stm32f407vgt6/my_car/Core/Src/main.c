/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Serial.h"
#include "tmt.h"
#include "OLED.h"
#include "task.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

//int fputc(int ch, FILE *f)
//{
//	while((USART1->SR&0x40)==0){
//		
//	}
//		USART1->DR = (uint8_t)ch;
//	//采用轮询方式发送一个字节的数据，没有发送成功就一直等待
//	return ch;
//}

//int fgetc(FILE *f)
////int fgetc(int ch, FILE *F)
//{
//	uint8_t ch;
//	HAL_UARTEx_ReceiveToIdle_DMA(&huart1 ,(uint8_t *)&ch,1 );
//	return ch;
//}

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */



/*
*********************************************************************************************************
*	函 数 名: HAL_UARTEx_RxEventCallback
*	功能说明: DMA空闲中断回调函数(只有再串口接收一次数据完成后产生空闲才会进入函数)  UART2--WiFi    UART7--蓝牙
*	形    参: Size:接收数据大小
*	返 回 值: 无
*********************************************************************************************************
*/
#define USART1_RX_BUFFER_SIZE 1024
uint16_t usart1_data_len;
uint8_t usart1_rx_buf[USART1_RX_BUFFER_SIZE];
float X = 0.0f, Y = 0.0f,Z = 0.0f;

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
	
    if (huart == &huart1) {
        // 获取帧长
        usart1_data_len = Size;
        sscanf((char*)usart1_rx_buf,"X%fY%fZ%f",&X,&Y,&Z);
		//HAL_UART_Transmit(&huart1,usart1_rx_buf,usart1_data_len,100);
		HAL_UART_Transmit(&huart4,usart1_rx_buf,usart1_data_len,100);
		USART1_DMA_printf("%.2f,%.2f,%.2f\r\n",X,Y,Z);
		set_motion_state((int16_t)X*10,(int16_t)Y*10,(int16_t)Z*10);
		//使dma从头存数据
		huart->hdmarx->Instance -> NDTR =  1024;
		//重新打开dma接收，ILDE中断
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1,usart1_rx_buf,1024);

    }
}




/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  MX_USART2_UART_Init();
  MX_TIM6_Init();
  MX_ADC1_Init();
  MX_TIM14_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  MX_UART4_Init();
  /* USER CODE BEGIN 2 */


	//清除定时器标志位
  __HAL_TIM_CLEAR_IT(&htim6,TIM_IT_UPDATE);
 
  
//开启定时器定时中断
  HAL_TIM_Base_Start_IT(&htim6);
  
/* ****************************** 软件初始化 ***************************************************************** */
	//TMT框架初始化
	tmt_init();
  
   //OLED初始化
	OLED_Init();

App_PWM_KEY(1);
/* ****************************** TMT任务 ***************************************************************** */

/*注册TMT任务*/
tmt.create(TMT_led,100);           //Led闪烁任务

//tmt.create(TMT_PWM_Demo2,1000); //小车麦轮运动学解算自检代码

//tmt.create(TMT_PWM_ROS,10);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, usart1_rx_buf, 1024);
  while (1)
  {		
	  tmt.run();
	  
	  
//	   OLED_ShowString(15,1,"hello",OLED_8X16);
//		OLED_Update();
//	  //printf("hello");
	  


//	  HAL_GPIO_TogglePin(LED_Usr_GPIO_Port,LED_Usr_Pin);
//	  HAL_Delay(100);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
