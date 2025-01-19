#ifndef __MOTOR_H
#define __MOTOR_H

#include "tim.h"




typedef struct{
	int16_t Target_speed;  //目标速度
	int16_t Current_speed; //当前速度
	int16_t OUT_PWM;       //输出pwm
	int8_t direction;      //方向
	
}motor;

extern motor Motor_1,Motor_2,Motor_3,Motor_4;

void output_pwm(motor* Motor,int16_t pwm);
void Motor_Actuators(motor* Motor);

void Motor_advance(void);

#endif
