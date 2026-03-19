/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-15     print       the first version
 */

#include "my_ui.h"
#include "bmp.h"




#define OLED_I2C_PIN_SCL                    22      // PB6
#define OLED_I2C_PIN_SDA                    23      // PB7

//static U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ OLED_I2C_PIN_SCL, /* data=*/ OLED_I2C_PIN_SDA, /* reset=*/ U8X8_PIN_NONE);   // All Boards without Reset of the Display
// 替换构造函数
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

 int testDrawProcess(void)
{
    // 如果 u8g2.begin() 还没在别处调用，可以在这里调一次
     u8g2.begin(); // 通常应在硬件初始化后调用一次
     //u8g2.setBusClock(400000); // 400kHz
    for(int i = 10; i <= 80; i = i + 2)
    {
        u8g2.clearBuffer();

        char buff[20];
        sprintf(buff, "%d%%", (int)(i * 100 / 80)); // 修正计算：i 从10→80，对应12.5%→100%

        u8g2.setFont(u8g2_font_ncenB12_tf);

        u8g2.drawStr(16, 32, "STM32 Car");

        u8g2.setFont(u8g2_font_ncenB08_tf);
        u8g2.drawStr(100, 49, buff);

        u8g2.drawRBox(16, 40, i, 10, 4);      // 填充部分
        u8g2.drawRFrame(16, 40, 80, 10, 4);   // 边框

        u8g2.sendBuffer();

        rt_thread_mdelay(50); // 使用 HAL 延迟
    }

//初始化设备
    rt_pin_mode(M, PIN_MODE_OUTPUT);

    return 0;
}

//  注册为 RT-Thread 应用初始化函数
//INIT_APP_EXPORT(testDrawProcess);





// 全局变量：用于控制桌面1中图标移动的方向和当前位置
int Desktop1_direction = 0;   // 目标偏移量（控制图标左右移动的目标位置）
int Desktop1_x = 0, Desktop1_y = 0;  // 当前X偏移量，Y偏移量（实际绘制位置）


int Desktop2_SETdirection=0;
int Desktop2_SETx=0,Desktop2_SETy=0;


/**
 * @brief 绘制“桌面1”界面 —— 一个带滑动动画的图标选择界面
 *        图标会根据 Desktop1_direction 的值左右滑动，模拟“选中”效果
 *        支持循环滑动（超出边界自动回绕）
 */
void Desktop1(void)
{
    static uint32_t last_tick = 0;
        if(fps_enabled){
               uint32_t now = rt_tick_get();
               if (last_tick != 0) {
                   float fps = RT_TICK_PER_SECOND / (float)(now - last_tick);
                   rt_kprintf("FPS: %.1f\n", fps);
               }
               last_tick = now;
        }
        else{
            // 当功能关闭时，重置计时器

            last_tick = 0;
        }

    // 设置绘制颜色为“前景色”（1 = 黑色像素，在OLED上显示为亮）
    u8g2.setDrawColor(1);

    //  边界处理：限制目标方向值在 [-126, 126] 范围内，超出则重置并归零当前位置
    if (Desktop1_direction > 126) {
        Desktop1_direction = 42;   // 重置为目标位置 42（向右偏移）
        Desktop1_x = 0;            // 重置当前位置为0，重新开始滑动动画
    } else if (Desktop1_direction < -126) {
        Desktop1_direction = -42;  // 重置为目标位置 -42（向左偏移）
        Desktop1_x = 0;            // 重置当前位置为0
    }

    //  平滑移动动画：当前x位置逐步逼近目标方向
    if (Desktop1_x < Desktop1_direction) {
        Desktop1_x += 7;  // 向右移动
    } else if (Desktop1_x > Desktop1_direction) {
        Desktop1_x -= 7;  // 向左移动
    }

    // 清空屏幕缓冲区，准备绘制新帧
    u8g2.clearBuffer();
/* *********************************设置*************************************************** */
    // 设置字体：用于绘制下方“SET”文字
    u8g2.setFont(u8g2_font_8x13B_tr);

    // 绘制一个圆角矩形框（作为图标容器或选中区域视觉提示）
    // 参数：左上角(44,14)，宽42，高36，圆角半径3
    u8g2.drawRFrame(44, 14, 42, 36, 3);

    // 将当前x偏移量赋值给y，用于控制图标和文字的水平位置（可能是笔误或特殊设计）
    Desktop1_y = Desktop1_x;

    // 绘制第一个图标（BMP1）和文字“SET”，位置随 Desktop1_y 变化
//    u8g2.drawXBMP(5 + Desktop1_y, 16, 32, 32, BMP1);      // 绘制32x32的XBM位图
//    u8g2.drawStr(9 + Desktop1_y, 64, "SET");              // 在图标下方绘制文字


    // 循环滑动处理：当图标滑出屏幕右侧或左侧时，从另一侧重新进入
      if (Desktop1_y > 91) {
          Desktop1_y -= 128;  // 超出右边界 → 从左侧重新出现（128是屏幕宽度）
      } else if (Desktop1_y < -5) {
          Desktop1_y += 128;  // 超出左边界 → 从右侧重新出现
      }


    // 只绘制屏幕内图标
//    int x = 5 + Desktop1_y; // 这是图标组的基准X坐标，会随着滚动而变化
//    for (int offset = -128; offset <= 128; offset += 128) { // 遍历三个位置：-128, 0, 128
//        int draw_x = x + offset; // 计算每个图标的实际绘制X坐标
//        if (draw_x >= -32 && draw_x <= 128) { // ⭐ 关键判断：只绘制在屏幕范围内的图标
//            u8g2.drawXBMP(draw_x, 16, 32, 32, BMP1); // 绘制图标
//            u8g2.drawStr(draw_x + 4, 64, "SET");     // 绘制文字
//        }
//    }

      drawIconGroup(5 + Desktop1_y, BMP1, "SET");

/* *********************************USV*************************************************** */

    // 绘制 USV 图标组（带剔除）—— 起始位置是 48
//      int base_x_usv = 48 + Desktop1_y;
//      for (int offset = -128; offset <= 128; offset += 128) {
//          int draw_x = base_x_usv + offset;
//          if (draw_x >= -32 && draw_x <= 128) {
//              u8g2.drawXBM(draw_x, 16, 32, 32, BMP2); // 注意：是 XBM 还是 XBMP？统一！
//              u8g2.drawStr(draw_x + 4, 64, "USV");
//          }
//      }

      drawIconGroup(48 + Desktop1_y, BMP2, "USV");

/* *********************************VCU*************************************************** */

      //  绘制 VCU 图标组（带剔除）—— 起始位置是 91
//         int base_x_vcu = 91 + Desktop1_y;
//         for (int offset = -128; offset <= 128; offset += 128) {
//             int draw_x = base_x_vcu + offset;
//             if (draw_x >= -32 && draw_x <= 128) {
//                 u8g2.drawXBM(draw_x, 16, 32, 32, BMP3);
//                 u8g2.drawStr(draw_x + 4, 64, "VCU");
//             }
//         }
      drawIconGroup(91 + Desktop1_y, BMP3, "VCU");

    // 将缓冲区内容发送到OLED屏幕显示
    u8g2.sendBuffer();
}

//MSH_CMD_EXPORT(Desktop1, Desktop1);

/**
 * @brief 绘制“设置”菜单界面，支持上下选择动画 + 文字长度自适应高亮框
 * @param direction 目标Y坐标（通常为16的倍数）
 */

bool lidar_enabled = false;  // 默认关闭
bool fps_enabled = false;     // 默认关闭

void Desktop2_SET(int direction)
{
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_8x13B_tr);
    u8g2.setDrawColor(1);

    // 显示带状态的文字
    char fps_text[16];
    char lidar_text[16];
    char mode_text[16];
    sprintf(fps_text, "FPS %s", fps_enabled ? "ON" : "OFF");
    sprintf(lidar_text, "lidar %s", lidar_enabled ? "ON" : "OFF");
    sprintf(mode_text, "current_mode %d", current_mode);


    int a = strlen(fps_text);
    int b = strlen(lidar_text);
    int c = strlen(mode_text);


    u8g2.drawStr(0, 16, fps_text);
    u8g2.drawStr(0, 32, lidar_text);
    u8g2.drawStr(0, 48, mode_text);

/*执行指令:放在button处,确保执行一次,不重复执行*/
    //fps
//    if(fps_enabled){
//
//    }
//    else{
//
//    }
    //lidar
    //rt_pin_write(M, lidar_enabled);


    //  Y轴动画：当前选中位置逐步逼近目标 direction
       if (Desktop2_SETy < direction) {
           Desktop2_SETy += 4;  // 向下移动
       } else if (Desktop2_SETy > direction) {
           Desktop2_SETy -= 4;  // 向上移动
       }

       //  X轴动画：根据选中行，动态扩展高亮框宽度（模拟“展开”效果）
       //添加x轴动画
       switch(desktop2_switch){
           case Desktop2_1:{
               if (Desktop2_SETx < a) Desktop2_SETx += 1;
              else if (Desktop2_SETx > a) Desktop2_SETx -= 1;
               break;
           }
           case Desktop2_2:{
               if (Desktop2_SETx < b) Desktop2_SETx += 1;
               else if (Desktop2_SETx > b) Desktop2_SETx -= 1;
                 break;
             }
           case Desktop2_3:{
               if (Desktop2_SETx < c) Desktop2_SETx += 1;
              else if (Desktop2_SETx > c) Desktop2_SETx -= 1;
                 break;
             }
           default:{
               rt_kprintf("[desktop2_switch]err");
           }
       }

    // 画高亮框（反色或填充）
    u8g2.setDrawColor(2); // 或者用 0/1，看你的屏幕支持
    u8g2.drawBox(0, Desktop2_SETy, Desktop2_SETx * 8, 18);


    u8g2.sendBuffer();
}



//MSH_CMD_EXPORT(Desktop2_SET, Desktop2_SET);

/**
 * @brief 绘制“电机电压监控”界面
 */

//Encoder_SpeedData speed_data = {0}; //接收速度消息队列数据
//rt_err_t result;   //消息队列返回值

void Desktop2_USV(void)
{
    // 设置绘制颜色为前景色（1 = 黑色像素 = 亮）
    u8g2.setDrawColor(1);

    // 清空缓冲区
    u8g2.clearBuffer();

    // 设置字体
    u8g2.setFont(u8g2_font_8x13B_tr);

    // 绘制标签
    u8g2.drawStr(0, 16, "M1:");  // M1电机速度
    u8g2.drawStr(0, 32, "M2:");  // M2电机速度
    u8g2.drawStr(0, 48, "M3:");  // M1电机速度
    u8g2.drawStr(0, 64, "M4:");  // M2电机速度

    // 实际速度值显示：
    /* 从消息队列接收速度数据 */
//     result = rt_mq_recv(encoder_mq, &speed_data, sizeof(Encoder_SpeedData), RT_WAITING_FOREVER);

    // 从最新数据获取速度值（使用互斥锁，不是消息队列）
        Encoder_SpeedData speed_data;
        rt_tick_t age_ms;
        if (get_latest_encoder_data_safe(&speed_data, &age_ms)) {
               char buf_v1[15];
               char buf_v2[15];
               char buf_v3[15];
               char buf_v4[15];

               // 格式化字符串
               rt_snprintf(buf_v1, sizeof(buf_v1), "%.2f m/s", speed_data.M1);
               rt_snprintf(buf_v2, sizeof(buf_v2), "%.2f m/s", speed_data.M2);
               rt_snprintf(buf_v3, sizeof(buf_v3), "%.2f m/s", speed_data.M3);
               rt_snprintf(buf_v4, sizeof(buf_v4), "%.2f m/s", speed_data.M4);

               /* 显示速度值 (m/s) */
               u8g2.drawStr(30, 16, buf_v1);
               u8g2.drawStr(30, 32, buf_v2);
               u8g2.drawStr(30, 48, buf_v3);
               u8g2.drawStr(30, 64, buf_v4);
           } else {
               // 如果没有有效数据，显示"---"
               u8g2.drawStr(30, 16, "---");
               u8g2.drawStr(30, 32, "---");
               u8g2.drawStr(30, 48, "---");
               u8g2.drawStr(30, 64, "---");
           }

    // 发送显示
    u8g2.sendBuffer();
}

//MSH_CMD_EXPORT(Desktop2_USV, Desktop2_USV);

/**
 * @brief 绘制“速度控制参数”界面
 */
void Desktop2_VCU(void)
{
    // 设置绘制颜色为前景色
    u8g2.setDrawColor(1);

    // 清空缓冲区
    u8g2.clearBuffer();

    // 设置字体
//    u8g2.setFont(u8g2_font_8x13B_tr);
    u8g2.setFont(u8g2_font_helvR10_tf);

    // 绘制标签
       u8g2.drawStr(0, 16, "yaw:");  //yaw
       u8g2.drawStr(0, 32, "pitch:");  // pitch
       u8g2.drawStr(0, 48, "roll:");  // roll
       u8g2.drawStr(0, 64, "age(ms):");  // age_ms

    //imu数据包
       Imu_Data imu_data;
       rt_tick_t age_ms;

   // 安全获取数据
   if (get_latest_imu_data_safe(&imu_data, &age_ms)) {
           char yaw[10];
           char pitch[10];
           char roll[10];
           char age_str[10];

       // 格式化字符串
       rt_snprintf(yaw, sizeof(yaw),"%.2f°", imu_data.yaw);
       rt_snprintf(pitch, sizeof(pitch),"%.2f°", imu_data.pitch);
       rt_snprintf(roll, sizeof(roll),"%.2f°", imu_data.roll);
       rt_snprintf(age_str, sizeof(age_str),"%u", (uint32_t)age_ms);

       /* 显示欧拉角 (°) */
       u8g2.drawStr(70, 16, yaw);
       u8g2.drawStr(70, 32, pitch);
       u8g2.drawStr(70, 48, roll);

       /* 显示读取时间 (ms) */
       u8g2.drawStr(70, 64, age_str);

       // 此时 imu_data 包含有效姿态角数据
       rt_kprintf("Yaw: %.2f°, Pitch: %.2f°, Roll: %.2f° | Age: %d ms\n",
                  imu_data.yaw,
                  imu_data.pitch,
                  imu_data.roll,
                  (int)age_ms);
   } else {
       rt_kprintf("[imu] Failed to get IMU data\n");
   }

    // 发送显示
    u8g2.sendBuffer();
}

//MSH_CMD_EXPORT(Desktop2_VCU, Desktop2_VCU);



void drawIconGroup(int base_x, const uint8_t *bitmap, const char *label) {
    for (int offset = -128; offset <= 128; offset += 128) {
        int draw_x = base_x + offset;
        if (draw_x >= -32 && draw_x <= 128) {
            u8g2.drawXBM(draw_x, 16, 32, 32, bitmap);
            u8g2.drawStr(draw_x + 4, 64, label);
        }
    }
}



