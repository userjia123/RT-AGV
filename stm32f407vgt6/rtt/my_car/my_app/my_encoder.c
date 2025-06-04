/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-02     print       the first version
 */

#include "my_encoder.h"





#define PULSE_ENCODER_DEV_NAME_3    "pulse3"    /* 脉冲编码器名称 */
#define PULSE_ENCODER_DEV_NAME_4    "pulse4"    /* 脉冲编码器名称 */
#define PULSE_ENCODER_DEV_NAME_5    "pulse5"    /* 脉冲编码器名称 */
#define PULSE_ENCODER_DEV_NAME_8    "pulse8"    /* 脉冲编码器名称 */
rt_int32_t count_3 = 0;
rt_int32_t count_4 = 0;
rt_int32_t count_5 = 0;
rt_int32_t count_8 = 0;
static void encoder_entery(void *param)
{
    rt_err_t ret_3 = RT_EOK;
    rt_err_t ret_4 = RT_EOK;
    rt_err_t ret_5 = RT_EOK;
    rt_err_t ret_8 = RT_EOK;

    rt_device_t pulse_encoder_dev_3 = RT_NULL;   /* 脉冲编码器设备句柄 */
    rt_device_t pulse_encoder_dev_4 = RT_NULL;   /* 脉冲编码器设备句柄 */
    rt_device_t pulse_encoder_dev_5 = RT_NULL;   /* 脉冲编码器设备句柄 */
    rt_device_t pulse_encoder_dev_8 = RT_NULL;   /* 脉冲编码器设备句柄 */



    //rt_int32_t seep_1,seep_2,seep_3,seep_4;
    /* 查找脉冲编码器设备 */
    pulse_encoder_dev_3 = rt_device_find(PULSE_ENCODER_DEV_NAME_3);
    pulse_encoder_dev_4 = rt_device_find(PULSE_ENCODER_DEV_NAME_4);
    pulse_encoder_dev_5 = rt_device_find(PULSE_ENCODER_DEV_NAME_5);
    pulse_encoder_dev_8 = rt_device_find(PULSE_ENCODER_DEV_NAME_8);
    if (pulse_encoder_dev_3 == RT_NULL)
    {
        rt_kprintf("pulse encoder sample run failed! can't find %s device!\n", PULSE_ENCODER_DEV_NAME_3);
        //return RT_ERROR;
    }
    if (pulse_encoder_dev_4 == RT_NULL)
        {
            rt_kprintf("pulse encoder sample run failed! can't find %s device!\n", PULSE_ENCODER_DEV_NAME_4);
            //return RT_ERROR;
        }
    if (pulse_encoder_dev_5 == RT_NULL)
        {
            rt_kprintf("pulse encoder sample run failed! can't find %s device!\n", PULSE_ENCODER_DEV_NAME_5);
            //return RT_ERROR;
        }
    if (pulse_encoder_dev_8 == RT_NULL)
        {
            rt_kprintf("pulse encoder sample run failed! can't find %s device!\n", PULSE_ENCODER_DEV_NAME_8);
            //return RT_ERROR;
        }

    /* 以只读方式打开设备 */
    ret_3 = rt_device_open(pulse_encoder_dev_3, RT_DEVICE_OFLAG_RDONLY);
    ret_4 = rt_device_open(pulse_encoder_dev_4, RT_DEVICE_OFLAG_RDONLY);
    ret_5 = rt_device_open(pulse_encoder_dev_5, RT_DEVICE_OFLAG_RDONLY);
    ret_8 = rt_device_open(pulse_encoder_dev_8, RT_DEVICE_OFLAG_RDONLY);
    if (ret_3 != RT_EOK)
    {
        rt_kprintf("open %s device failed!\n", PULSE_ENCODER_DEV_NAME_3);

    }
    if (ret_4 != RT_EOK)
        {
            rt_kprintf("open %s device failed!\n", PULSE_ENCODER_DEV_NAME_4);

        }
    if (ret_5 != RT_EOK)
        {
            rt_kprintf("open %s device failed!\n", PULSE_ENCODER_DEV_NAME_5);

        }
    if (ret_8 != RT_EOK)
        {
            rt_kprintf("open %s device failed!\n", PULSE_ENCODER_DEV_NAME_8);

        }

        while(1){
            rt_thread_mdelay(10);
           /* 读取脉冲编码器计数值 */
           rt_device_read(pulse_encoder_dev_3, 0, &count_3, 1);
           rt_device_read(pulse_encoder_dev_4, 0, &count_4, 1);
           rt_device_read(pulse_encoder_dev_5, 0, &count_5, 1);
           rt_device_read(pulse_encoder_dev_8, 0, &count_8, 1);

           /* 计算速度 */


           /* 清空脉冲编码器计数值 */
           rt_device_control(pulse_encoder_dev_3, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
           rt_device_control(pulse_encoder_dev_4, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
           rt_device_control(pulse_encoder_dev_5, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
           rt_device_control(pulse_encoder_dev_8, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);

        }

        /* oled显示速度 */
//        OLED_ShowSignedNum(2,5,count_3,4,OLED_6X8);
//        OLED_ShowSignedNum(2,20,count_4,4,OLED_6X8);
//        OLED_ShowSignedNum(2,35,count_5,4,OLED_6X8);
//        OLED_ShowSignedNum(2,50,2,4,OLED_6X8);
        OLED_Update();
        //关闭编码器
        rt_device_close(pulse_encoder_dev_3);
        rt_device_close(pulse_encoder_dev_4);
        rt_device_close(pulse_encoder_dev_5);
        rt_device_close(pulse_encoder_dev_8);

}

int encoder_entery_init(void){
    //OLED_Init();
    rt_thread_t thread = rt_thread_create("encoder", encoder_entery, NULL,1024, 18, 15);

    if (thread != RT_NULL)
       {
           rt_thread_startup(thread);
           rt_kprintf("[encoder] 新线程 encoder\n");
       }
       else
       {
           rt_kprintf("[encoder] 创建线程 encoder\n");
       }
    rt_kprintf("Err");
    return RT_EOK;
}
INIT_APP_EXPORT(encoder_entery_init);
