/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-02     print       the first version
 * 2025-07-23     assistant   code optimization
 */

#include "my_encoder.h"

/* 编码器设备名称定义 */
#define PULSE_ENCODER_DEV_NAME_3    "pulse3"
#define PULSE_ENCODER_DEV_NAME_4    "pulse4"
#define PULSE_ENCODER_DEV_NAME_5    "pulse5"
#define PULSE_ENCODER_DEV_NAME_8    "pulse8"

/* 编码器参数定义 */
#define WHEEL_DIAMETER_MM           60      // 轮胎直径(mm)
#define ENCODER_LINES               330     // 编码器线数（脉冲/转）
#define SAMPLE_INTERVAL_MS          10      // 采样时间间隔(ms) - 从50ms改为10ms
#define ENCODER_MULTIPLIER          4       // 编码器倍频系数（A相B相正交4倍频）
#define MM_TO_M_FACTOR              1000.0f // mm转m的系数
#define MS_TO_S_FACTOR              1000.0f // ms转s的系数
#define PI                          3.1416f

/* 数据保护和同步 */
static rt_mutex_t encoder_data_mutex = RT_NULL;
static rt_bool_t encoder_running = RT_FALSE;

/* 全局变量 */
static rt_int32_t count_3 = 0;
static rt_int32_t count_4 = 0;
static rt_int32_t count_5 = 0;
static rt_int32_t count_8 = 0;

static float speed_1 = 0.0f;
static float speed_2 = 0.0f;
static float speed_3 = 0.0f;
static float speed_4 = 0.0f;

/* 数据有效性检查 */
typedef struct {
    Encoder_SpeedData data; //速度数据包
    rt_tick_t timestamp;   //数据包的时间戳
    rt_uint32_t sequence; //数据包的序列号
    rt_bool_t valid;     //数据包的有效性标志
} encoder_data_packet_t;

static encoder_data_packet_t latest_encoder_packet = {0};
static rt_uint32_t data_sequence = 0;

/* 编码器设备句柄结构体 */
typedef struct {
    rt_device_t dev_3;
    rt_device_t dev_4;
    rt_device_t dev_5;
    rt_device_t dev_8;
} encoder_devices_t;

/**
 * @brief 计算轮速（优化版本，处理小采样间隔）
 * @param count 编码器计数值（采样间隔内的脉冲数）
 * @return 速度值(m/s)
 */
static float calculate_speed_optimized(rt_int32_t count)
{
    /*
     * 由于采样间隔缩短为10ms，需要调整计算公式
     * 速度(m/s) = (脉冲数 × 轮胎周长(mm) × 1000ms/s) / (每转脉冲数 × 采样间隔(ms) × 1000mm/m)
     */

    float pulses_per_revolution = ENCODER_LINES * ENCODER_MULTIPLIER;  // 每转脉冲数：330*4=1320
    float wheel_circumference_mm = PI * WHEEL_DIAMETER_MM;             // 轮胎周长：π*60≈188.5mm

    // 避免除零错误
    if (pulses_per_revolution == 0 || SAMPLE_INTERVAL_MS == 0) {
        return 0.0f;
    }

    float speed = (count * wheel_circumference_mm * MS_TO_S_FACTOR) /
                  (pulses_per_revolution * SAMPLE_INTERVAL_MS * MM_TO_M_FACTOR);

    // 速度合理性检查（假设最大速度5m/s）
    if (speed > 5.0f || speed < -5.0f) {
        rt_kprintf("[ENCODER] 异常速度值: %.2f m/s (count=%d)\n", speed, count);
        return 0.0f;
    }

    return speed;
}

/**
 * @brief 数据有效性检查
 */
static rt_bool_t validate_encoder_data(Encoder_SpeedData *data)
{
    // 检查NaN和无穷大
    if (isnan(data->M1) || isnan(data->M2) || isnan(data->M3) || isnan(data->M4) ||
        isinf(data->M1) || isinf(data->M2) || isinf(data->M3) || isinf(data->M4)) {
        return RT_FALSE;
    }

    // 检查速度范围（根据你的电机最大速度调整）
    float max_speed = 4.0f;
    if (fabs(data->M1) > max_speed || fabs(data->M2) > max_speed ||
        fabs(data->M3) > max_speed || fabs(data->M4) > max_speed) {
        return RT_FALSE;
    }

    return RT_TRUE;
}

/**
 * @brief 初始化编码器设备
 */
static rt_err_t init_encoder_devices(encoder_devices_t *encoders)
{
    rt_err_t ret = RT_EOK;

    /* 查找编码器设备 */
    encoders->dev_3 = rt_device_find(PULSE_ENCODER_DEV_NAME_3);
    encoders->dev_4 = rt_device_find(PULSE_ENCODER_DEV_NAME_4);
    encoders->dev_5 = rt_device_find(PULSE_ENCODER_DEV_NAME_5);
    encoders->dev_8 = rt_device_find(PULSE_ENCODER_DEV_NAME_8);

    if (!encoders->dev_3 || !encoders->dev_4 || !encoders->dev_5 || !encoders->dev_8) {
        rt_kprintf("[ENCODER] 编码器设备查找失败\n");
        return RT_ERROR;
    }

    /* 打开编码器设备 */
    if (rt_device_open(encoders->dev_3, RT_DEVICE_OFLAG_RDONLY) != RT_EOK ||
        rt_device_open(encoders->dev_4, RT_DEVICE_OFLAG_RDONLY) != RT_EOK ||
        rt_device_open(encoders->dev_5, RT_DEVICE_OFLAG_RDONLY) != RT_EOK ||
        rt_device_open(encoders->dev_8, RT_DEVICE_OFLAG_RDONLY) != RT_EOK) {
        rt_kprintf("[ENCODER] 编码器设备打开失败\n");
        return RT_ERROR;
    }

    rt_kprintf("[ENCODER] 所有编码器设备初始化成功\n");
    return RT_EOK;
}


static void clear_all_encoders(encoder_devices_t *encoders);
/**
 * @brief 同步读取所有编码器数据
 */
static rt_bool_t read_all_encoders_sync(encoder_devices_t *encoders)
{
    rt_bool_t success = RT_TRUE;

    // 尽可能快速连续读取，减少时间差
    if (rt_device_read(encoders->dev_3, 0, &count_3, 1) != 1) success = RT_FALSE;
    if (rt_device_read(encoders->dev_4, 0, &count_4, 1) != 1) success = RT_FALSE;
    if (rt_device_read(encoders->dev_5, 0, &count_5, 1) != 1) success = RT_FALSE;
    if (rt_device_read(encoders->dev_8, 0, &count_8, 1) != 1) success = RT_FALSE;

    // 立即清零计数器
       clear_all_encoders(encoders);


    return success;
}


/**
 * @brief 清空所有编码器计数值
 */
static void clear_all_encoders(encoder_devices_t *encoders)
{
    rt_device_control(encoders->dev_3, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
    rt_device_control(encoders->dev_4, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
    rt_device_control(encoders->dev_5, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
    rt_device_control(encoders->dev_8, PULSE_ENCODER_CMD_CLEAR_COUNT, RT_NULL);
}

/**
 * @brief 编码器线程入口函数（优化版本）
 */
static void encoder_entry_optimized(void *param)
{
    encoder_devices_t encoders = {0};
    Encoder_SpeedData speed_data;
    rt_tick_t last_time = rt_tick_get();
    rt_uint32_t cycle_count = 0;
    rt_uint32_t error_count = 0;

    /* 初始化编码器设备 */
    if (init_encoder_devices(&encoders) != RT_EOK) {
        rt_kprintf("[ENCODER] 编码器初始化失败，线程退出\n");
        return;
    }

    rt_kprintf("[ENCODER] 编码器线程启动 (周期:%dms)\n", SAMPLE_INTERVAL_MS);
    encoder_running = RT_TRUE;

    /* 主循环 - 使用精确定时 */
    while (encoder_running) {
        // 精确的周期控制
        rt_thread_delay_until(&last_time, rt_tick_from_millisecond(SAMPLE_INTERVAL_MS));
        cycle_count++;

        /* 同步读取所有编码器数据 */
        if (!read_all_encoders_sync(&encoders)) {
            error_count++;
            if (error_count > 10) {
                rt_kprintf("[ENCODER] 连续读取失败，跳过本次采样\n");
                error_count = 0;
            }
            continue;
        } else {
            error_count = 0;
        }

        /* 计算速度 */
        speed_1 = calculate_speed_optimized(count_3);
        speed_2 = calculate_speed_optimized(count_4);
        speed_3 = calculate_speed_optimized(count_5);
        speed_4 = calculate_speed_optimized(count_8);

        /* 清空编码器计数值 */
        clear_all_encoders(&encoders);

        /* 准备发送数据 */
        speed_data.M1 = speed_1;
        speed_data.M2 = speed_2;
        speed_data.M3 = speed_3;
        speed_data.M4 = speed_4;

        /* 数据有效性检查 */
        if (!validate_encoder_data(&speed_data)) {
            rt_kprintf("[ENCODER] 数据无效，跳过发送\n");
            continue;
        }

        /* 使用互斥锁保护数据更新 */
        rt_mutex_take(encoder_data_mutex, RT_WAITING_FOREVER);

        latest_encoder_packet.data = speed_data;
        latest_encoder_packet.timestamp = rt_tick_get();
        latest_encoder_packet.sequence = ++data_sequence;
        latest_encoder_packet.valid = RT_TRUE;

        rt_mutex_release(encoder_data_mutex);

        /* 发送到消息队列（非阻塞） */
        if (rt_mq_send(encoder_mq, &speed_data, sizeof(Encoder_SpeedData)) != RT_EOK) {
            // 消息队列满时，不阻塞编码器线程
            static rt_uint32_t mq_full_count = 0;
            if (++mq_full_count % 50 == 0) {
                //rt_kprintf("[ENCODER] 消息队列满 (已丢弃%d次)\n", mq_full_count);   //调试用
            }
        }

        /* 释放信号量 */
        rt_sem_release(encoder_sem);

        /* 每1秒打印一次状态 调试*/
//        if (cycle_count % (1000/SAMPLE_INTERVAL_MS) == 0) {
//            rt_kprintf("[ENCODER] 速度[%.3f, %.3f, %.3f, %.3f] 计数[%d, %d, %d, %d]\n",
//                      speed_1, speed_2, speed_3, speed_4,
//                      count_3, count_4, count_5, count_8);
//        }
    }

    /* 清理资源 */
    rt_device_close(encoders.dev_3);
    rt_device_close(encoders.dev_4);
    rt_device_close(encoders.dev_5);
    rt_device_close(encoders.dev_8);

    rt_kprintf("[ENCODER] 编码器线程退出\n");
}

/**
 * @brief 获取最新编码器数据（供PID控制使用）
 */
rt_bool_t get_latest_encoder_data_safe(Encoder_SpeedData *data, rt_tick_t *age_ms)
{
    rt_mutex_take(encoder_data_mutex, RT_WAITING_FOREVER);

    if (!latest_encoder_packet.valid) {
        rt_mutex_release(encoder_data_mutex);
        return RT_FALSE;
    }

    *data = latest_encoder_packet.data;
    *age_ms = rt_tick_get() - latest_encoder_packet.timestamp;

    rt_mutex_release(encoder_data_mutex);
    return RT_TRUE;
}

/**
 * @brief 编码器模块初始化函数（优化版本）
 */
int encoder_entry_init_optimized(void)
{
    rt_thread_t thread;

    /* 创建互斥锁 */
    encoder_data_mutex = rt_mutex_create("enc_mutex", RT_IPC_FLAG_FIFO);
    if (encoder_data_mutex == RT_NULL) {
        rt_kprintf("[ENCODER] 创建互斥锁失败\n");
        return RT_ERROR;
    }

    /* 创建编码器线程 - 提高优先级确保实时性 */
    thread = rt_thread_create("encoder",
                             encoder_entry_optimized,
                             RT_NULL,
                             1024,    // 栈大小
                             12,      // 优先级提高到12（比PID的15高）
                             10);     // 时间片

    if (thread != RT_NULL) {
        rt_thread_startup(thread);
        rt_kprintf("[ENCODER] 优化编码器线程创建成功 (周期:%dms)\n", SAMPLE_INTERVAL_MS);
    } else {
        rt_kprintf("[ENCODER] 创建编码器线程失败\n");
        rt_mutex_delete(encoder_data_mutex);
        return RT_ERROR;
    }

    return RT_EOK;
}

/**
 * @brief 动态调整编码器采样周期
 */
void set_encoder_sample_period(int period_ms)
{
    if (period_ms < 5 || period_ms > 100) {
        rt_kprintf("[ENCODER] 采样周期范围：5-100ms\n");
        return;
    }

    rt_kprintf("[ENCODER] 采样周期调整为: %dms\n", period_ms);
    // 注意：这里需要重新编译才能生效，或者使用全局变量
}

/**
 * @brief 获取编码器状态
 */
void get_encoder_status(void)
{
    rt_mutex_take(encoder_data_mutex, RT_WAITING_FOREVER);

    rt_kprintf("=== 编码器状态 ===\n");
    rt_kprintf("采样周期: %dms\n", SAMPLE_INTERVAL_MS);
    rt_kprintf("数据序号: %d\n", latest_encoder_packet.sequence);
    rt_kprintf("数据年龄: %dms\n", (int)(rt_tick_get() - latest_encoder_packet.timestamp));
    rt_kprintf("当前速度: [%.3f, %.3f, %.3f, %.3f] m/s\n",
              latest_encoder_packet.data.M1, latest_encoder_packet.data.M2,
              latest_encoder_packet.data.M3, latest_encoder_packet.data.M4);

    rt_mutex_release(encoder_data_mutex);
}

/* MSH命令 */
int cmd_encoder_status(int argc, char **argv)
{
    get_encoder_status();
    return 0;
}

MSH_CMD_EXPORT(cmd_encoder_status, encoder_status);

INIT_APP_EXPORT(encoder_entry_init_optimized);
