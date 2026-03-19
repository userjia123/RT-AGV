/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-07-10     print       the first version
 */

#include "HC-14.h"


#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <string.h>

#define UART_DEVICE_NAME "uart2"  // 串口设备名称
static rt_device_t serial;        // 串口设备句柄

// 定义动态变量
static int progress = 56;         // 动态进度值
static char location[] = "A";     // 动态位置
static int material_location = 1000;  // 材料位置
static int inventory_location = 2000; // 库存位置

// 发送完成回调函数（可选）
static rt_err_t tx_done(rt_device_t dev, void *buffer)
{
    //rt_kprintf("DMA 发送完成\n");
    return RT_EOK;
}

// 初始化串口 2 并发送 JSON 数据
void websocket_entery(void* param)
{
    rt_size_t len;
    int8_t num = 10;

    // 定义缓冲区用于动态生成 JSON 字符串
    char json_buffer[256];  // 足够大的缓冲区

    // 1. 查找串口设备
    serial = rt_device_find(UART_DEVICE_NAME);
    if (!serial)
    {
        rt_kprintf("找不到串口设备 %s\n", UART_DEVICE_NAME);
        return;
    }

    // 2. 打开串口设备（DMA 模式）
    if (rt_device_open(serial, RT_DEVICE_OFLAG_WRONLY | RT_DEVICE_FLAG_DMA_TX) != RT_EOK)
    {
        rt_kprintf("无法打开串口 %s\n", UART_DEVICE_NAME);
        return;
    }

    // 3. 设置发送完成回调（可选）
    rt_device_set_tx_complete(serial, tx_done);

    // 4. 循环发送 JSON 数据
    while (1)
    {
        // 动态生成并发送 JSON 数据
        // 示例 1: {"type":"processing","progress":56,"status":"Running"}
        rt_snprintf(json_buffer, sizeof(json_buffer),
                    "{\"type\":\"processing\",\"progress\":%d,\"status\":\"Running\"}\r\n", progress);
        len = rt_strlen(json_buffer);
        rt_device_write(serial, 0, json_buffer, len);
        rt_thread_mdelay(100);  // 短暂延时（可选）

        // 示例 2: {"type":"transport","location":"A","status":"Running","task":"B"}
        rt_snprintf(json_buffer, sizeof(json_buffer),
                    "{\"type\":\"transport\",\"location\":\"%s\",\"status\":\"Running\",\"task\":\"B\"}\r\n", location);
        len = rt_strlen(json_buffer);
        rt_device_write(serial, 0, json_buffer, len);
        rt_thread_mdelay(100);

        // 示例 3: {"type":"material","location":1000,"status":"500"}
        rt_snprintf(json_buffer, sizeof(json_buffer),
                    "{\"type\":\"material\",\"location\":%d,\"status\":\"500\"}\r\n", material_location);
        len = rt_strlen(json_buffer);
        rt_device_write(serial, 0, json_buffer, len);
        rt_thread_mdelay(100);

        // 示例 4: {"type":"inventory","location":2000,"status":"300"}
        rt_snprintf(json_buffer, sizeof(json_buffer),
                    "{\"type\":\"inventory\",\"location\":%d,\"status\":\"300\"}\r\n", inventory_location);
        len = rt_strlen(json_buffer);
        rt_device_write(serial, 0, json_buffer, len);
        rt_thread_mdelay(100);

        // 更新变量值（例如每次循环递增）
        progress += 10;
        material_location += 100;
        inventory_location += 200;
    }

    // 5. 关闭串口设备
    rt_device_close(serial);
}


int app_2_websocket_entery_init(void){

    rt_thread_t thread = rt_thread_create("HC14", websocket_entery, NULL, 2048, 18, 20);
       if(thread != RT_NULL){
           rt_thread_startup(thread);
           rt_kprintf("[HC-14] 新线程 HC-14\n");
       }
       else{
           rt_kprintf("[HC-14] 创建线程 HC-14err\n");

       }
       return RT_EOK;

}
INIT_APP_EXPORT(app_2_websocket_entery_init);



