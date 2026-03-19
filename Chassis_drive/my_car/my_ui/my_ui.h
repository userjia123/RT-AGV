/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-15     print       the first version
 */
#ifndef MY_UI_MY_UI_H_
#define MY_UI_MY_UI_H_

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

#include <stdbool.h>

extern "C"{
    #include "../my_app/file_a.h"
    #include "../my_app/my_encoder.h"
    #include "../my_app/imu.h"
}


#include "..\packages\u8g2-v3.0.0\port\U8g2lib.h"



#include "../my_app/pid.h"

#include "button.h"

#define M    GET_PIN(A,7)

extern int Desktop1_x;
extern int Desktop1_y;
extern int Desktop1_direction;

extern int Desktop2_SETx;
extern int Desktop2_SETy;
extern int Desktop2_SETdirection;


extern bool lidar_enabled;  // 默认关闭
extern bool fps_enabled;     // 默认开启

int testDrawProcess(void);


void Desktop1(void);
void Desktop2_SET(int direction);
void Desktop2_USV(void);
void Desktop2_VCU(void);

void drawIconGroup(int base_x, const uint8_t *bitmap, const char *label);

#endif /* MY_UI_MY_UI_H_ */
