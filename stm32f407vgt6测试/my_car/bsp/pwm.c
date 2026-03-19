#include "pwm.h"

/*
*********************************************************************************************************
*	函 数 名: App_PWM_KEY
*	功能说明: pwm输出控制
*	形    参: key   1--开启pwm输出
*	返 回 值: 无
*********************************************************************************************************
*/

void App_PWM_KEY(uint8_t key){
	
	if(key == 1){
		HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);  //HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_ALL);
		HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
		HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
		HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_4);
	}
	else{
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_3);
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_4);
	}
	
}


/*
*********************************************************************************************************
*	函 数 名: App_PWM_Set_M1
*	功能说明: pwm占空比输出控制
*	形    参: Duty   Duty:-100 - 100;
*	返 回 值: 无
*********************************************************************************************************
*/

void App_PWM_Set_M1(float Duty){
	if(Duty >= 100){
		Duty = 100;
	}
	else if(Duty <= -100){
		Duty = -100;
	}
	float temp;
	if(Duty >= 0){
		temp = 1;
	}
	else{
		temp = -1;
	}
	
	Duty = fabsf(Duty);
	
	if(temp > 0){
		Motor1_Forward();
	}
	else{
		Motor1_Backward();
	}
	
	uint16_t _CCR = Duty /100.0f*999;
	
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,_CCR);
} 

void App_PWM_Set_M2(float Duty){
	
	if(Duty >= 100){
		Duty = 100;
	}
	else if(Duty <= -100){
		Duty = -100;
	}
	
	float temp;
	if(Duty >= 0){
		temp = 1;
	}
	else{
		temp = -1;
	}
	
	Duty = fabsf(Duty);
	
	if(temp > 0){
		Motor2_Forward();
	}
	else{
		Motor2_Backward();
	}
	
	uint16_t _CCR = Duty /100.0f*999;
	
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,_CCR);
} 

void App_PWM_Set_M3(float Duty){
	
	if(Duty >= 100){
		Duty = 100;
	}
	else if(Duty <= -100){
		Duty = -100;
	}
	
	float temp;
	if(Duty >= 0){
		temp = 1;
	}
	else{
		temp = -1;
	}
	
	Duty = fabsf(Duty);
	
	if(temp > 0){
		Motor3_Forward();
	}
	else{
		Motor3_Backward();
	}
	
	uint16_t _CCR = Duty /100.0f*999;
	
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,_CCR);
} 

void App_PWM_Set_M4(float Duty){
	
	if(Duty >= 100){
		Duty = 100;
	}
	else if(Duty <= -100){
		Duty = -100;
	}
	
	float temp;
	if(Duty >= 0){
		temp = 1;
	}
	else{
		temp = -1;
	}
	
	Duty = fabsf(Duty);
	
	if(temp > 0){
		Motor4_Forward();
	}
	else{
		Motor4_Backward();
	}
	
	uint16_t _CCR = Duty /100.0f*999;
	
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,_CCR);
} 

