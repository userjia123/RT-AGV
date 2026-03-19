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

/* PWM */
#define PWM_DEV "pwm1"
#define PWM_DEV_CH1 1
#define PWM_DEV_CH2 2
#define PWM_DEV_CH3 3
#define PWM_DEV_CH4 4

static struct rt_device_pwm *pwm_dev;      /* PWM设备句柄 */

rt_uint32_t period = 9999;  // 周期，单位为纳秒
rt_uint32_t pulse = 0;       // 初始脉冲宽度

void set_pwm_enable(void){
    /* 查找设备 */
        pwm_dev = (struct rt_device_pwm *)rt_device_find(PWM_DEV);
    if (pwm_dev == RT_NULL)
       {
           rt_kprintf("pwm sample run failed! can't find %s device!\n", PWM_DEV);
           return RT_ERROR;
       }
    // 设置初始参数
      if (rt_pwm_set(pwm_dev, PWM_DEV_CH1, period, pulse) != RT_EOK ||
          rt_pwm_set(pwm_dev, PWM_DEV_CH2, period, pulse) != RT_EOK ||
          rt_pwm_set(pwm_dev, PWM_DEV_CH3, period, pulse) != RT_EOK ||
          rt_pwm_set(pwm_dev, PWM_DEV_CH4, period, pulse) != RT_EOK) {
          rt_kprintf("Failed to set initial PWM parameters\n");
          return -1;
      }

      // 启动设备
      if (rt_pwm_enable(pwm_dev, PWM_DEV_CH1) != RT_EOK ||
          rt_pwm_enable(pwm_dev, PWM_DEV_CH2) != RT_EOK ||
          rt_pwm_enable(pwm_dev, PWM_DEV_CH3) != RT_EOK ||
          rt_pwm_enable(pwm_dev, PWM_DEV_CH4) != RT_EOK) {
          rt_kprintf("Failed to enable PWM\n");
          return -1;
      }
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

    uint16_t _CCR = Duty /100.0f*9999;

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

    uint16_t _CCR = Duty /100.0f*9999;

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

    uint16_t _CCR = Duty /100.0f*9999;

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

    uint16_t _CCR = Duty /100.0f*9999;

    rt_pwm_set(pwm_dev, PWM_DEV_CH4, period, _CCR);
}




