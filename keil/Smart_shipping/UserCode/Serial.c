/*
*********************************************************************************************************
*
*	模块名称 : HC-08蓝牙模块
*	文件名称 : Serial.c
*	版    本 : V1.1
*	说    明 :串口通信
*
*  
*********************************************************************************************************
*/

#include "Serial.h"
#include <stdio.h>
#include <stdarg.h>

//缓存数组
char rx7_buffer[2];
char rx2_buffer[2];
volatile uint8_t tx_complete = 1; //传输完成标志
static uint8_t UartTxBuf[256]; // 发送缓冲区

//重定向printf
int fputc(int ch,FILE *fp){
	if(tx_complete){
		tx_complete = 0;
		HAL_UART_Transmit_DMA(&huart7,(uint8_t*)&ch,1);
		HAL_Delay(1);
		tx_complete = 1;
	}
	return ch;
}

void USART7_DMA_printf(const char *format,...)
{
	uint16_t len;
	va_list args;	
	va_start(args,format);
	len = vsnprintf((char*)UartTxBuf,sizeof(UartTxBuf)+1,(char*)format,args);
	va_end(args);
	HAL_UART_Transmit_DMA(&huart7, UartTxBuf, len);
}




void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart7) {
//		HAL_UART_Transmit_DMA(&huart7,(uint8_t*)rx_buffer,sizeof(rx_buffer));
//		printf("%s",rx_buffer);
     
		if(tx_complete){
			// 重新启动DMA接收下一个数据包
			HAL_UART_Receive_DMA(&huart7, (uint8_t*)rx7_buffer, sizeof(rx7_buffer));
		}
       
    }
	
	 if (huart == &huart2) {

			if(rx2_buffer[0] == 'G'){
				switch(rx2_buffer[1]){
					case'0':
						LED_R_ON_OFF(0);
					break;
					case'1':
						LED_R_ON_OFF(1);
					break;
					case'2':
						LED_L_ON_OFF(0);
					break;
					case'3':
						LED_L_ON_OFF(1);
					break;
				}
				
			}
		
			// 重新启动DMA接收下一个数据包
			HAL_UART_Receive_DMA(&huart2, (uint8_t*)rx2_buffer, sizeof(rx2_buffer));
    }
}



void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart7) {
        // 在传输完成后设置传输完成标志
		USART7_DMA_printf("%s",rx2_buffer);
        tx_complete = 1;
    }
}



