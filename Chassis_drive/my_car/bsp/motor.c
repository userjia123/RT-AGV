#include "motor.h"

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
	HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M1_IN2_GPIO_Port,M1_IN2_Pin, GPIO_PIN_SET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_stop
*	功能说明: 电机1停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor1_Stop(void)
{
	HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M1_IN2_GPIO_Port,M1_IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor1_Backward
*	功能说明: 电机1反转
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor1_Backward(void)
{
	HAL_GPIO_WritePin(M1_IN1_GPIO_Port, M1_IN1_Pin, GPIO_PIN_SET); 
    HAL_GPIO_WritePin(M1_IN2_GPIO_Port, M1_IN2_Pin, GPIO_PIN_RESET);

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
	HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_SET); 
    HAL_GPIO_WritePin(M2_IN2_GPIO_Port,M2_IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor2_stop
*	功能说明: 电机2停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor2_Stop(void)
{
	HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M2_IN2_GPIO_Port,M2_IN2_Pin, GPIO_PIN_RESET);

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
	HAL_GPIO_WritePin(M2_IN1_GPIO_Port, M2_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M2_IN2_GPIO_Port, M2_IN2_Pin, GPIO_PIN_SET);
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
	HAL_GPIO_WritePin(M3_IN1_GPIO_Port, M3_IN1_Pin, GPIO_PIN_SET); 
    HAL_GPIO_WritePin(M3_IN2_GPIO_Port, M3_IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor3_stop
*	功能说明: 电机3停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor3_Stop(void)
{
	HAL_GPIO_WritePin(M3_IN1_GPIO_Port, M3_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M3_IN2_GPIO_Port,M3_IN2_Pin, GPIO_PIN_RESET);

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
	HAL_GPIO_WritePin(M3_IN1_GPIO_Port, M3_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M3_IN2_GPIO_Port, M3_IN2_Pin, GPIO_PIN_SET);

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
	HAL_GPIO_WritePin(M4_IN1_GPIO_Port, M4_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M4_IN2_GPIO_Port, M4_IN2_Pin, GPIO_PIN_SET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor4_stop
*	功能说明: 电机4停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
void Motor4_Stop(void)
{
	HAL_GPIO_WritePin(M4_IN1_GPIO_Port, M4_IN1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(M4_IN2_GPIO_Port,M4_IN2_Pin, GPIO_PIN_RESET);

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
	HAL_GPIO_WritePin(M4_IN1_GPIO_Port, M4_IN1_Pin, GPIO_PIN_SET); 
    HAL_GPIO_WritePin(M4_IN2_GPIO_Port, M4_IN2_Pin, GPIO_PIN_RESET);

}

/*
*********************************************************************************************************
*	函 数 名: Motor_Advance
*	功能说明: 这个函数负责调用底层硬件接口或逻辑，以使电机或机器人向前移动。
*	形    参: 无
*	返 回 值: 无         
*********************************************************************************************************
*/
 
 void Motor_Advance(void){
    // 所有轮子都向前
	 App_PWM_Set_M1(100);
	 App_PWM_Set_M2(100);
	 App_PWM_Set_M3(100);
	 App_PWM_Set_M4(100);
}

/*
*********************************************************************************************************
*	函 数 名: Motor_Backoff
*	功能说明: 此函数实现电机或机器人的反向移动功能。
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 
 void Motor_Backoff(void){
    // 所有轮子都向后
	 App_PWM_Set_M1(-40);
	 App_PWM_Set_M2(-40);
	 App_PWM_Set_M3(-40);
	 App_PWM_Set_M4(-40);
 }

/*
*********************************************************************************************************
*	函 数 名: Motor_Left_Translate
*	功能说明: 差速左平移 
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Left_Translate(void){
	 App_PWM_Set_M1(-40);
	 App_PWM_Set_M2(40);
	 App_PWM_Set_M3(-40);
	 App_PWM_Set_M4(40);
}
 
/*
*********************************************************************************************************
*	函 数 名: Motor_Left_Translate
*	功能说明: 差速右平移 
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Right_Translate(void){
	 App_PWM_Set_M1(40);
	 App_PWM_Set_M2(-40);
	 App_PWM_Set_M3(40);
	 App_PWM_Set_M4(-40);
}

/*
*********************************************************************************************************
*	函 数 名: Motor_Stop
*	功能说明: 停止
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
 void Motor_Stop(void){
	 Motor1_Stop();
	 Motor2_Stop();
	 Motor3_Stop();
	 Motor4_Stop();
	 
     App_PWM_Set_M1(0);
	 App_PWM_Set_M2(0);
	 App_PWM_Set_M3(0);    
	 App_PWM_Set_M4(0);
}


// ========================
// 配置参数
// ========================
// 轮子布局定义（需与实际机械布局匹配）：
// MotorA: 前左轮 | MotorB: 前右轮 | MotorC: 后右轮 | MotorD: 后左轮
// 假设滚轮偏置角为45°，采用O型外八安装方式

// 物理参数（单位：毫米）
#define WHEEL_HALF_WIDTH  110.0f  // 轮胎宽度的一半 (Lx)
#define WHEEL_HALF_SPAN   92.5f   // 轮胎轴距的一半 (Ly)
#define WHEEL_RADIUS      75.0f   // 轮胎半径（用于转速换算）

// 电机参数
#define MAX_MOTOR_SPEED   240    // 最大电机速度限制

// ========================
// 运动学核心函数
// ========================

/**
 * @brief 计算角速度补偿项
 * @param raw_angular_speed 原始角速度输入 (0.01°/s)
 * @return 补偿后的线速度分量 (mm/s)
 */
static inline int16_t calculate_angular_compensation(int16_t raw_angular_speed) {
    // 使用浮点运算提高精度：角速度 × (Lx + Ly) × 0.01
    float angular_comp = raw_angular_speed * 0.01f * 
                         (WHEEL_HALF_WIDTH + WHEEL_HALF_SPAN);
    return (int16_t)angular_comp;
}

/**
 * @brief 麦克纳姆轮逆运动学解算
 * @param vx 前进速度 (mm/s)
 * @param vy 横向速度 (mm/s)
 * @param wz 角速度 (0.01°/s)
 * @param motor_speeds 输出电机速度数组 (4 elements)
 */
void mecanum_inverse_kinematics(int16_t vx, int16_t vy, int16_t wz, int16_t motor_speeds[4]) {
    // 输入有效性检查
    if (!motor_speeds) return;

    // 计算角速度补偿项
    int16_t angular_comp = calculate_angular_compensation(wz);

    // 四轮速度计算
    motor_speeds[0] = vx - vy + angular_comp; // 前左轮 (FR)
    motor_speeds[1] = vx + vy - angular_comp; // 前右轮 (FL)
    motor_speeds[2] = vx - vy - angular_comp; // 后右轮 (RL)
    motor_speeds[3] = vx + vy + angular_comp; // 后左轮 (RR)

    // 速度限幅
    for (int i = 0; i < 4; i++) {
        if (motor_speeds[i] > MAX_MOTOR_SPEED)  motor_speeds[i] = MAX_MOTOR_SPEED;
        if (motor_speeds[i] < -MAX_MOTOR_SPEED)  motor_speeds[i] = -MAX_MOTOR_SPEED;
    }
}




// ========================
// 运动控制封装
// ========================

/**
 * @brief 设置底盘运动状态(开环)
 * @param linear 前向速度 (mm/s)
 * @param lateral 横向速度 (mm/s)
 * @param angular 旋转速度 (0.01°/s)
 */
void set_motion_state(int16_t linear, int16_t lateral, int16_t angular) {
    static int16_t motor_speeds[4];
    mecanum_inverse_kinematics(linear, lateral, angular, motor_speeds);
    
    // TODO: 将motor_speeds[0-3]发送到对应电机驱动
	
	App_PWM_Set_M1(motor_speeds[0]);
	App_PWM_Set_M2(motor_speeds[1]);
	App_PWM_Set_M3(motor_speeds[2]);
	App_PWM_Set_M4(motor_speeds[3]);
	
//    // 示例打印（调试用）
//    for (int i = 0; i < 4; i++) {
//        printf("Motor %d Speed: %d\n", i+1, motor_speeds[i]);
//    }
}

// ========================
// 基础运动指令  开环
// ========================

// 前进/后退
void move_forward(void)  { set_motion_state(50, 0, 0); }   // 前进
void move_backward(void) { set_motion_state(-50, 0, 0); } // 后退

// 横移
void move_left(void)     { set_motion_state(0, 50, 0); }   // 左移
void move_right(void)    { set_motion_state(0, -50, 0); }  // 右移

// 旋转
void rotate_cw(void)     { set_motion_state(0, 0, 30); }   // 顺时针旋转
void rotate_ccw(void)    { set_motion_state(0, 0, -30); }  // 逆时针旋转

// 原地旋转组合动作
void pivot_turn_left(void)  { set_motion_state(0, 0, 50); } // 原地左转
void pivot_turn_right(void) { set_motion_state(0, 0, -50); } // 原地右转

// 复合运动
void diagonal_forward_left(void) {
    set_motion_state(80, 80, 0);  // 前左斜向移动
}

void diagonal_forward_right(void) {
    set_motion_state(-80, -80, 0);  // 后右斜向移动
}


