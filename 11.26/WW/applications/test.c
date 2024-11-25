/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-22     print       the first version
 */

// 这个文件给你演示一下
#include <rtthread.h>

int test(int argc,char**argv)
{
    int i = 0;
    for(i = 0;i < argc;++i)
        rt_kprintf("%s ",argv[i]);
    rt_kprintf("\n");

}
MSH_CMD_EXPORT(test,test function);

// pid p i d
//led_red on/off
