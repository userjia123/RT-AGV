#ifndef __SERIAL_H
#define __SERIAL_H

#include "usart.h"
#include <stdio.h>
#include <stdarg.h>
#include "OLED.h"
#include "Delay.h"   




void USART2_DMA_printf(const char *format, ...) ;
void websocket_tx(void);
void websocket_rx(void);
#endif

