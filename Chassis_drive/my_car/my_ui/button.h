/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-16     print       the first version
 */
#ifndef MY_UI_BUTTON_H_
#define MY_UI_BUTTON_H_

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>


#include "my_ui.h"

/* 添加选项时只需要添加枚举选项在cout前一行即可 */
typedef enum {
    Desktop2_1 = 0,
    Desktop2_2,
    Desktop2_3,
    Desktop2_Count //枚举数量位置不可修改
}Desktop2_switch;

extern Desktop2_switch desktop2_switch;

void key_1_callback(void* args);
void key_2_callback(void* args);

#endif /* MY_UI_BUTTON_H_ */
