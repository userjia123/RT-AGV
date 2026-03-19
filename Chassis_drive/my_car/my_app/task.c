
#include "task.h"

// 任务命令队列
static rt_mq_t task_queue;
static rt_thread_t task_worker_thread;
static rt_bool_t task_running = RT_FALSE;

// 任务命令定义
typedef enum {
    TASK_CMD_Q = 'q',
    TASK_CMD_W = 'w',
    TASK_CMD_F = 'f',
    TASK_CMD_STOP = 's'
} task_cmd_t;

// 简单的延时执行函数
void execute_with_delay(void (*action)(void), double seconds) {
    if (action) action();
    rt_thread_mdelay(seconds * 1000);
}

// 测试执行函数
//void execute_task_q(void) {
//    rt_kprintf("Starting Task Q...\n");
//
//
//    // 右转2s
//    rt_kprintf("Turning right for 2s\n");
//    execute_with_delay(pivot_turn_right, 0.9);
//
//
//
//    motor_stop();
//    rt_kprintf("Task Q completed!\n");
//}



// 任务Q执行函数
void execute_task_q(void) {
    rt_kprintf("Starting Task Q...\n");

    // 前进3s
    rt_kprintf("Moving forward for 3s\n");
    execute_with_delay(move_forward, 3);

    // 右平移4s
    rt_kprintf("Moving right for 4s\n");
    execute_with_delay(move_right, 4);

    // 前进2s
    rt_kprintf("Moving forward for 2s\n");
    execute_with_delay(move_forward, 2);

    // 右转2s
    rt_kprintf("Turning right for 0.9s\n");
    execute_with_delay(pivot_turn_right, 0.9);

    // 停车2s
    rt_kprintf("Stopping for 2s\n");
    execute_with_delay(motor_stop, 2);

    // 返回原点
    rt_kprintf("Returning to origin...\n");
    execute_with_delay(pivot_turn_left, 0.9);   // 恢复朝向
    execute_with_delay(move_backward, 2);     // 后退
    execute_with_delay(move_left, 4);         // 左移
    execute_with_delay(move_backward, 3);     // 后退

    motor_stop();
    rt_kprintf("Task Q completed!\n");
}

// 任务W执行函数
void execute_task_w(void) {
    rt_kprintf("Starting Task W...\n");

    // 前进3s
    rt_kprintf("Moving forward for 3s\n");
    execute_with_delay(move_forward, 3);

    // 左平移3s
    rt_kprintf("Moving left for 3s\n");
    execute_with_delay(move_left, 3);

    // 前进2s
    rt_kprintf("Moving forward for 2s\n");
    execute_with_delay(move_forward, 2);

    // 右转2s
    rt_kprintf("Turning right for 0.9s\n");
    execute_with_delay(pivot_turn_right, 0.9);

    // 停车2s
    rt_kprintf("Stopping for 2s\n");
    execute_with_delay(motor_stop, 2);

    // 返回原点
    rt_kprintf("Returning to origin...\n");
    execute_with_delay(pivot_turn_left, 0.9);   // 恢复朝向
    execute_with_delay(move_backward, 2);     // 后退
    execute_with_delay(move_right, 3);        // 右移
    execute_with_delay(move_backward, 3);     // 后退

    motor_stop();
    rt_kprintf("Task W completed!\n");
}

// 任务F执行函数
void execute_task_f(void) {
    rt_kprintf("Starting Task F...\n");

    // 前进3s
    rt_kprintf("Moving forward for 3s\n");
    execute_with_delay(move_forward, 3);

    // 右转2s
    rt_kprintf("Turning right for 0.9s\n");
    execute_with_delay(pivot_turn_right, 0.9);

    // 后退2s
    rt_kprintf("Moving backward for 2s\n");
    execute_with_delay(move_backward, 2);

    // 停车2s
    rt_kprintf("Stopping for 2s\n");
    execute_with_delay(motor_stop, 2);

    // 返回原点
    rt_kprintf("Returning to origin...\n");
    execute_with_delay(move_forward, 2);      // 前进
    execute_with_delay(pivot_turn_left, 0.9);   // 恢复朝向
    execute_with_delay(move_backward, 3);     // 后退

    motor_stop();
    rt_kprintf("Task F completed!\n");
}

// 任务工作线程
void task_worker_thread_entry(void *parameter) {
    task_cmd_t cmd;
    rt_err_t result;

    while (1) {
        // 等待任务命令
        result = rt_mq_recv(task_queue, &cmd, sizeof(cmd), RT_WAITING_FOREVER);

        if (result == RT_EOK) {
            // 检查是否有任务正在运行
            if (task_running && cmd != TASK_CMD_STOP) {
                rt_kprintf("Task is already running! Use 's' to stop.\n");
                continue;
            }

            switch (cmd) {
                case TASK_CMD_Q:
                    task_running = RT_TRUE;
                    execute_task_q();
                    task_running = RT_FALSE;
                    break;

                case TASK_CMD_W:
                    task_running = RT_TRUE;
                    execute_task_w();
                    task_running = RT_FALSE;
                    break;

                case TASK_CMD_F:
                    task_running = RT_TRUE;
                    execute_task_f();
                    task_running = RT_FALSE;
                    break;

                case TASK_CMD_STOP:
                    rt_kprintf("Emergency stop!\n");
                    motor_stop();
                    task_running = RT_FALSE;
                    break;

                default:
                    rt_kprintf("Unknown command: %c\n", cmd);
                    break;
            }
        }
    }
}

// 初始化任务系统
int car_task_system_init(void) {
    // 创建消息队列
    task_queue = rt_mq_create("task_queue", sizeof(task_cmd_t), 10, RT_IPC_FLAG_FIFO);
    if (task_queue == RT_NULL) {
        rt_kprintf("Failed to create task queue!\n");
        return -1;
    }

    // 创建工作线程
    task_worker_thread = rt_thread_create("task_worker",
                                          task_worker_thread_entry,
                                          RT_NULL,
                                          2048,
                                          RT_THREAD_PRIORITY_MAX / 2,
                                          10);

    if (task_worker_thread == RT_NULL) {
        rt_kprintf("Failed to create task worker thread!\n");
        rt_mq_delete(task_queue);
        return -1;
    }

    // 启动工作线程
    rt_thread_startup(task_worker_thread);

    rt_kprintf("Car task system initialized successfully!\n");
    return 0;
}

// ISR安全的任务启动函数（在你的串口中断回调中调用这些函数）
rt_err_t start_task_q(void) {
    task_cmd_t cmd = TASK_CMD_Q;
    return rt_mq_send(task_queue, &cmd, sizeof(cmd));
}

rt_err_t start_task_w(void) {
    task_cmd_t cmd = TASK_CMD_W;
    return rt_mq_send(task_queue, &cmd, sizeof(cmd));
}

rt_err_t start_task_f(void) {
    task_cmd_t cmd = TASK_CMD_F;
    return rt_mq_send(task_queue, &cmd, sizeof(cmd));
}

rt_err_t emergency_stop(void) {
    task_cmd_t cmd = TASK_CMD_STOP;
    return rt_mq_send(task_queue, &cmd, sizeof(cmd));
}

// 获取任务状态
rt_bool_t is_task_running(void) {
    return task_running;
}

// 导出到MSH命令行
MSH_CMD_EXPORT(car_task_system_init, Initialize car task system);
//INIT_APP_EXPORT(car_task_system_init);
