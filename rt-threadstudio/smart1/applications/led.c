/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-11     print       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

#define LED_L GET_PIN(A,12)
#define LED_R GET_PIN(G,7)

int led_entery(void *param)
{
    while(1)
    {
        rt_pin_write(LED_L, 1);
        rt_thread_mdelay(1000);
        rt_pin_write(LED_L, 0);
        rt_thread_mdelay(1000);

        rt_pin_write(LED_R, 1);
        rt_thread_mdelay(1000);
        rt_pin_write(LED_R, 0);
        rt_thread_mdelay(1000);
    }
}

void led_entery_init()
{
    rt_pin_mode(LED_L, PIN_MODE_OUTPUT);
    rt_pin_mode(LED_R, PIN_MODE_OUTPUT);
    rt_thread_startup(rt_thread_create("led bling", led_entery, NULL, 512, 20, 10));
}
INIT_APP_EXPORT(led_entery_init);
