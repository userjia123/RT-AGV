#ifndef __PWM_H
#define __PWM_H

#include "tim.h"
#include <math.h>
#include "motor.h"

void App_PWM_KEY(uint8_t key); //pwm输出控制   1--开启pwm输出,0--关闭pwm输出

void App_PWM_Set_M1(float Duty);  //电机1 pwm占空比输出控制   Duty   Duty:-100 - 100;
void App_PWM_Set_M2(float Duty);
void App_PWM_Set_M3(float Duty);
void App_PWM_Set_M4(float Duty);

#endif
