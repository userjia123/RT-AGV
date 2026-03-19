/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-02     print       the first version
 */
#ifndef MY_APP_MY_ENCODER_H_
#define MY_APP_MY_ENCODER_H_

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include "hardware/OLED.h"
#include "file_a.h"


//extern rt_int32_t count_3;
//extern rt_int32_t count_4;
//extern rt_int32_t count_5;
//extern rt_int32_t count_8;

rt_bool_t get_latest_encoder_data_safe(Encoder_SpeedData *data, rt_tick_t *age_ms);

#endif /* MY_APP_MY_ENCODER_H_ */
