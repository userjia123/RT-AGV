/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-04     print       the first version
 */
#ifndef MY_APP_IMU_H_
#define MY_APP_IMU_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>

#include "hardware/OLED.h"

//imu数据包
typedef struct{
    float yaw;
    float pitch;
    float roll;
    float ax;   // 加速度计(单位:g)
    float ay;
    float az;
    float gx;   // 陀螺仪(单位:°/s)
    float gy;
    float gz;
}Imu_Data;

/* 数据有效性检查 */
//外部线程安全访问数据结构
typedef struct{
    Imu_Data raw_data;
    rt_tick_t timestamp;
    rt_uint32_t sequence;
    rt_bool_t valid;
}imu_data_packet_t;



static rt_bool_t validate_imu_data( Imu_Data*data);
rt_bool_t get_latest_imu_data_safe(Imu_Data *data, rt_tick_t *age_ms);


#endif /* MY_APP_IMU_H_ */
