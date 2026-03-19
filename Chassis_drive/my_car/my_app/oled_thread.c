/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-20     print       the first version
 * 2025-07-23     assistant   improved with message queue
 */

#include "oled_thread.h"


/**
 * @brief OLED显示线程入口函数
 * @param param 线程参数
 */
void oled_entry(void *param)
{
    Encoder_SpeedData speed_data = {0};
    rt_err_t result;

    rt_kprintf("[OLED] Display thread started\n");

    /* 显示固定标签 */
    OLED_ShowString(2, 0, "M1:", OLED_6X8);
    OLED_ShowString(2, 15, "M2:", OLED_6X8);
    OLED_ShowString(2, 30, "M3:", OLED_6X8);
    OLED_ShowString(2, 45, "M4:", OLED_6X8);

    while(1) {
        /* 从消息队列接收速度数据 */
        result = rt_mq_recv(encoder_mq, &speed_data, sizeof(Encoder_SpeedData), RT_WAITING_FOREVER);

        if (result == RT_EOK) {
            /* 显示速度值 (m/s) */
            OLED_ShowFloatNum(25, 0,  speed_data.M1, 4, 3, OLED_6X8);  // 显示3位小数
            OLED_ShowFloatNum(25, 15, speed_data.M2, 4, 3, OLED_6X8);
            OLED_ShowFloatNum(25, 30, speed_data.M3, 4, 3, OLED_6X8);
            OLED_ShowFloatNum(25, 45, speed_data.M4, 4, 3, OLED_6X8);

            /* 显示单位 */
            OLED_ShowString(80, 0,  "m/s", OLED_6X8);
            OLED_ShowString(80, 15, "m/s", OLED_6X8);
            OLED_ShowString(80, 30, "m/s", OLED_6X8);
            OLED_ShowString(80, 45, "m/s", OLED_6X8);

            /* 更新显示 */
            OLED_Update();
        } else {
            rt_kprintf("[OLED] Failed to receive data from message queue\n");
            rt_thread_mdelay(100);  // 出错时延时后重试
        }
    }
}

/**
 * @brief OLED显示模块初始化函数
 * @return 0成功
 */
int oled_entry_init(void)
{
    rt_thread_t oled_thread;

    /* 初始化OLED */
    OLED_Init();

    /* 清屏 */
    OLED_Clear();

    /* 创建OLED显示线程 */
    oled_thread = rt_thread_create("oled",
                                   oled_entry,
                                   RT_NULL,
                                   1024,    // 栈大小
                                   25,      // 优先级（比编码器线程低）
                                   20);     // 时间片

    if (oled_thread != RT_NULL) {
        rt_thread_startup(oled_thread);
        rt_kprintf("[OLED] OLED display thread created successfully\n");
    } else {
        rt_kprintf("[OLED] Failed to create OLED display thread\n");
        return -1;
    }

    return 0;
}

//INIT_APP_EXPORT(oled_entry_init);
