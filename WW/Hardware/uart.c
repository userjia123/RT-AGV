/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-25     print       the first version
 */
#include "uart.h"


static rt_device_t serial_2;                /* 串口设备句柄 */
struct serial_configure serial_2_config = RT_SERIAL_CONFIG_DEFAULT;  /* 初始化配置参数 */

struct rt_semaphore sem;

rt_size_t rx_len = 0;

//串口回调函数
rt_err_t rx_callback(rt_device_t dev,rt_size_t size){

    rx_len = size;
    rt_sem_release(&sem);
    return RT_EOK;
}

//小车控制函数
void smar_sepp(char* rx_buffer){
    if(rx_buffer[0] == 'B'){
                switch(rx_buffer[1]){
                case '0':  //停车
                    motor_v[0] = 0;
                    motor_v[1] = 0;
                    motor_v[2] = 0;
                    motor_v[3] = 0;
                    Motor_stop();
                    break;
                case '1':  //左转
                    motor_v[0] = 300;
                    motor_v[1] = 200;
                    motor_v[2] = 300;
                    motor_v[3] = 200;
                    Motor_left_turn();
                    break;
                case '2':  //右转
                    motor_v[0] = 200;
                    motor_v[1] = 300;
                    motor_v[2] = 200;
                    motor_v[3] = 300;
                    Motor_right_turn();
                    break;
                case '3':  //前进
                    motor_v[0] = 300;
                    motor_v[1] = 300;
                    motor_v[2] = 300;
                    motor_v[3] = 300;
                    Motor_advance();
                    break;
                case '4':  //后退
                    motor_v[0] = 300;
                    motor_v[1] = 300;
                    motor_v[2] = 300;
                    motor_v[3] = 300;
                    Motor_backward();
                    break;
                case '5':  //左上
                    Motor_Top_left();
                    break;
                case '6':  //左下
                    Motor_Bottom_left();
                    break;
                case '7':  //左平移
                    Motor_left_translate();
                    break;
                case '8': //右平移
                    Motor_right_translate();
                    break;
                case '9': //右上
                    Motor_Top_right();
                    break;
                case 'a': //右下
                    Motor_Bottom_right();
                    break;
                default:{
                    //Stopthecar();
                    }
                }

                return 1;
            }else{


                return 0;
            }


}


int uart_entery(void* p){
    //查找设备
    serial_2 = rt_device_find(SAMPLE_UART_NAME);
    if(serial_2 == RT_NULL){
        rt_kprintf("rt_device_find serial_2 eer");
    }
    //打开设备
    rt_err_t  uart_ret = rt_device_open(serial_2,RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_DMA_RX);

    //配置串口参数
    rt_device_control(serial_2, RT_DEVICE_CTRL_CONFIG, (void*)&serial_2_config);
    rt_device_write(serial_2, 0, "uart2 config ...", rt_strlen("uart2 config ..."));

    //打开串口中断接收
    rt_device_set_rx_indicate(serial_2, rx_callback);
    rt_sem_init(&sem,"rx_sem",0,RT_IPC_FLAG_FIFO);
    //接收数据
    char buff[20] = {0};
    rt_size_t len = 0;
    while(1){
        rt_sem_take(&sem, RT_WAITING_FOREVER);
        len = rt_device_read(serial_2, 0, buff, rx_len);
        buff[len] = '\0';
        smar_sepp(buff);
        rt_kprintf("buff:%s\n",buff);
    }
    return 0;
}

void uart_entery_init(void){
    rt_thread_t uart =  rt_thread_create("uart", uart_entery, NULL, 512, 19, 10);
    if(uart == RT_NULL){
        rt_kprintf("Ere uart");
    }
   rt_thread_startup(uart);

}
INIT_APP_EXPORT(uart_entery_init);
