/*
*********************************************************************************************************
*
*	模块名称 : 电机控制
*	文件名称 : Motor.c
*	版    本 : V1.1
*	说    明 :小车运动函数,占空比范围为 0-999
*
*  
*********************************************************************************************************
*/

#include "Motor.h"
#include <stdio.h>
motor Motor_1 = {0},Motor_2 = {0},Motor_3 ={0},Motor_4 = {0};

void output_pwm(motor* Motor,int16_t pwm){
	if(pwm <0){
		pwm = 0;
	}
	if(pwm >1000){
		pwm = 1000;
	}
	Motor->OUT_PWM = pwm;
}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Forward
*	功能说明: 电机1正转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor1_Forward(void)
{
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port,M_1IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Forward
*	功能说明: 电机1停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor1_stop(void)
{
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port,M_1IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Forward
*	功能说明: 电机1反转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor1_Backward(void)
{
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_SET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor2_Forward
*	功能说明: 电机B正转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor2_Forward(void)
{
	HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port,M_2IN2_Pin, GPIO_PIN_SET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Forward
*	功能说明: 电机2停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor2_stop(void)
{
	HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port,M_2IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor2_Backward
*	功能说明: 电机2反转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor2_Backward(void)
{
	HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_RESET);
}
	/*
*********************************************************************************************************
*	函 数 名: Motor3_Forward
*	功能说明: 电机3正转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/

void Motor3_Forward(void)
{
	HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_SET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Forward
*	功能说明: 电机3停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor3_stop(void)
{
	HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port,M_3IN2_Pin, GPIO_PIN_RESET);

}

	/*
*********************************************************************************************************
*	函 数 名: Motor3_Backward
*	功能说明: 电机3反转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor3_Backward(void)
{
	HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_RESET);

}
	/*
*********************************************************************************************************
*	函 数 名: Motor4_Forward
*	功能说明: 电机4正转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor4_Forward(void)
{
	HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Forward
*	功能说明: 电机4停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor4_stop(void)
{
	HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port,M_4IN2_Pin, GPIO_PIN_RESET);

}

	/*
*********************************************************************************************************
*	函 数 名: Motor4_Backward
*	功能说明: 电机4反转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor4_Backward(void)
{
	HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_SET);

}

	/*
*********************************************************************************************************
*	函 数 名: Motor_Actuators
*	功能说明: 电机驱动执行器
*	形    参: 电机结构体指针
*	返 回 值: 无
*********************************************************************************************************
*/
/*
*********************************************************************************************************
*	函 数 名: Motor_advance
*	功能说明: 控制4个轮子的前进(700)
*	形    参: 无
*	返 回 值: 无         
*********************************************************************************************************
*/
  //76 152 228 304 380 456 - 533 609 685  761 837
 void Motor_advance(void){
    // 所有轮子都向前
	 Motor_1.Target_speed = 24;
	 Motor_2.Target_speed = 80;
	 Motor_3.Target_speed = 120;
	 Motor_4.Target_speed = 120;

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
	 Motor_1.direction = -1;
	 Motor_2.direction = -1;
	 Motor_3.direction = -1;
	 Motor_4.direction = -1;
	 
   
}
 
 
 /*
*********************************************************************************************************
*	函 数 名: Motor_q
*	功能说明: 控制4个轮子的后退(500)
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 
 void Motor_Backoff(void){
    // 所有轮子都向后
	 Motor_1.Target_speed = 300;
	 Motor_2.Target_speed = 300;
	 Motor_3.Target_speed = 300;
	 Motor_4.Target_speed = 300;

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
    HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_RESET);
}
 
 
 
 
 /*
*********************************************************************************************************
*	函 数 名: Mptor_reght
*	功能说明: 差速左转 Motor_seep(300, 200, 300, 200);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_left_turn(void){
	 
	
    // 左侧轮子速度降低，右侧轮子速度保持较高
     Motor_1.Target_speed = 300;
	 Motor_2.Target_speed = 200;
	 Motor_3.Target_speed = 300;
	 Motor_4.Target_speed = 200;
	 
    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
    // 这里假设所有轮子向前时为正转
    HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_RESET);
}
 
 
 /*
*********************************************************************************************************
*	函 数 名: Motor_right_turn
*	功能说明: 差速右转 Motor_seep(200, 300, 200, 300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_right_turn(void){
	 
     Motor_1.Target_speed = 200;
	 Motor_2.Target_speed = 300;
	 Motor_3.Target_speed = 200;
	 Motor_4.Target_speed = 300;
    
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_SET);
	 
    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_SET);
	 
  
	 
}
	 
/*
*********************************************************************************************************
*	函 数 名: Mptor_reght
*	功能说明: 差速左平移 Motor_seep(300, 300, 300, 300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_left_translate(void){
	 
	 
	 Motor_1.Target_speed = 300;
	 Motor_2.Target_speed = 200;
	 Motor_3.Target_speed = 300;
	 Motor_4.Target_speed = 200;
   
    HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_RESET);
}

 /*
*********************************************************************************************************
*	函 数 名: Motor_right_turn
*	功能说明: 差速右平移 Motor_seep(300, 300, 300, 300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_right_translate(void){
     Motor_1.Target_speed = 300;
	 Motor_2.Target_speed = 200;
	 Motor_3.Target_speed = 300;
	 Motor_4.Target_speed = 200;
	 
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*	函 数 名: Motor_Top_left
*	功能说明: 差速左上平移  motor_compare(500,300,500,300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Top_left(void){

     Motor_1.Target_speed = 0;
	 Motor_2.Target_speed = 300;
	 Motor_3.Target_speed = 0;
	 Motor_4.Target_speed = 300;
	 
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*	函 数 名: Motor_Bottom_left
*	功能说明: 差速左下平移  motor_compare(500,300,500,300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Bottom_left(void){
     Motor_1.Target_speed = 300;
	 Motor_2.Target_speed = 0;
	 Motor_3.Target_speed = 300;
	 Motor_4.Target_speed = 0;
	 
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*	函 数 名: Motor_Top_right
*	功能说明: 差速右上平移  motor_compare(500,300,500,300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Top_right(void){
 
     Motor_1.Target_speed = 300;
	 Motor_2.Target_speed = 0;
	 Motor_3.Target_speed = 300;
	 Motor_4.Target_speed = 0;
	 
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port,M_3IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port, M_3IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port,M_4IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_RESET);
}
 

/*
*********************************************************************************************************
*	函 数 名: Motor_Bottom_right
*	功能说明: 差速右下平移  motor_compare(500,300,500,300);
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Bottom_right(void){
    
     Motor_1.Target_speed = 0;
	 Motor_2.Target_speed = 300;
	 Motor_3.Target_speed = 0;
	 Motor_4.Target_speed = 300;
	 
	HAL_GPIO_WritePin(M_1IN1_GPIO_Port, M_1IN1_Pin, GPIO_PIN_RESET); // 正转
    HAL_GPIO_WritePin(M_1IN2_GPIO_Port, M_1IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_2IN1_GPIO_Port, M_2IN1_Pin, GPIO_PIN_RESET); // 反转
    HAL_GPIO_WritePin(M_2IN2_GPIO_Port, M_2IN2_Pin, GPIO_PIN_SET);

    HAL_GPIO_WritePin(M_3IN1_GPIO_Port, M_3IN1_Pin, GPIO_PIN_SET); // 正转
    HAL_GPIO_WritePin(M_3IN2_GPIO_Port,M_3IN2_Pin, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(M_4IN1_GPIO_Port, M_4IN1_Pin, GPIO_PIN_SET); // 反转
    HAL_GPIO_WritePin(M_4IN2_GPIO_Port, M_4IN2_Pin, GPIO_PIN_RESET);
}



void Motor_Actuators(motor* Motor){
	
	if(Motor == &Motor_1){
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,Motor->OUT_PWM);
		if(Motor->direction == 1){
			Motor1_Forward();
		}
		if(Motor->direction == 0){
			Motor1_stop();
		}
		
		if(Motor->direction == -1){
			Motor1_Backward();
		}
	}
	if(Motor == &Motor_2){
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,Motor->OUT_PWM);
		if(Motor->direction == 1){
			Motor2_Forward();
		}
		if(Motor->direction == 0){
			Motor2_stop();
		}
		if(Motor->direction == -1){
			Motor2_Backward();
		}
	}
	if(Motor == &Motor_3){
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,Motor->OUT_PWM);
		if(Motor->direction == 1){
			Motor3_Forward();
		}
		
		if(Motor->direction == 0){
			Motor3_stop();
		}
		
		if(Motor->direction == -1){
			Motor3_Backward();
		}
	}
	if(Motor == &Motor_4){
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,Motor->OUT_PWM);
		if(Motor->direction == 1){
			Motor4_Forward();
		}
		
		if(Motor->direction == 0){
			Motor4_stop();
		}
		
		if(Motor->direction == -1){
			Motor4_Backward();
		}
	}
}


