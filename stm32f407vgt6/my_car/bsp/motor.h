#ifndef __MOTOR_H
#define __MOTOR_H


#include "main.h"
#include "pwm.h"

void Motor_Stop(void);
void set_motion_state(int16_t linear, int16_t lateral, int16_t angular);
/* ******************************************************************开环指令 *********************  */
// 前进/后退
void move_forward(void);  
void move_backward(void); 

// 横移
void move_left(void);// 左移
void move_right(void);// 右移

// 旋转
void rotate_cw(void);// 顺时针旋转
void rotate_ccw(void);// 逆时针旋转

// 原地旋转组合动作
void pivot_turn_left(void);// 原地左转
void pivot_turn_right(void);// 原地右转

// 复合运动示例
void diagonal_forward_left(void);  // 前左斜向移动
void diagonal_forward_right(void);// 后右斜向移动


#endif

