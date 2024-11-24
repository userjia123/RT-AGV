/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-22     print       the first version
 */

#include "encoder.h"

#define PULSE_ENCODER_DEV_NAME_0    "pulse2"    /* 脉冲编码器名称 */
#define PULSE_ENCODER_DEV_NAME_1    "pulse3"    /* 脉冲编码器名称 */
#define PULSE_ENCODER_DEV_NAME_2    "pulse5"    /* 脉冲编码器名称 */
#define PULSE_ENCODER_DEV_NAME_3    "pulse8"    /* 脉冲编码器名称 */

 rt_err_t ret[4]  = {RT_EOK};

 rt_int32_t count[4];  //编码器计数值
 rt_int32_t seep[4];//电机速度
 rt_device_t pulse_encoder_dev[4] = {RT_NULL};   /* 脉冲编码器设备句柄 */



static int encoder_count(int argc, char *argv[])
{
        /* 打印脉冲编码器计数值 */
       rt_kprintf("get count_%d %d\n",0,count[0]);
       rt_kprintf("get count_%d %d\n",1,count[1]);
       rt_kprintf("get count_%d %d\n",2,count[2]);
       rt_kprintf("get count_%d %d\n",3,count[3]);
    return 0;
}

static int encoder_seep(int argc, char *argv[])
{
        /* 打印脉冲编码器速度值 */
       rt_kprintf("get count_%d %d\n",0,seep[0]);
       rt_kprintf("get count_%d %d\n",1,seep[1]);
       rt_kprintf("get count_%d %d\n",2,seep[2]);
       rt_kprintf("get count_%d %d\n",3,seep[3]);
    return 0;
}

int Find_encode(void){
    /* 查找脉冲编码器设备 */
     pulse_encoder_dev[0] = rt_device_find(PULSE_ENCODER_DEV_NAME_0);
     pulse_encoder_dev[1] = rt_device_find(PULSE_ENCODER_DEV_NAME_1);
     pulse_encoder_dev[2] = rt_device_find(PULSE_ENCODER_DEV_NAME_2);
     pulse_encoder_dev[3] = rt_device_find(PULSE_ENCODER_DEV_NAME_3);
     for(rt_int8_t i = 0;i < 4;i++){
         if (pulse_encoder_dev[i] == RT_NULL)
            {
                rt_kprintf("pulse encoder sample run failed! can't find PULSE_ENCODER_DEV_NAME_%d device!\n", i);
                return RT_ERROR;
            }
     }
}

int open_encode(void){
    /* 以只读方式打开设备 */
       ret[0] = rt_device_open(pulse_encoder_dev[0], RT_DEVICE_OFLAG_RDONLY);
       ret[1] = rt_device_open(pulse_encoder_dev[1], RT_DEVICE_OFLAG_RDONLY);
       ret[2] = rt_device_open(pulse_encoder_dev[2], RT_DEVICE_OFLAG_RDONLY);
       ret[3] = rt_device_open(pulse_encoder_dev[3], RT_DEVICE_OFLAG_RDONLY);

       for(rt_int8_t i = 0;i < 4;i++){
           if (ret[i] != RT_EOK)
              {
                  rt_kprintf("open PULSE_ENCODER_DEV_NAME_%d device failed!\n", i);
                  return ret[i];
              }
       }
}

void get_encode(void){

    for(rt_int8_t i = 0;i < 4;i++){
       /* 读取脉冲编码器计数值 */
       rt_device_read(pulse_encoder_dev[i], 0, &count[i], 1);
       seep[i] = (count[i]/4) * 100 * 3.1416 * 80  / 330;
       /* 清空脉冲编码器计数值 */
       rt_device_control(pulse_encoder_dev[i], PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
           }
}

void close_encode(void){
    for(rt_int8_t i = 0;i < 4;i++){
           rt_device_close(pulse_encoder_dev[i]);
       }
}

int encode_entery(void*p){
    Find_encode();
    open_encode();
    while(1){
        rt_thread_mdelay(5);
        get_encode();
        //close_encode();

    }
}

void encoder_entery_init(){
    rt_thread_startup(rt_thread_create("encoder", encode_entery, NULL, 1024, 18, 20));
}

INIT_APP_EXPORT(encoder_entery_init);
/* 导出到 msh 命令列表中 */
MSH_CMD_EXPORT(encoder_count, count);
MSH_CMD_EXPORT(encoder_seep, seep);


