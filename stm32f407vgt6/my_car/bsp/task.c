#include "task.h"

/*
*********************************************************************************************************
*	函 数 名: TMT_led
*	功能说明: 控制Led闪烁任务
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void TMT_led(void){
	HAL_GPIO_TogglePin(LED_R_GPIO_Port,LED_R_Pin);
	HAL_GPIO_TogglePin(LED_L_GPIO_Port,LED_L_Pin);
//	  HAL_GPIO_TogglePin(LED_M_GPIO_Port,LED_M_Pin);
//	   HAL_GPIO_TogglePin(LED_S_GPIO_Port,LED_S_Pin);
}

/*
*********************************************************************************************************
*	函 数 名: TMT_PWM_Demo2
*	功能说明: 运动解算运动控制测试   依赖set_motion_state函数
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
uint16_t cout_TMT_PWM = 0;
//麦轮运动解算测试(开环)
void TMT_PWM_Demo2(void){
	App_PWM_KEY(1);
	cout_TMT_PWM++;
	switch(cout_TMT_PWM){
		case 1:{
			move_forward();
			break;
		}
		
		case 2:{
			move_right();
			break;
		}
		
		case 3:{
			move_backward();
			break;
		}
		
		case 4:{
			move_left();
			break;
		}
		
		case 5:{
			rotate_cw();
			break;
		}
		
		case 6:{
			rotate_ccw();
			break;
		}
		
		case 7:{
			diagonal_forward_left();
			break;
		}
		
		case 8:{
			diagonal_forward_right();
			break;
		}
		
		case 9:{
			diagonal_forward_left();
			break;
		}
		
		case 10:{
			diagonal_forward_right();
			break;
		}
		
		case 11:{
			App_PWM_KEY(0);
			Motor_Stop();
			tmt.delete(TMT_PWM_Demo2);
			break;
		}
	}
	
	
}

extern float X , Y ,Z ;

void TMT_PWM_ROS(void){
	
	set_motion_state((int16_t)X*10,(int16_t)Y*10,(int16_t)Z*10);
	
}

