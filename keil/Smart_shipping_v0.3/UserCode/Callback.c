#include "Callback.h"



// DMA传输完成回调函数
extern uint16_t  tx_head,tx_tail ;
extern volatile uint8_t dma_busy ; 
// DMA传输完成回调函数
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart2) {
        // 清空已发送的数据
        tx_tail = tx_head;
        dma_busy = 0;
    }
}




// DMA接收完成回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
   
}
