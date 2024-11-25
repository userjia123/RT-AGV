/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-22     print       the first version
 */
#ifndef HARDWARE_ENCODER_H_
#define HARDWARE_ENCODER_H_

#include <rtthread.h>
#include <rtdevice.h>

#include "msh.h"

extern rt_int32_t count[4];  //编码器计数值
extern rt_int32_t seep[4];//电机速度

static int encoder_count(int argc, char *argv[]);
int Find_encode(void);
int open_encode(void);
void get_encode(void);
void close_encode(void);


#endif /* HARDWARE_ENCODER_H_ */


