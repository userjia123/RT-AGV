/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-16     print       the first version
 */

#include "button.h"

#define key_1 GET_PIN(E,3)
#define key_2 GET_PIN(E,5)

/* 定义两个信号量，用于按键触发通知 */
static rt_sem_t key1_sem = RT_NULL;
static rt_sem_t key2_sem = RT_NULL;


//菜单2枚举
Desktop2_switch desktop2_switch = Desktop2_1;

void button_init(void){
    /* 设置按键为输入模式 */

    rt_pin_mode(key_1,PIN_MODE_INPUT);
    rt_pin_mode(key_2,PIN_MODE_INPUT);

    /* 创建信号量 */

    key1_sem = rt_sem_create("key1", 0, RT_IPC_FLAG_FIFO);
    key2_sem = rt_sem_create("key2", 0, RT_IPC_FLAG_FIFO);


    /* 绑定中断函数 */

    rt_pin_attach_irq(key_1,PIN_IRQ_MODE_FALLING,key_1_callback,RT_NULL);
    rt_pin_attach_irq(key_2,PIN_IRQ_MODE_FALLING,key_2_callback,RT_NULL);


    /* 使能中断 */

    rt_pin_irq_enable(key_1, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(key_2, PIN_IRQ_ENABLE);
}



static void button_thread_entry(void* p){

    int desktop=0;//默认主菜单  0主菜单，1设置菜单，2无人船信息菜单，3，控制菜单

    int key1_pressed = 0;  // 防止单键长按连发
    int key2_pressed = 0;

    //双击检测变量
    rt_tick_t key1_last_press = 0;          // 上一次 Key1 按下的时间
    rt_tick_t key2_last_press = 0;          // 上一次 Key2 按下的时间
    const rt_tick_t DOUBLE_CLICK_WINDOW = rt_tick_from_millisecond(300); // 300ms 内算双击


    while(1){

        int key1_down = 0;
        int key2_down = 0;

/* ****************************key1 *******************************/
        /* 等待任意一个按键信号量 */
        if(rt_sem_take(key1_sem, 0) == RT_EOK ){
            /*  消抖延时：等待 20~50ms，过滤机械抖动 */
            rt_thread_mdelay(30);

            /*  二次确认：再次读取引脚电平，确保仍是低电平（真按下） */
            if(rt_pin_read(key_1) == PIN_LOW){
                rt_kprintf("key_1 pressed\n");
                key1_down = 1;

                //记录当前时间
                rt_tick_t now = rt_tick_get();
                if(key1_last_press && (now - key1_last_press) < DOUBLE_CLICK_WINDOW)
                {
                    if(desktop != 0){
                        desktop = 0;
                        rt_kprintf("⬅️ 双击 Key2 返回主桌面\n");
                    }
                   key1_last_press = 0; // 清空，防止三连击误触发
                   rt_thread_mdelay(200); // 防抖
                   continue; // 跳过单击逻辑
                }
                else{
                    //单击：记录时间，等待可能的第二次点击
                   key1_last_press = now;
                }


                /*  等待按键释放，避免长按重复触发 */
                while(rt_pin_read(key_1) == PIN_LOW){
                    rt_thread_mdelay(10);
                }
            }
        }

/* ****************************key2 *******************************/

        if (rt_sem_take(key2_sem, 0) == RT_EOK)  // 非阻塞检查
            {
                rt_thread_mdelay(30);
                if (rt_pin_read(key_2) == PIN_LOW)
                {
                    rt_kprintf("key_2 pressed\n");
                    key2_down = 1;

                    //记录当前时间
                    rt_tick_t now = rt_tick_get();
                    if(key2_last_press && (now - key2_last_press) < DOUBLE_CLICK_WINDOW)
                    {
                        if(desktop != 0){
//                            desktop = 0;
//                            rt_kprintf("⬅️ 双击 Key2 返回主桌面\n");
                        }
                       key2_last_press = 0; // 清空，防止三连击误触发
                       rt_thread_mdelay(200); // 防抖
                       continue; // 跳过单击逻辑
                    }
                    else{
                        //单击：记录时间，等待可能的第二次点击
                       key2_last_press = now;
                    }

                    while (rt_pin_read(key_2) == PIN_LOW)
                    {
                        rt_thread_mdelay(10);
                    }
                }
            }

/* ****************************双按 *******************************/
//        if (key1_down && key2_down)
//               {
//                   if (desktop != 0)
//                   {
//                       desktop = 0;
//                       rt_kprintf("⬅️ 双键返回主桌面\n");
//                   }
//                   // 双键组合不触发单键功能，直接跳过
//                   rt_thread_mdelay(200); // 防止连发，加一点去抖延时
//                   continue;
//               }

/* ****************************单按key1 翻页 *******************************/
        if (key1_down)
             {
                 if (!key1_pressed) // 防长按连发
                 {
                     key1_pressed = 1;

                     if (desktop == 0)
                     {
                         Desktop1_direction += 42;

                         // 循环：-126 → -84 → -42 → 0 → 42 → 84 → 126 → -126...
                         if (Desktop1_direction > 126) Desktop1_direction = -126;
                         if (Desktop1_direction < -126) Desktop1_direction = 126;

                         rt_kprintf("🔄 翻页: %d\n", Desktop1_direction);
                     }
                     else if(desktop == 1){
                         desktop2_switch = static_cast<Desktop2_switch>((desktop2_switch+1)%Desktop2_Count);
                         Desktop2_SETdirection = desktop2_switch*16;

                     }
                 }
             }
             else
             {
                 key1_pressed = 0; // 松开后允许下次触发
             }

/* ****************************单按key2 确认 *******************************/
        if (key2_down)
                {
                    if (!key2_pressed)
                    {
                        key2_pressed = 1;

                        if (desktop == 0)
                        {
                            if (Desktop1_direction == 42 || Desktop1_direction == -84)
                            {
                                desktop = 1;
                                rt_kprintf("✅ 进入桌面1\n");
                            }
                            else if (Desktop1_direction == -42 || Desktop1_direction == 84)
                            {
                                desktop = 3;
                                rt_kprintf("✅ 进入桌面3\n");
                            }
                            else if (abs(Desktop1_direction) == 126 || Desktop1_direction == 0)
                            {
                                desktop = 2;
                                rt_kprintf("✅ 进入桌面2\n");
                            }
                        }
                        else if(desktop == 1){
                            //set中选项确实切换
                            switch(desktop2_switch){
                                case Desktop2_1:{
                                    fps_enabled = (fps_enabled == true)?false:true;
                                    break;
                                }
                                case Desktop2_2:{
                                    lidar_enabled = (lidar_enabled == true)?false:true;
                                    //执行雷达转速控制
                                    rt_pin_write(M, lidar_enabled);
                                    break;
                                }
                                case Desktop2_3:{
                                    current_mode = static_cast<control_mode_t>((current_mode + 1)%CONTROL_MODE_Count);
                                    //执行模式控制
                                    set_control_mode(current_mode);
                                    break;
                                }
                            }
                        }

                    }
                }
                else
                {
                    key2_pressed = 0;
                }

/* ****************************显示桌面 *******************************/
        switch (desktop)
              {
                  case 0:
                      Desktop1();
                      break;
                  case 1:
                      // 首次进入时重置位置（可选）
                          static int first_enter = 1;
                          if (first_enter) {
                              Desktop2_SETdirection = 0;  // 默认选中第一项
                              Desktop2_SETy = 16;
                              Desktop2_SETx = 0;
                              first_enter = 0;
                          }
                          Desktop2_SET(Desktop2_SETdirection);
                      break;
                  case 2:
                      Desktop2_USV();
                      break;
                  case 3:
                      Desktop2_VCU();
                      break;
              }

        rt_thread_mdelay(5);
    }

}

int app_1_button_thread_entry_init(void){

    testDrawProcess();
    button_init();
    rt_thread_t thread = rt_thread_create("button", button_thread_entry, NULL, 2048, 21, 20);
    if(thread != RT_NULL){
        rt_thread_startup(thread);
        rt_kprintf("[button] 新线程 button\n");
    }else{
        rt_kprintf("[button] 创建线程 button失败\n");
    }

    return RT_EOK;
}

INIT_APP_EXPORT(app_1_button_thread_entry_init);





void key_1_callback(void* args){
    rt_sem_release(key1_sem);
}

void key_2_callback(void* args){
    rt_sem_release(key2_sem);
}

