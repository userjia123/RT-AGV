/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-07-20     print       the first version
 */
#ifndef MY_APP_TASK_H_
#define MY_APP_TASK_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include "motor.h"



rt_err_t start_task_q(void);
rt_err_t start_task_w(void);
rt_err_t start_task_f(void);
rt_err_t emergency_stop(void) ;
#endif /* MY_APP_TASK_H_ */

