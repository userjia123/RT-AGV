/*
*********************************************************************************************************
*
*	模块名称 : 外置模块
*	文件名称 : ExternalModules.c
*	版    本 : V1.1
*	说    明 :车灯,蜂鸣器
*
*  
*********************************************************************************************************
*/


#include "ExternalModules.h"


/*
*********************************************************************************************************
*	函 数 名: LED_L_ON_OFF
*	功能说明: 设置左车灯的亮灭
*	形    参: 1代表亮,0代表灭
*	返 回 值: 无
*********************************************************************************************************
*/

void LED_L_ON_OFF(uint8_t ON_OFF){
	switch(ON_OFF){
		case 1:{
			HAL_GPIO_WritePin(LED_L_GPIO_Port,LED_L_Pin,GPIO_PIN_SET);
			break;
		}
		case 0:{
			HAL_GPIO_WritePin(LED_L_GPIO_Port,LED_L_Pin,GPIO_PIN_RESET);
			break;
		}
	}
}


/*
*********************************************************************************************************
*	函 数 名: LED_R_ON_OFF
*	功能说明: 设置左车灯的亮灭
*	形    参: 1代表亮,0代表灭
*	返 回 值: 无
*********************************************************************************************************
*/

void LED_R_ON_OFF(uint8_t ON_OFF){
	switch(ON_OFF){
		case 1:{
			HAL_GPIO_WritePin(LED_R_GPIO_Port,LED_R_Pin,GPIO_PIN_SET);
			break;
		}
		case 0:{
			HAL_GPIO_WritePin(LED_R_GPIO_Port,LED_R_Pin,GPIO_PIN_RESET);
			break;
		}
	}
}

/*
*********************************************************************************************************
*	函 数 名: BUZZER_ON_OFF
*	功能说明: 设置蜂鸣器鸣叫
*	形    参: 1:叫;0:不叫
*	返 回 值: 无
*********************************************************************************************************
*/

void BUZZER_ON_OFF(int ON_OFF){
	switch (ON_OFF){
		case 1:
			HAL_GPIO_WritePin(BUZZER_GPIO_Port,BUZZER_Pin,GPIO_PIN_RESET);
			break;
		case 0:
			HAL_GPIO_WritePin(BUZZER_GPIO_Port,BUZZER_Pin,GPIO_PIN_SET);
			break;
		default:{
			HAL_GPIO_WritePin(BUZZER_GPIO_Port,BUZZER_Pin,GPIO_PIN_RESET);
			HAL_Delay(10);
			
			HAL_GPIO_WritePin(BUZZER_GPIO_Port,BUZZER_Pin,GPIO_PIN_SET);
			HAL_Delay(10);
			
			HAL_GPIO_WritePin(BUZZER_GPIO_Port,BUZZER_Pin,GPIO_PIN_RESET);
			HAL_Delay(10);
			
			HAL_GPIO_WritePin(BUZZER_GPIO_Port,BUZZER_Pin,GPIO_PIN_SET);
		}
		
	}
}


