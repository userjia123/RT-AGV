#include "Serial.h"

// 发送缓冲区（环形缓冲区）
#define TX_BUFFER_SIZE 256
static uint8_t UartTxBuf[TX_BUFFER_SIZE];
uint16_t tx_head = 0, tx_tail = 0;
volatile uint8_t dma_busy = 0; // 标记DMA是否在传输

// 重定向printf
int fputc(int ch, FILE *fp) {
    // 将字符追加到缓冲区
    if (!dma_busy && (tx_head + 1) % TX_BUFFER_SIZE != tx_tail) {
        UartTxBuf[tx_head] = ch;
        tx_head = (tx_head + 1) % TX_BUFFER_SIZE;

        // 缓冲区满或遇到换行符时触发DMA发送
        if (tx_head == (tx_tail + TX_BUFFER_SIZE - 1) % TX_BUFFER_SIZE || ch == '\n') {
            dma_busy = 1;
            HAL_UART_Transmit_DMA(&huart2, &UartTxBuf[tx_tail], tx_head - tx_tail);
        }
    }
    return ch;
}

// 带格式的printf
void USART2_DMA_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    uint16_t len = vsnprintf((char*)UartTxBuf, TX_BUFFER_SIZE, format, args);
    va_end(args);

    // 等待DMA空闲
    while (dma_busy);
    
    // 直接触发DMA发送
    dma_busy = 1;
    HAL_UART_Transmit_DMA(&huart2, UartTxBuf, len);
}

//void websocket(void){
//	//发送数据
//  char json_data[128];
//  int progress = 50;  // 示例进度值
//  snprintf(json_data, sizeof(json_data), 
//    "{\"type\":\"processing\",\"progress\":%d,\"status\":\"运行中\"}\r\n",
//    progress);

//  // 发送数据长度
//  char cipsend_cmd[64];
//  snprintf(cipsend_cmd, sizeof(cipsend_cmd), "AT+CIPSEND=%d\r\n", strlen(json_data));
//  ESP_SendCommand(cipsend_cmd);
//  HAL_Delay(1000);

//  // 发送实际数据
//  ESP_SendCommand(json_data);
//  HAL_Delay(1000);
//	
//}




