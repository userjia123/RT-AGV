/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-05-30     print       the first version
 */

#include "pwm.h"

struct rt_device_pwm *pwm_dev;      /* PWM设备句柄 */

rt_uint32_t period = 999;  // 周期，单位为纳秒
rt_uint32_t pulse = 0;       // 初始脉冲宽度

void set_pwm_enable(void){
    /* 查找设备 */
        pwm_dev = (struct rt_device_pwm *)rt_device_find(PWM_DEV);
    if (pwm_dev == RT_NULL)
       {
           rt_kprintf("pwm sample run failed! can't find %s device!\n", PWM_DEV);
           return RT_ERROR;
       }
    /* 设置PWM周期和脉冲宽度默认值 */
        rt_pwm_set(pwm_dev, PWM_DEV_CH1, period, pulse);
        rt_pwm_set(pwm_dev, PWM_DEV_CH2, period, pulse);
        rt_pwm_set(pwm_dev, PWM_DEV_CH3, period, pulse);
        rt_pwm_set(pwm_dev, PWM_DEV_CH4, period, pulse);

    /* 使能设备 */
       rt_pwm_enable(pwm_dev, PWM_DEV_CH1);
       rt_pwm_enable(pwm_dev, PWM_DEV_CH2);
       rt_pwm_enable(pwm_dev, PWM_DEV_CH3);
       rt_pwm_enable(pwm_dev, PWM_DEV_CH4);
}




/*
*********************************************************************************************************
*   函 数 名: App_PWM_Set_M1
*   功能说明: pwm占空比输出控制
*   形    参: Duty   Duty:-100 - 100;
*   返 回 值: 无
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

    rt_pwm_set(pwm_dev, PWM_DEV_CH1, period, _CCR);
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

    rt_pwm_set(pwm_dev, PWM_DEV_CH2, period, _CCR);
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

    rt_pwm_set(pwm_dev, PWM_DEV_CH3, period, _CCR);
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

    rt_pwm_set(pwm_dev, PWM_DEV_CH4, period, _CCR);
}




