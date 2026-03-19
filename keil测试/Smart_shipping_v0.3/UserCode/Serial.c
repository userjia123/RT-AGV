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


/* ********************************************************--websocket--****************************************************** */
#define RX_BUFFER_SIZE 4 //接收最长大小
uint8_t websocket_rt[RX_BUFFER_SIZE];//接收缓冲区
volatile uint8_t dataReceivedFlag = 0;//数据接收完成标志


void websocket_tx(void){
	//发送数据
	int8_t num =10;
	while(num--){
		USART2_DMA_printf("{\"type\":\"processing\",\"progress\":56,\"status\":\"Running\"}\r\n");
		Delay_s(1);

		USART2_DMA_printf("{\"type\":\"transport\",\"location\":\"A\",\"status\":\"Running\",\"task\":\"B\"}\r\n");
		Delay_s(1);

		USART2_DMA_printf("{\"type\":\"material\",\"location\":1000,\"status\":\"500\"}\r\n");
		Delay_s(1);

		USART2_DMA_printf("{\"type\":\"inventory\",\"location\":2000,\"status\":\"300\"}\r\n");
		Delay_s(1);
	}
		

	
}

void websocket_rx(void){
	
	HAL_UART_Receive_DMA(&huart2,websocket_rt,RX_BUFFER_SIZE);
	
}




