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
    #include "my_app/file_a.h"
    #include "my_app/pid.h"
    #include "../my_app/my_encoder.h"
    #include "../my_app/imu.h"
}


#include <ros.h>
#include <std_msgs/String.h>  // 仅保留字符串消息头文件
#include <geometry_msgs/Twist.h>

#include <std_msgs/Float64.h>
#include <sensor_msgs/Imu.h>
//#include <my_app/motor.h>

#define DBG_TAG "mymain"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#define M_PI  3.1415926

//小车速度
float vle_x = 0,vle_y = 0,vle_z = 0;

bool msgRecieved = false;

// 创建ROS节点句柄
ros::NodeHandle nh;

//测试话题发布者
std_msgs::String hello_msg;  // 字符串消息对象
ros::Publisher hello_pub("chatter", &hello_msg);  // 新话题发布者

//速度话题
std_msgs::Float64 M1_msg;  // 速度消息对象
ros::Publisher M1_pub("vel_M1", &M1_msg);  // 新话题发布者

std_msgs::Float64 M2_msg;  // 速度消息对象
ros::Publisher M2_pub("vel_M2", &M2_msg);  // 新话题发布者

std_msgs::Float64 M3_msg;  // 速度消息对象
ros::Publisher M3_pub("vel_M3", &M3_msg);  // 新话题发布者

std_msgs::Float64 M4_msg;  // 速度消息对象
ros::Publisher M4_pub("vel_M4", &M4_msg);  // 新话题发布者

//imu话题
sensor_msgs::Imu imu_msg;
ros::Publisher imu_pub("imu",&imu_msg);


// 接收到命令时的回调函数
void velCB( const geometry_msgs::Twist& twist_msg)
{
    vle_x = twist_msg.linear.x;
    vle_y = twist_msg.linear.y;
    vle_z = twist_msg.angular.z;


    /* 将信息发送到消息队列 */
    static SpeedData new_data;  //发送消息队列数据
    new_data.x = vle_x;
    new_data.y = vle_y;
    new_data.z = vle_z;

    rt_mq_send(speed_mq, &new_data, sizeof(SpeedData));  // 发送数据

    // 释放信号量，通知 PID 线程可以开始计算
     rt_sem_release(ros_sem);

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

    // 发布了一个话题 /vel_x 告诉 ROS 小车速度

       nh.advertise(M1_pub);
       nh.advertise(M2_pub);
       nh.advertise(M3_pub);
       nh.advertise(M4_pub);

       nh.advertise(imu_pub);


    while (1)
    {
        // 如果接收到了控制指令
             if (msgRecieved)
             {
               //velX *= mtr.maxSpd;
               //mtr.moveBot(velX, turnBias);
               //set_motion_state(vle_x,vle_y,vle_z);

               msgRecieved = false;
             }else{

                 //PID_Out_Stop();
             }


        // 发布新话题
        hello_msg.data = "hello ros";  // 设置消息内容
        hello_pub.publish(&hello_msg); // 发布消息

        // 从最新数据获取速度值（使用互斥锁，不是消息队列）
           Encoder_SpeedData speed_data;
           rt_tick_t age_ms;
           if (get_latest_encoder_data_safe(&speed_data, &age_ms)){
            M1_msg.data = speed_data.M1;
            M2_msg.data = speed_data.M2;
            M3_msg.data = speed_data.M3;
            M4_msg.data = speed_data.M4;
        }

        M1_pub.publish(&M1_msg);
        M2_pub.publish(&M2_msg);
        M3_pub.publish(&M3_msg);
        M4_pub.publish(&M4_msg);

        //imu数据
        //imu数据包
          Imu_Data imu_data;
          rt_tick_t age_ms_imu;

          // 安全获取数据
          if (get_latest_imu_data_safe(&imu_data, &age_ms_imu)) {

              float roll_rad = imu_data.roll * (M_PI / 180.0f);
              float pitch_rad = imu_data.pitch * (M_PI / 180.0f);
              float yaw_rad = imu_data.yaw * (M_PI / 180.0f);

              // 将欧拉角转换为四元数（ZYX顺序）
              float cr = cos(roll_rad * 0.5f);
              float sr = sin(roll_rad * 0.5f);
              float cp = cos(pitch_rad * 0.5f);
              float sp = sin(pitch_rad * 0.5f);
              float cy = cos(yaw_rad * 0.5f);
              float sy = sin(yaw_rad * 0.5f);

              imu_msg.orientation.w = cr * cp * cy + sr * sp * sy;
              imu_msg.orientation.x = sr * cp * cy - cr * sp * sy;
              imu_msg.orientation.y = cr * sp * cy + sr * cp * sy;
              imu_msg.orientation.z = cr * cp * sy - sr * sp * cy;

              // 设置原始数据
              /* 度->弧度 */
              float gx_rad = imu_data.gx * (M_PI / 180.0f);  // 度/秒 → rad/s
              float gy_rad = imu_data.gy * (M_PI / 180.0f);  // 度/秒 → rad/s
              float gz_rad = imu_data.gz * (M_PI / 180.0f);  // 度/秒 → rad/s

              /* G → m/s² */
              float ax_mps2 = imu_data.ax * 9.81f;           // G → m/s²
              float ay_mps2 = imu_data.ay * 9.81f;           // G → m/s²
              float az_mps2 = imu_data.az * 9.81f;           // G → m/s²


              imu_msg.angular_velocity.x = gx_rad;
              imu_msg.angular_velocity.y = gy_rad;
              imu_msg.angular_velocity.z = gz_rad;
              imu_msg.linear_acceleration.x = ax_mps2;
              imu_msg.linear_acceleration.y = ay_mps2;
              imu_msg.linear_acceleration.z = az_mps2;


              // 设置时间戳和坐标系
             imu_msg.header.stamp = nh.now();
             imu_msg.header.frame_id = "imu_link";
          }
          else{
              rt_kprintf("imu数据包异常");
          }

         imu_pub.publish(&imu_msg);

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
        4096,                      // 堆栈大小
        8,                         // 优先级
        20                         // 时间片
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
