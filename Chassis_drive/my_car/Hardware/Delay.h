#ifndef __DELAY_H
#define __DELAY_H

#include "Delay.h"
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <stdint.h>

void Delay_us(uint32_t us);
void Delay_ms(uint32_t ms);
void Delay_s(uint32_t s);

#endif
