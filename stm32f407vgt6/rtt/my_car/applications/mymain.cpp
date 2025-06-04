/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-05-28     print       the first version
 */



#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>


extern "C" {
    #include "my_app/motor.h"
}


#include <ros.h>
#include <std_msgs/String.h>  // 仅保留字符串消息头文件
#include <geometry_msgs/Twist.h>

//#include <my_app/motor.h>
#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>
//小车速度
float vle_x = 0,vle_y = 0,vle_z = 0;

bool msgRecieved = false;

// 创建ROS节点句柄
ros::NodeHandle nh;

// 新增话题发布者
std_msgs::String hello_msg;  // 字符串消息对象
ros::Publisher hello_pub("chatter", &hello_msg);  // 新话题发布者


// 接收到命令时的回调函数
void velCB( const geometry_msgs::Twist& twist_msg)
{
    vle_x = twist_msg.linear.x;
    vle_y = twist_msg.linear.y;
    vle_z = twist_msg.angular.z;
    //rt_kprintf("vle_x:%.2f vle_y:%.2f vle_z:%d\n",vle_x,vle_y,vle_z);
    set_motion_state(vle_x*10,vle_y*10,vle_z*10);
  msgRecieved = true;
}

//Subscriber
ros::Subscriber<geometry_msgs::Twist> sub("cmd_vel", velCB );

static void rosserial_thread_entry(void *parameter)
{
    // 初始化ROS节点
    nh.initNode();

    // 注册新发布者
    nh.advertise(hello_pub);

    // 订阅了一个话题 /cmd_vel 接收控制指令
       nh.subscribe(sub);
    while (1)
    {
        // 如果接收到了控制指令
             if (msgRecieved)
             {
               //velX *= mtr.maxSpd;
               //mtr.moveBot(velX, turnBias);
               //set_motion_state(vle_x,vle_y,vle_z);
               msgRecieved = false;
             }


        // 发布新话题
        hello_msg.data = "hello ros";  // 设置消息内容
        hello_pub.publish(&hello_msg); // 发布消息

        // 处理ROS回调
        nh.spinOnce();

        // 控制发布频率（100ms）
        rt_thread_mdelay(100);
    }
}

int cppmain(void)
{
    // 创建ROS通信线程
    rt_thread_t thread = rt_thread_create(
        "rosserial",               // 线程名
        rosserial_thread_entry,    // 入口函数
        RT_NULL,                   // 参数
        2048,                      // 堆栈大小
        8,                         // 优先级
        10                         // 时间片
    );

    if (thread != RT_NULL)
    {
        rt_thread_startup(thread);
        rt_kprintf("[rosserial] 新线程 rosserial\n");
    }
    else
    {
        rt_kprintf("[rosserial] 创建线程 rosserial失败\n");
    }

    return RT_EOK;
}

INIT_APP_EXPORT(cppmain);
