/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-11     print       the first version
 */

#include "Motor.h"
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

 /*
*********************************************************************************************************
*   函 数 名: motor1_Forwardrotation
*   功能说明: 电机初始化
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

#define motor1_1 GET_PIN(B,1)
#define motor1_2 GET_PIN(B,0)
#define motor2_1 GET_PIN(G,6)
#define motor2_2 GET_PIN(B,14)
#define motor3_1 GET_PIN(C,4)
#define motor3_2 GET_PIN(A,7)
#define motor4_1 GET_PIN(A,6)
#define motor4_2 GET_PIN(A,4)

static struct rt_device_pwm *motor_pwm;

void motor_init(void){
    int i = 0;
    rt_pin_mode(motor1_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor1_2, PIN_MODE_OUTPUT);
    rt_pin_mode(motor2_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor2_2, PIN_MODE_OUTPUT);
    rt_pin_mode(motor3_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor3_2, PIN_MODE_OUTPUT);
    rt_pin_mode(motor4_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor4_2, PIN_MODE_OUTPUT);
    motor_pwm = (struct rt_device_pwm *)rt_device_find("pwm1");
    for(i = 0;i < 4;++i)
    {
        rt_pwm_set(motor_pwm, 1 << i, 55555, 0);
        rt_pwm_enable(motor_pwm, 1 << i);
    }
}




 /*
*********************************************************************************************************
*   函 数 名: motor1_Forwardrotation
*   功能说明: 电机1正转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/



void motor1_Forwardrotation(void){
//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_RESET);
}

/*
*********************************************************************************************************
*   函 数 名: motor1_rollback
*   功能说明: 电机1反转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/


void motor1_rollback(void){
//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*   函 数 名: motor2_Forwardrotation
*   功能说明: 电机2正转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

void motor2_Forwardrotation(void){
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*   函 数 名: motor2_rollback
*   功能说明: 电机2反转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

void motor2_rollback(void){
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_RESET);
}


/*
*********************************************************************************************************
*   函 数 名: motor3_Forwardrotation
*   功能说明: 电机3正转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

void motor3_Forwardrotation(void){
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_SET);
}

/*
*********************************************************************************************************
*   函 数 名: motor3_rollback
*   功能说明: 电机3反转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

void motor3_rollback(void){
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_RESET);
}


/*
*********************************************************************************************************
*   函 数 名: motor4_Forwardrotation
*   功能说明: 电机4正转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

void motor4_Forwardrotation(void){
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_RESET);
}


/*
*********************************************************************************************************
*   函 数 名: motor4_rollback
*   功能说明: 电机4反转
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

void motor4_rollback(void){
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_SET);
}





void motor_compare(uint16_t motor_1,uint16_t motor_2,uint16_t motor_3,uint16_t motor_4){
//    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, motor_1);
//    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, motor_2);
//    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, motor_3);
//    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, motor_4);
    rt_pwm_set_phase(motor_pwm,1 << 0,motor_1*5.5555);
    rt_pwm_set_phase(motor_pwm,1 << 1,motor_2*5.5555);
    rt_pwm_set_phase(motor_pwm,1 << 2,motor_3*5.5555);
    rt_pwm_set_phase(motor_pwm,1 << 3,motor_4*5.5555);
}




 /*
*********************************************************************************************************
*   函 数 名: Motor_advance
*   功能说明: 控制4个轮子的前进(700)
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

 void Motor_advance(void){
    // 所有轮子都向前

    motor_compare(500,500,500,500);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_SET);
}


 /*
*********************************************************************************************************
*   函 数 名: Motor_q
*   功能说明: 控制4个轮子的后退(500)
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/

 void Motor_Backoff(void){
    // 所有轮子都向后
     motor_compare(500,500,500,500);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_RESET);
}




 /*
*********************************************************************************************************
*   函 数 名: Mptor_reght
*   功能说明: 差速左转 Motor_seep(300, 200, 300, 200);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_left_turn(void){


    // 左侧轮子速度降低，右侧轮子速度保持较高
        motor_compare(500,300,500,300);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
    // 这里假设所有轮子向前时为正转
//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_RESET);
}


 /*
*********************************************************************************************************
*   函 数 名: Motor_right_turn
*   功能说明: 差速右转 Motor_seep(200, 300, 200, 300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_right_turn(void){

    motor_compare(300,500,300,500);


//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_SET);



}

/*
*********************************************************************************************************
*   函 数 名: Mptor_reght
*   功能说明: 差速左平移 Motor_seep(300, 300, 300, 300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_left_translate(void){

    motor_compare(500,300,500,300);



//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_RESET);
}

 /*
*********************************************************************************************************
*   函 数 名: Motor_right_turn
*   功能说明: 差速右平移 Motor_seep(300, 300, 300, 300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_right_translate(void){
    motor_compare(500,300,500,300);

//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*   函 数 名: Motor_Top_left
*   功能说明: 差速左上平移  motor_compare(500,300,500,300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Top_left(void){
    motor_compare(0,500,0,500);

//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*   函 数 名: Motor_Bottom_left
*   功能说明: 差速左下平移  motor_compare(500,300,500,300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Bottom_left(void){
    motor_compare(500,0,500,0);

//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_SET);
}


/*
*********************************************************************************************************
*   函 数 名: Motor_Top_right
*   功能说明: 差速右上平移  motor_compare(500,300,500,300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Top_right(void){
    motor_compare(500,0,500,0);

//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_RESET);
}


/*
*********************************************************************************************************
*   函 数 名: Motor_Bottom_right
*   功能说明: 差速右下平移  motor_compare(500,300,500,300);
*   形    参: 无
*   返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Bottom_right(void){
    motor_compare(0,500,0,500);

//    HAL_GPIO_WritePin(_1IN1_GPIO_Port, _1IN1_Pin, GPIO_PIN_RESET); // 正转
//    HAL_GPIO_WritePin(_1IN2_GPIO_Port, _1IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_2IN1_GPIO_Port, _2IN1_Pin, GPIO_PIN_RESET); // 反转
//    HAL_GPIO_WritePin(_2IN2_GPIO_Port, _2IN2_Pin, GPIO_PIN_SET);
//
//    HAL_GPIO_WritePin(_3IN1_GPIO_Port, _3IN1_Pin, GPIO_PIN_SET); // 正转
//    HAL_GPIO_WritePin(_3IN2_GPIO_Port, _3IN2_Pin, GPIO_PIN_RESET);
//
//    HAL_GPIO_WritePin(_4IN1_GPIO_Port, _4IN1_Pin, GPIO_PIN_SET); // 反转
//    HAL_GPIO_WritePin(_4IN2_GPIO_Port, _4IN2_Pin, GPIO_PIN_RESET);
}



