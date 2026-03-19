#include "callback.h"

/*
*********************************************************************************************************
*	函 数 名: HAL_TIM_PeriodElapsedCallback
*	功能说明: 定时中断中断回调函数  TIM4--TMT框架时钟信号(1ms)    TIM4--Pid执行周期(20ms)
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/

volatile uint64_t My_Tick = 0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim->Instance == TIM6){
		tmt.tick(); 
		My_Tick++;
	}
}