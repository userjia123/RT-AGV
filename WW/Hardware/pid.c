/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-27     print       the first version
 */
#include "pid.h"
#include "encoder.h"
#include <stdlib.h>
pid pid_motor1,pid_motor2,pid_motor3,pid_motor4;

pid *pid_motor_1 = &pid_motor1;
pid *pid_motor_2 = &pid_motor2;
pid *pid_motor_3 = &pid_motor3;
pid *pid_motor_4 = &pid_motor4;

void pid_init(void){
        pid_motor_1->P = 45;
        pid_motor_1->I = 0.18;  // 初始积分系数设为较小值
        pid_motor_1->D = 0.01;
        pid_motor_1->ek = 0.0;
        pid_motor_1->ek_1 = 0.0;
        pid_motor_1->integral = 0.0;
        pid_motor_1->pwm = 0.0;

        pid_motor_2->P = 45;
        pid_motor_2->I = 0.18;
        pid_motor_2->D = 0.01;
        pid_motor_2->ek = 0.0;
        pid_motor_2->ek_1 = 0.0;
        pid_motor_2->integral = 0.0;
        pid_motor_2->pwm = 0.0;

        pid_motor_3->P = 0;
        pid_motor_3->I = 0.0;
        pid_motor_3->D = 0;
        pid_motor_3->ek = 0.0;
        pid_motor_3->ek_1 = 0.0;
        pid_motor_3->integral = 0.0;
        pid_motor_3->pwm = 0.0;

        pid_motor_4->P = 0;
        pid_motor_4->I = 0.0;
        pid_motor_4->D = 0;
        pid_motor_4->ek = 0.0;
        pid_motor_4->ek_1 = 0.0;
        pid_motor_4->integral = 0.0;
        pid_motor_4->pwm = 0.0;
}
// 重置PID控制器状态
void pid_purge(pid* pid_motor) {
    pid_motor->integral = 0.0;
    pid_motor->ek = 0.0;
    pid_motor->ek_1 = 0.0;
    pid_motor->pwm = 0.0;
}

// 低通滤波器
float low_pass_filter(float input, float output, float alpha) {
    return alpha * input + (1.0 - alpha) * output;
}

void pid_pwm(pid* pid_motor,rt_int32_t Encoder,rt_int32_t Target){
        float pwm_temp;
        float error;
        static float filtered_encoder = 0.0;  // 用于存储滤波后的编码器值
        const float alpha = 0.2;  // 低通滤波器的alpha值

        if(Target == 0){
            pid_purge(pid_motor);
            return;
        }
        // 低通滤波器
        filtered_encoder = low_pass_filter(Encoder, filtered_encoder, alpha);
        // 计算当前偏差
        error = Target - filtered_encoder;

        // 更新积分项
           const float integral_deadband = 10.0;  // 设置积分死区
           if (fabs(error) > integral_deadband) {  // 只有在误差大于某个阈值时才累积积分项
               pid_motor->integral += error;
           } else {
               // 如果误差在死区内，可以考虑重置积分项
               // pid_motor->integral = 0.0;  // 可选：重置积分项
           }

        // 限制积分项的累积值
           if (pid_motor->integral > 55555) {
               pid_motor->integral = 55555;
           } else if (pid_motor->integral < -55555) {
               pid_motor->integral = -55555;
           }

        // 计算PWM值
        pwm_temp = pid_motor->P * error +
                   pid_motor->I * pid_motor->integral +
                   pid_motor->D * (error - pid_motor->ek_1);

        // 限制PWM值在0到55555之间
        if (pwm_temp > 55555) {
            pwm_temp = 55555;
        }
        if (pwm_temp < 0) {
            pwm_temp = 0;
        }

        // 更新PWM值
        pid_motor->pwm = pwm_temp;

        // 保存当前偏差
        pid_motor->ek_1 = error;
}

static int PID_PI(int argc, char *argv[])
{
    if(argc != 3){
        rt_kprintf("Usage: %s P I\n", argv[0]);
                return -RT_ERROR;
    }

//    // 打印输入参数
//       rt_kprintf("Input P: %s, I: %s\n", argv[1], argv[2]);

    // 将字符串转换为整数
        pid_motor_1->P= atoi(argv[1]);
        pid_motor_1->I = atof(argv[2]);

    // 打印出新的PID参数
        rt_kprintf("PID parameters set to: P=%d, I=%f\n", pid_motor_1->P, pid_motor_1->I);

    return 0;
}


void pid_entery(void* p){

    while(1){
        set_pulse_motor_pid(1,motor_v[0]);
        set_pulse_motor_pid(2,motor_v[1]);
        set_pulse_motor_pid(3,motor_v[2]);
        set_pulse_motor_pid(4,motor_v[3]);
        rt_thread_mdelay(1);
    }

}

void pid_entery_init(void){
    pid_init();
    rt_thread_startup(rt_thread_create("pid", pid_entery, NULL, 1024, 20, 10));

}

INIT_APP_EXPORT(pid_entery_init);
MSH_CMD_EXPORT(PID_PI, revise_pid);
