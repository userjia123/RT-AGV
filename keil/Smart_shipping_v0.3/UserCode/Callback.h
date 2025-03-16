#ifndef __CALLBACK_H
#define __CALLBACK_H



#include "main.h"
#include "usart.h"
#include "Serial.h"

#include <string.h>


// 宏定义
#define RX_BUFFER_SIZE 4

// 全局变量声明
extern uint8_t websocket_rt[RX_BUFFER_SIZE]; // 数组大小必须与定义一致
extern volatile uint8_t dataReceivedFlag;

#endif
