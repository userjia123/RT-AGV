/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-13     print       the first version
 */

#include "pwm.h"
#include "pid.h"
#include "encoder.h"

// 这种局部文件的全局变量建议用static静态变量来加以限制
static struct rt_device_pwm* pwm_dev;

rt_int32_t motor_v[4];

rt_uint32_t period = 55560;  // 周期，单位为纳秒
rt_uint32_t pulse = 0;       // 初始脉冲宽度



// 设置占空比
// 这四个函数完全可以整合成一个

void set_pulse_motor(uint8_t id, rt_uint32_t pulse)
{
    rt_err_t temp = rt_pwm_set(pwm_dev,id,period,pulse);

    if (temp != RT_EOK) {
        rt_kprintf("Failed to set PWM parameters for channel %d\n", pulse);
    }
}

void set_pulse_motor_pid(uint8_t id, rt_uint32_t motor_v)
{
    pid* temp_pid;
    switch(id){
    case 1:{
            temp_pid = pid_motor_1;
            break;
        }
    case 2:{
                temp_pid = pid_motor_2;
                break;
            }
    case 3:{
                temp_pid = pid_motor_3;
                break;
            }
    case 4:{
                temp_pid = pid_motor_4;
                break;
            }
    default:
        rt_kprintf("id eer");
    }
   pid_pwm(temp_pid, abs(seep[id]), motor_v);
   rt_err_t temp = rt_pwm_set(pwm_dev,id,period,temp_pid->pwm);

    if (temp != RT_EOK) {
        rt_kprintf("Failed to set PWM parameters for channel %d\n", pulse);
    }
}

// 初始化电机
void motor_init(void)
{
    rt_pin_mode(motor1_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor1_2, PIN_MODE_OUTPUT);
    rt_pin_mode(motor2_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor2_2, PIN_MODE_OUTPUT);
    rt_pin_mode(motor3_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor3_2, PIN_MODE_OUTPUT);
    rt_pin_mode(motor4_1, PIN_MODE_OUTPUT);
    rt_pin_mode(motor4_2, PIN_MODE_OUTPUT);
}

// 控制电机前进
void Motor_advance(void )
{
//    set_pulse_motor_pid(1,v[0]);
//    set_pulse_motor_pid(2,v[0]);
//    set_pulse_motor_pid(3,v[0]);
//    set_pulse_motor_pid(4,v[0]);


    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
    rt_pin_write(motor1_1, 0); // 正转
    rt_pin_write(motor1_2, 1);

    rt_pin_write(motor2_1, 1); // 正转
    rt_pin_write(motor2_2, 0);

    rt_pin_write(motor3_1, 1); // 正转
    rt_pin_write(motor3_2, 0);

    rt_pin_write(motor4_1, 0); // 正转
    rt_pin_write(motor4_2, 1);
}

// 控制电机后退
void Motor_backward(void)
{

//    set_pulse_motor(1,20000);
//    set_pulse_motor(2,20000);
//    set_pulse_motor(3,20000);
//    set_pulse_motor(4,20000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 1); // 正转
       rt_pin_write(motor1_2, 0);

       rt_pin_write(motor2_1, 0); // 正转
       rt_pin_write(motor2_2, 1);

       rt_pin_write(motor3_1, 0); // 正转
       rt_pin_write(motor3_2, 1);

       rt_pin_write(motor4_1, 1); // 正转
       rt_pin_write(motor4_2, 0);
}

// 控制电机左转
void Motor_left_turn(void)
{

//    set_pulse_motor(1,20000);
//    set_pulse_motor(2,10000);
//    set_pulse_motor(3,20000);
//    set_pulse_motor(4,10000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 1); // 反转
       rt_pin_write(motor1_2, 0);

       rt_pin_write(motor2_1, 1); // 正转
       rt_pin_write(motor2_2, 0);

       rt_pin_write(motor3_1, 1); // 正转
       rt_pin_write(motor3_2, 0);

       rt_pin_write(motor4_1, 1); // 反转
       rt_pin_write(motor4_2, 0);
}

// 控制电机右转
void Motor_right_turn(void)
{

//    set_pulse_motor(1,10000);
//    set_pulse_motor(2,20000);
//    set_pulse_motor(3,10000);
//    set_pulse_motor(4,20000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 0); // 正转
       rt_pin_write(motor1_2, 1);

       rt_pin_write(motor2_1, 0); // 反转
       rt_pin_write(motor2_2, 1);

       rt_pin_write(motor3_1, 0); // 反转
       rt_pin_write(motor3_2, 1);

       rt_pin_write(motor4_1, 0); // 正转
       rt_pin_write(motor4_2, 1);
}

// 控制电机左平移
void Motor_left_translate(void)
{

//    set_pulse_motor(1,20000);
//    set_pulse_motor(2,10000);
//    set_pulse_motor(3,20000);
//    set_pulse_motor(4,10000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 0); // 正转
       rt_pin_write(motor1_2, 1);

       rt_pin_write(motor2_1, 0); // 反转
       rt_pin_write(motor2_2, 1);

       rt_pin_write(motor3_1, 1); // 反转
       rt_pin_write(motor3_2, 0);

       rt_pin_write(motor4_1, 1); // 正转
       rt_pin_write(motor4_2, 0);
}

// 控制电机右平移
void Motor_right_translate(void)
{

//    set_pulse_motor(1,20000);
//    set_pulse_motor(2,10000);
//    set_pulse_motor(3,20000);
//    set_pulse_motor(4,10000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 1); // 正转
       rt_pin_write(motor1_2, 0);

       rt_pin_write(motor2_1, 1); // 反转
       rt_pin_write(motor2_2, 0);

       rt_pin_write(motor3_1, 0); // 反转
       rt_pin_write(motor3_2, 1);

       rt_pin_write(motor4_1, 0); // 正转
       rt_pin_write(motor4_2, 1);
}

// 控制电机左上平移
void Motor_Top_left(void)
{

//    set_pulse_motor(1,0);
//    set_pulse_motor(2,20000);
//    set_pulse_motor(3,0);
//    set_pulse_motor(4,20000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 1); // 正转
       rt_pin_write(motor1_2, 0);

       rt_pin_write(motor2_1, 1); // 反转
       rt_pin_write(motor2_2, 0);

       rt_pin_write(motor3_1, 0); // 反转
       rt_pin_write(motor3_2, 1);

       rt_pin_write(motor4_1, 0); // 正转
       rt_pin_write(motor4_2, 1);
}

// 控制电机左下平移
void Motor_Bottom_left(void)
{

//    set_pulse_motor(1,20000);
//    set_pulse_motor(2,0);
//    set_pulse_motor(3,20000);
//    set_pulse_motor(4,0);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 1); // 正转
       rt_pin_write(motor1_2, 0);

       rt_pin_write(motor2_1, 1); // 反转
       rt_pin_write(motor2_2, 0);

       rt_pin_write(motor3_1, 0); // 反转
       rt_pin_write(motor3_2, 1);

       rt_pin_write(motor4_1, 0); // 正转
       rt_pin_write(motor4_2, 1);
}

// 控制电机右上平移
void Motor_Top_right(void)
{

//    set_pulse_motor(1,20000);
//    set_pulse_motor(2,0);
//    set_pulse_motor(3,20000);
//    set_pulse_motor(4,0);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 0); // 正转
       rt_pin_write(motor1_2, 1);

       rt_pin_write(motor2_1, 0); // 反转
       rt_pin_write(motor2_2, 1);

       rt_pin_write(motor3_1, 1); // 反转
       rt_pin_write(motor3_2, 0);

       rt_pin_write(motor4_1, 1); // 正转
       rt_pin_write(motor4_2, 0);
}

// 控制电机右下平移
void Motor_Bottom_right(void)
{

//    set_pulse_motor(1,0);
//    set_pulse_motor(2,20000);
//    set_pulse_motor(3,0);
//    set_pulse_motor(4,20000);

    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
       rt_pin_write(motor1_1, 0); // 正转
       rt_pin_write(motor1_2, 1);

       rt_pin_write(motor2_1, 0); // 反转
       rt_pin_write(motor2_2, 1);

       rt_pin_write(motor3_1, 1); // 反转
       rt_pin_write(motor3_2, 0);

       rt_pin_write(motor4_1, 1); // 正转
       rt_pin_write(motor4_2, 0);
}



// 控制电机停止
void Motor_stop(void)
{
    // 设置电机方向，假设1IN1和1IN2是成对控制一个电机的方向
    rt_pin_write(motor1_1, 0); // 停止
    rt_pin_write(motor1_2, 0);

    rt_pin_write(motor2_1, 0); // 停止
    rt_pin_write(motor2_2, 0);

    rt_pin_write(motor3_1, 0); // 停止
    rt_pin_write(motor3_2, 0);

    rt_pin_write(motor4_1, 0); // 停止
    rt_pin_write(motor4_2, 0);
}

int pwm_entery_init(void)
{
    // 初始化电机
    motor_init();

    // 查找设备
    pwm_dev = (struct rt_device_pwm*)rt_device_find(PWM_DEV);
    if(pwm_dev == RT_NULL){
        rt_kprintf("PWM device not found\n");
        return -1;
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

    // 控制电机前进
//    Motor_advance();

    return 0;
}





