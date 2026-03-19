#ifndef __ENCODER_H
#define __ENCODER_H

#include "Motor.h"

typedef struct{
	float K_P;
	float K_I;
	float K_D;
	float error; //当前误差
	float last_error; //上一次误差
	float last_last_error; //上上一次误差
	float integral; //积分项
	float derivative; //微分项
	float last_filtered_error;
}motor_pid;
extern motor_pid Motor_pid_1,Motor_pid_2,Motor_pid_3,Motor_pid_4;


void Compute_PID_init(void);
void Compute_PID(motor* Motor,motor_pid* Motor_pid);

#endif
