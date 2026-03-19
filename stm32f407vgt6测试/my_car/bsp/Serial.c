#include "Serial.h"

// 发送缓冲区（环形缓冲区）USART1
#define TX_BUFFER_SIZE 256
static uint8_t UartTxBuf[TX_BUFFER_SIZE];
uint16_t tx_head = 0, tx_tail = 0;
volatile uint8_t dma_busy = 0; // 标记DMA是否在传输

// 重定向printf
int fputc(int ch, FILE *fp) {
        if (!dma_busy && (tx_head + 1) % TX_BUFFER_SIZE != tx_tail) {
            UartTxBuf[tx_head] = ch;
            tx_head = (tx_head + 1) % TX_BUFFER_SIZE;
            if (tx_head == (tx_tail + TX_BUFFER_SIZE - 1) % TX_BUFFER_SIZE || ch == '\n') {
                dma_busy = 1;
                HAL_UART_Transmit_DMA(&huart1, &UartTxBuf[tx_tail], tx_head - tx_tail);
            }
        }
    
    return ch;
}
// 带格式的printf
void USART1_DMA_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    uint16_t len = vsnprintf((char*)UartTxBuf, TX_BUFFER_SIZE, format, args);
    va_end(args);

    // 检查溢出
    if (len < 0 || len >= TX_BUFFER_SIZE) {
        return; // 或者记录错误
    }

    // 等待DMA空闲
    while (dma_busy);
    
    // 重置缓冲区指针
    tx_tail = 0;
    tx_head = len;
    
    // 触发DMA发送
    dma_busy = 1;
    HAL_UART_Transmit_DMA(&huart1, UartTxBuf, tx_head);
}


/*
*********************************************************************************************************
*	函 数 名: HAL_UART_TxCpltCallback
*	功能说明: DMA传输完成回调函数  UART2--WiFi    UART7--蓝牙
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart1) {
        // 清空已发送的数据
        tx_tail = tx_head;
        dma_busy = 0;
    }
	 
}

