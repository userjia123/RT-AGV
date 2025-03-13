#ifndef __SERIAL_H
#define __SERIAL_H

#include "usart.h"
#include <stdio.h>
#include <stdarg.h>
#include "OLED.h"

void USART2_DMA_printf(const char *format, ...) ;

#endif

