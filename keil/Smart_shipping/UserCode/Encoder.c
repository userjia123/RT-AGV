#include "Encoder.h"
#include <math.h>
static int16_t Motor_Encoder_CNT[4];

motor_pid Motor_pid_1 = {0},Motor_pid_2 = {0},Motor_pid_3 = {0},Motor_pid_4 ={0};

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim == &htim4){
		Motor_Encoder_CNT[0] =-(int16_t)__HAL_TIM_GET_COUNTER(&htim3);
		Motor_Encoder_CNT[1] = (int16_t)__HAL_TIM_GET_COUNTER(&htim2);
		Motor_Encoder_CNT[2] = (int16_t)__HAL_TIM_GET_COUNTER(&htim5);
		Motor_Encoder_CNT[3] =-(int16_t)__HAL_TIM_GET_COUNTER(&htim8);
		
		Motor_1.Current_speed =Motor_Encoder_CNT[0];         //Motor_Encoder_CNT[0]*60 / 0.01 / 4 / 11 / 30
		Motor_2.Current_speed =(Motor_Encoder_CNT[1]/4) * 100 * 3.1416 * 80  / 330;
		Motor_3.Current_speed =(Motor_Encoder_CNT[2]/4) * 100 * 3.1416 * 80  / 330;
		Motor_4.Current_speed =(Motor_Encoder_CNT[3]/4) * 100 * 3.1416 * 80  / 330;
		
		Compute_PID(&Motor_1,&Motor_pid_1);
		Compute_PID(&Motor_2,&Motor_pid_2);
		Compute_PID(&Motor_3,&Motor_pid_3);
		Compute_PID(&Motor_4,&Motor_pid_4);
		// 清零计数器
        __HAL_TIM_SET_COUNTER(&htim3, 0);
        __HAL_TIM_SET_COUNTER(&htim2, 0);
        __HAL_TIM_SET_COUNTER(&htim5, 0);
        __HAL_TIM_SET_COUNTER(&htim8, 0);
		
	}
	
}

void Compute_PID_init(void){
	Motor_pid_1.K_P = 1.2;
	Motor_pid_1.K_I = 1.1;
	Motor_pid_1.K_D = 0.1;
	Motor_pid_1.error = 0;
	Motor_pid_1.last_error = 0;
	Motor_pid_1.integral = 0;
	Motor_pid_1.derivative = 0;
	Motor_pid_1.last_last_error = 0;
	Motor_pid_1.last_filtered_error = 0;
	
	Motor_pid_2.K_P = 2.242;
	Motor_pid_2.K_I = 0.143;
	Motor_pid_2.K_D = 0.01;
	Motor_pid_2.error = 0;
	Motor_pid_2.last_error = 0;
	Motor_pid_2.integral = 0;
	Motor_pid_2.derivative = 0;
	Motor_pid_2.last_last_error = 0;
	
	Motor_pid_3.K_P = 0.88;
	Motor_pid_3.K_I = 0.1;
	Motor_pid_3.K_D = 0;
	Motor_pid_3.error = 0;
	Motor_pid_3.last_error = 0;
	Motor_pid_3.integral = 0;
	Motor_pid_3.derivative = 0;
	Motor_pid_3.last_last_error = 0;
	
	Motor_pid_4.K_P = 0.88;
	Motor_pid_4.K_I = 0.1;
	Motor_pid_4.K_D = 0;
	Motor_pid_4.error = 0;
	Motor_pid_4.last_error = 0;
	Motor_pid_4.integral = 0;
	Motor_pid_4.derivative = 0;
	Motor_pid_4.last_last_error = 0;
	
}

////标准pid
//void Compute_PID(motor* Motor,motor_pid* Motor_pid){
//	//计算当前误差
//	Motor_pid->error = Motor->Target_speed - Motor->Current_speed;
//	
//	//计算积分项
//	Motor_pid->integral += Motor_pid->error;
//	
//	//计算微分误差
//	Motor_pid->derivative = Motor_pid->error - Motor_pid->last_error;
//	
//	//计算pwm输出
//	Motor->OUT_PWM = Motor_pid->K_P * Motor_pid->error + Motor_pid->K_I * Motor_pid->integral + Motor_pid->K_D * Motor_pid->derivative;
//	if(Motor->OUT_PWM > 1000){
//		Motor->OUT_PWM = 1000-1;
//	}
//	if(Motor->OUT_PWM < 0){
//		Motor->OUT_PWM = 0;
//	}
//	//更新误差
//	Motor_pid->last_error = Motor_pid->error;
//	
//}

//增量式pid

void Compute_PID(motor* Motor, motor_pid* Motor_pid) {
    // 计算当前误差
    float error = Motor->Target_speed - Motor->Current_speed;

    // 增量式PID输出计算
    float delta_output = Motor_pid->K_P * (error - Motor_pid->last_error) +
                        Motor_pid->K_I * error +
                        Motor_pid->K_D * (error - 2 * Motor_pid->last_error + Motor_pid->last_last_error);

	
	
    // 更新PWM输出（增量）
    Motor->OUT_PWM += delta_output;

    // 输出限幅
    if(Motor->OUT_PWM > 1000) {
        Motor->OUT_PWM = 999;
    }
    if(Motor->OUT_PWM < 0) {
        Motor->OUT_PWM = 0;
    }

    // 更新误差历史值
    Motor_pid->last_last_error = Motor_pid->last_error;
    Motor_pid->last_error = error;
}



//void Compute_PID(motor* Motor, motor_pid* Motor_pid) {
//    // 计算当前误差
//    float error = Motor->Target_speed - Motor->Current_speed;

//    // 应用低通滤波器
//    float filtered_error = 0.5f * error + (1.0f - 0.5f) * Motor_pid->last_filtered_error;

//	 if (filtered_error > 1) {
//			   // 增量式PID输出计算
//			float delta_output = Motor_pid->K_P * (filtered_error - Motor_pid->last_error) +
//								 Motor_pid->K_I * filtered_error +
//								 Motor_pid->K_D * (filtered_error - 2 * Motor_pid->last_error + Motor_pid->last_last_error);

//			// 更新PWM输出（增量）
//			Motor->OUT_PWM += delta_output;

//			// 输出限幅
//			if(Motor->OUT_PWM > 1000) {
//				Motor->OUT_PWM = 999;
//			} else if(Motor->OUT_PWM < 0) {
//				Motor->OUT_PWM = 0;
//			}

//			// 更新误差历史值
//			Motor_pid->last_last_error = Motor_pid->last_error;
//			Motor_pid->last_error = filtered_error;
//			Motor_pid->last_filtered_error = filtered_error; // 更新滤波后的误差
//    }
//	
//   
//}

