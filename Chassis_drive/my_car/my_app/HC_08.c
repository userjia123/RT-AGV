/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-07-10     print       the first version
 */


#include "HC_08.h"

#define UART_DEVICE_NAME       "uart5"    // 串口设备名称
static rt_device_t serial;               // 串口设备句柄



/**
 * 串口接收回调函数
 * 当串口接收到数据时会调用此函数
 */
static rt_err_t uart5_callback(rt_device_t dev, rt_size_t size)
{
    char ch;
    while (rt_device_read(dev, 0, &ch, 1) > 0)
    {
        if (ch == 'a')
        {
            move_forward();//前进
        }
        else if (ch == 'b')
        {
            move_backward();//后退
        }
        else if (ch == 'c')
        {
            rotate_cw();//顺时针旋转
        }
        else if(ch == 'd'){
            rotate_ccw();//逆时针旋转
        }
        else if(ch == 'e'){
            motor_stop();//停止
        }
        else if(ch == 'q'){
            //task_1();//停止
            start_task_q();
           }
        else if(ch == 'w'){
           //task_1();//停止
            start_task_w();
          }
        else if(ch == 'f'){
          //task_1();//停止
           start_task_f();
         }
    }

    return RT_EOK;
}

/**
 * 初始化串口 5
 */
int app_3_uart5_init(void)
{
    /* 查找串口设备 */
    serial = rt_device_find(UART_DEVICE_NAME);
    if (!serial)
    {
        rt_kprintf("串口 %s 未找到！\n", UART_DEVICE_NAME);
        return -RT_ERROR;
    }

    /* 设置接收回调函数 */
    rt_device_set_rx_indicate(serial, uart5_callback);

    /* 打开串口设备 */
    if (rt_device_open(serial, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX) != RT_EOK)
    {
        rt_kprintf("无法打开串口 %s\n", UART_DEVICE_NAME);
        return -RT_ERROR;
    }

    rt_kprintf("串口 %s 初始化成功，等待接收数据...\n", UART_DEVICE_NAME);
    return RT_EOK;
}
INIT_APP_EXPORT(app_3_uart5_init);  // 自动初始化







