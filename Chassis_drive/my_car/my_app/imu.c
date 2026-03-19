/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-04     print       the first version (fixed)
 */

#include "imu.h"
#include "math.h"
#include "sensor_inven_mpu6xxx.h"



//定义设备
#define SAMPLE_SENSOR_gyro_mpu       "gyro_mpu"  /* 陀螺仪传感器设备名称 */
#define SAMPLE_SENSOR_NAME       "acce_mpu"  /* 加速度计传感器设备名称 */
#define SAMPLE_SENSOR_mag_mpu "mag_mpu"  /* 磁力计传感器设备名称 */

// 关键参数定义
#define DT 0.02f          // 20ms 采样周期 (0.02秒)
#define ALPHA 0.90f       // 互补滤波系数 (pitch/roll)
#define ALPHA_YAW 0.95f   // 互补滤波系数 (yaw)
#define M_PI 3.1415926f

//imu数据
static float ax,ay,az;    // 加速度计(单位:g)
static float gx,gy,gz;    // 陀螺仪(单位:°/s)
static float mx,my,mz;    // 磁力计(单位:G)
static float temp;        // 温度(单位:°C)

//欧拉角
static float yaw,pitch,roll;      // 最终欧拉角 (°)
static float pitch_g,roll_g,yaw_g; // 陀螺仪积分角度
static float pitch_a,roll_a;      // 加速度计静态角度
static float yaw_mag;              // 磁力计航向角

//校准
static float mx_offset = 0; // 磁力计硬铁校准
static float my_offset = 0;
static float mz_offset = 0;

float dynamic_bias_z = 0.0f; // 陀螺仪Z轴动态偏置

//数据保护和同步
rt_mutex_t imu_data_mutex = RT_NULL;
rt_bool_t imu_running = RT_FALSE;

/* 数据有效性检查 */
static imu_data_packet_t latest_imu_packet = {0};
static rt_uint32_t data_sequence = 0;


//设备初始化
int rt_hw_mpu6xxx_port(void)
{
    struct rt_sensor_config cfg;
    cfg.intf.dev_name = "i2c2";
    cfg.intf.user_data = (void *)MPU6XXX_ADDR_DEFAULT;
    cfg.irq_pin.pin = RT_PIN_NONE;

    rt_hw_mpu6xxx_init("mpu", &cfg);
    return 0;
}

/*
 * 修正后的IMU姿态融合算法
 * 主要改进：
 * 1. 统一坐标系
 * 2. 正确的互补滤波实现
 * 3. 磁力计倾斜补偿使用融合角度
 */

/*
 * 从0°开始的IMU姿态融合算法
 * 启动时将当前姿态设为参考基准(0°)
 */

// 添加偏移量变量
static float yaw_offset = 0.0f;     // 航向偏移
static float pitch_offset = 0.0f;   // 俯仰偏移
static float roll_offset = 0.0f;    // 横滚偏移

static void imu_entery(void* param)
{


    /*查找设备*/
    rt_device_t dev_gyro_mpu = rt_device_find(SAMPLE_SENSOR_gyro_mpu);
    rt_device_t dev_acce_mpu = rt_device_find(SAMPLE_SENSOR_NAME);
    rt_device_t dev_mag_mpu = rt_device_find(SAMPLE_SENSOR_mag_mpu);


    if (!dev_gyro_mpu || !dev_acce_mpu || !dev_mag_mpu) {
        rt_kprintf("[imu] Sensor device not found!\n");
        return;
    }

    /*打开设备*/
    rt_device_open(dev_gyro_mpu, RT_DEVICE_FLAG_RDONLY);
    rt_device_open(dev_acce_mpu, RT_DEVICE_FLAG_RDONLY);
    rt_device_open(dev_mag_mpu, RT_DEVICE_FLAG_RDONLY);

    // 从0°开始（已经在校准时设置了偏移量）
    yaw = pitch = roll = 0.0f;

    //rt_kprintf("[imu] Sensors initialized - Starting from 0°\n");

    /* 当前数据 */
    Imu_Data imu_data = {0};  //imu数据结构

    rt_tick_t last_time = rt_tick_get();    //获取当前时间
    imu_running = RT_TRUE;
    while (imu_running) {

        //精确控制
        rt_thread_delay_until(&last_time, rt_tick_from_millisecond(20));


        /* 1. 读取陀螺仪数据 */
        struct rt_sensor_data data_gyro;
        if (rt_device_read(dev_gyro_mpu, 0, &data_gyro, 1) == 1) {
            gx = (data_gyro.data.gyro.x / 1000.0f);
            gy = (data_gyro.data.gyro.y / 1000.0f);
            gz = (data_gyro.data.gyro.z / 1000.0f) - dynamic_bias_z;
        }

        /* 2. 读取加速度计数据 */
        struct rt_sensor_data data_acce;
        if (rt_device_read(dev_acce_mpu, 0, &data_acce, 1) == 1) {
            ax = (data_acce.data.acce.x / 1000.0f);
            ay = (data_acce.data.acce.y / 1000.0f);
            az = data_acce.data.acce.z / 1000.0f;

            // 计算原始角度后减去偏移量
            float raw_pitch = atan2f(-ax, sqrtf(ay*ay + az*az)) * 180.0f / M_PI;
            float raw_roll  = atan2f(ay, az) * 180.0f / M_PI;

            pitch_a = raw_pitch - pitch_offset;
            roll_a  = raw_roll - roll_offset;
        }

        /* 3. 读取磁力计数据 */
        struct rt_sensor_data data_mag;
        if (rt_device_read(dev_mag_mpu, 0, &data_mag, 1) == 1) {
            mx = (data_mag.data.mag.x / 1000.0f);
            my = (data_mag.data.mag.y / 1000.0f);
            mz = data_mag.data.mag.z / 1000.0f;

            float mx_cal = mx - mx_offset;
            float my_cal = my - my_offset;
            float mz_cal = mz - mz_offset;

            // 使用当前融合角度（相对于偏移基准）进行倾斜补偿
            float pitch_rad = (pitch + pitch_offset) * M_PI / 180.0f;  // 转为绝对角度
            float roll_rad  = (roll + roll_offset) * M_PI / 180.0f;

            float mx_head = mx_cal * cosf(pitch_rad) +
                           my_cal * sinf(roll_rad) * sinf(pitch_rad) +
                           mz_cal * cosf(roll_rad) * sinf(pitch_rad);

            float my_head = my_cal * cosf(roll_rad) -
                           mz_cal * sinf(roll_rad);

            // 计算原始航向角 (-180° to +180°)
            float raw_yaw = atan2f(my_head, mx_head) * 180.0f / M_PI;

            // 计算相对航向角 (处理360°边界)
            yaw_mag = raw_yaw - yaw_offset;

            // 确保在-180° to +180°范围内
            while (yaw_mag > 180.0f) yaw_mag -= 360.0f;
            while (yaw_mag < -180.0f) yaw_mag += 360.0f;
        }

        /* 4. 互补滤波融合 */
        float dt_pitch = gx * DT;
        float dt_roll  = gy * DT;
        float dt_yaw   = gz * DT;

        pitch = ALPHA * (pitch + dt_pitch) + (1.0f - ALPHA) * pitch_a;
        roll  = ALPHA * (roll  + dt_roll)  + (1.0f - ALPHA) * roll_a;
        yaw   = ALPHA_YAW * (yaw + dt_yaw) + (1.0f - ALPHA_YAW) * yaw_mag;

        // 相对角度限制
        if (pitch > 180.0f)  pitch -= 360.0f;
        if (pitch < -180.0f) pitch += 360.0f;
        if (roll > 180.0f)   roll -= 360.0f;
        if (roll < -180.0f)  roll += 360.0f;

        // 航向角限制 (-180° to +180°)
        if (yaw > 180.0f)   yaw -= 360.0f;
        if (yaw < -180.0f)  yaw += 360.0f;

        /* 准备发送数据 */
        imu_data.yaw = yaw;
        imu_data.pitch = pitch;
        imu_data.roll = roll;
        imu_data.ax = ax;
        imu_data.ay = ay;
        imu_data.az = az;
        imu_data.gx = gx;
        imu_data.gy = gy;
        imu_data.gz = gz;
        /* 检查数据的有效性 */
        if(!validate_imu_data(&imu_data)){
            rt_kprintf("[imu] 数据无效，跳过发送\n");
            continue;
        }

       /* 使用互斥锁保护数据更新 */
        rt_mutex_take(imu_data_mutex, RT_WAITING_FOREVER); //上锁

        latest_imu_packet.raw_data = imu_data;
        latest_imu_packet.timestamp = rt_tick_get();
        latest_imu_packet.sequence = ++data_sequence;
        latest_imu_packet.valid = RT_TRUE;

        rt_mutex_release(imu_data_mutex);               //释放


        /* 5. 输出相对角度 */
        //rt_kprintf("%.2f, %.2f, %.2f\n", yaw, pitch, roll);

        //rt_thread_mdelay(20);
    }
}

int imu_entery_init(void)
{
    rt_hw_mpu6xxx_port();

/************************************校准 ***************************************************/

    rt_device_t dev_gyro_mpu = rt_device_find(SAMPLE_SENSOR_gyro_mpu);
    rt_device_t dev_acce_mpu = rt_device_find(SAMPLE_SENSOR_NAME);
    rt_device_t dev_mag_mpu = rt_device_find(SAMPLE_SENSOR_mag_mpu);

    if (!dev_gyro_mpu || !dev_acce_mpu || !dev_mag_mpu) {
        rt_kprintf("[imu] Sensor device not found for calibration\n");
        return -RT_ERROR;
    }

    rt_kprintf("\n======== IMU ZERO CALIBRATION ========\n");
    rt_kprintf("[imu] Setting current position as 0° reference...\n");
    rt_kprintf("[imu] PLEASE KEEP DEVICE STATIONARY!\n");

    rt_device_open(dev_gyro_mpu, RT_DEVICE_FLAG_RDONLY);
    rt_device_open(dev_acce_mpu, RT_DEVICE_FLAG_RDONLY);
    rt_device_open(dev_mag_mpu, RT_DEVICE_FLAG_RDONLY);

    // 1. 陀螺仪偏置校准
    rt_kprintf("[imu] Calibrating gyroscope bias...\n");
    float gyro_bias_z = 0.0f;
    int gyro_samples = 100;

    for (int i = 0; i < gyro_samples; i++) {
        struct rt_sensor_data data_gyro;
        if (rt_device_read(dev_gyro_mpu, 0, &data_gyro, 1) == 1) {
            gyro_bias_z += data_gyro.data.gyro.z;
        }
        rt_thread_mdelay(10);
    }
    dynamic_bias_z = gyro_bias_z / gyro_samples / 1000.0f;

    // 2. 获取当前姿态作为0°基准
    rt_kprintf("[imu] Recording current attitude as 0° reference...\n");

    // 加速度计基准
    float acc_x_sum = 0.0f, acc_y_sum = 0.0f, acc_z_sum = 0.0f;
    int acc_samples = 50;

    for (int i = 0; i < acc_samples; i++) {
        struct rt_sensor_data data_acce;
        if (rt_device_read(dev_acce_mpu, 0, &data_acce, 1) == 1) {
            acc_x_sum += data_acce.data.acce.x / 1000.0f;
            acc_y_sum += data_acce.data.acce.y / 1000.0f;
            acc_z_sum += data_acce.data.acce.z / 1000.0f;
        }
        rt_thread_mdelay(10);
    }

    float ax_avg = acc_x_sum / acc_samples;
    float ay_avg = acc_y_sum / acc_samples;
    float az_avg = acc_z_sum / acc_samples;

    // 保存当前角度作为偏移量
    pitch_offset = atan2f(-ax_avg, sqrtf(ay_avg*ay_avg + az_avg*az_avg)) * 180.0f / M_PI;
    roll_offset  = atan2f(ay_avg, az_avg) * 180.0f / M_PI;

    // 磁力计基准
    float mag_x_sum = 0.0f, mag_y_sum = 0.0f, mag_z_sum = 0.0f;
    int mag_samples = 50;

    for (int i = 0; i < mag_samples; i++) {
        struct rt_sensor_data data_mag;
        if (rt_device_read(dev_mag_mpu, 0, &data_mag, 1) == 1) {
            mag_x_sum += data_mag.data.mag.x / 1000.0f;
            mag_y_sum += data_mag.data.mag.y / 1000.0f;
            mag_z_sum += data_mag.data.mag.z / 1000.0f;
        }
        rt_thread_mdelay(10);
    }

    float mx_avg = mag_x_sum / mag_samples - mx_offset;
    float my_avg = mag_y_sum / mag_samples - my_offset;
    float mz_avg = mag_z_sum / mag_samples - mz_offset;

    // 使用基准pitch/roll进行倾斜补偿
    float pitch_rad = pitch_offset * M_PI / 180.0f;
    float roll_rad  = roll_offset  * M_PI / 180.0f;

    float mx_head = mx_avg * cosf(pitch_rad) +
                   my_avg * sinf(roll_rad) * sinf(pitch_rad) +
                   mz_avg * cosf(roll_rad) * sinf(pitch_rad);

    float my_head = my_avg * cosf(roll_rad) -
                   mz_avg * sinf(roll_rad);

    yaw_offset = atan2f(my_head, mx_head) * 180.0f / M_PI;
    // 不需要转换到0-360°，保持-180°到+180°

    rt_device_close(dev_gyro_mpu);
    rt_device_close(dev_acce_mpu);
    rt_device_close(dev_mag_mpu);

    rt_kprintf("[imu] Zero reference set:\n");
    rt_kprintf("       Yaw offset: %.2f°\n", yaw_offset);
    rt_kprintf("       Pitch offset: %.2f°\n", pitch_offset);
    rt_kprintf("       Roll offset: %.2f°\n", roll_offset);
    rt_kprintf("======== CALIBRATION COMPLETED ========\n");
    rt_kprintf("[imu] All angles will start from 0°\n\n");

/************************************校准 ***************************************************/

    //创建互斥锁
    imu_data_mutex = rt_mutex_create("imu_mutex", RT_IPC_FLAG_FIFO);


    // 启动IMU线程
    rt_thread_t thread = rt_thread_create("imu", imu_entery, NULL, 1024, 21, 15);
    if (thread) {
        rt_thread_startup(thread);
        rt_kprintf("[imu] IMU thread started\n");
    } else {
        rt_kprintf("[imu] IMU thread create failed\n");
    }

    return RT_EOK;
}

INIT_APP_EXPORT(imu_entery_init);


/**
 * @brief 数据有效性检查
 */

static rt_bool_t validate_imu_data( Imu_Data*data){

    //检查NaN和无穷大
    if(isnan(data->pitch) || isnan(data->roll) || isnan(data->yaw) ||
            isinf(data->pitch) || isinf(data->roll) || isinf(data->yaw)){
        return RT_FALSE;
    }

    // 检查角度范围
    if(data->pitch > 180 || data->roll >180 ||data->yaw >180||
            data->pitch < -180 || data->roll < -180 ||data->yaw < -180){
        return RT_FALSE;
    }
    return RT_TRUE;
}

/**
 * @brief 安全获取最新IMU姿态角数据
 *
 * 通过互斥锁保护共享数据，确保线程安全地获取最新IMU姿态角数据（yaw, pitch, roll）。
 *
 * @param data 指向Imu_Data结构体的指针，用于存储获取的IMU姿态角数据
 * @param age_ms 指向rt_tick_t的指针，用于存储数据年龄（从采集到当前的毫秒数，可为NULL）
 * @return RT_TRUE: 成功获取有效数据; RT_FALSE: 数据无效或获取失败
 *
 * @note
 * 1. 该函数只返回姿态角数据（yaw, pitch, roll），不包含时间戳/序列号等元数据
 * 2. 无需消息队列：此函数用于获取"最新数据"，互斥量已足够保护数据一致性
 * 3. 调用前需确保imu_data_mutex已初始化
 */
rt_bool_t get_latest_imu_data_safe(Imu_Data *data, rt_tick_t *age_ms)
{
    /* 1. 检查传入指针是否有效（防止空指针解引用） */
    if (data == RT_NULL) {
        return RT_FALSE;
    }

    /* 2. 获取互斥锁，确保对共享数据的原子访问 */
    rt_mutex_take(imu_data_mutex, RT_WAITING_FOREVER);

    /* 3. 检查数据包有效性（关键：检查共享数据包的valid标志） */
    if (!latest_imu_packet.valid) {
        rt_mutex_release(imu_data_mutex);  // 释放锁
        return RT_FALSE;                  // 返回无效数据
    }

    /* 4. 安全复制IMU姿态角数据（仅复制raw_data部分） */
    /*
     * 说明：
     * - latest_imu_packet 是 imu_data_packet_t 类型（包含raw_data字段）
     * - latest_imu_packet.raw_data 是 Imu_Data 类型（包含yaw/pitch/roll）
     * - data 是 Imu_Data* 类型，与 raw_data 类型匹配
     */
    *data = latest_imu_packet.raw_data;

    /* 5. 计算数据年龄（如果age_ms指针有效） */
    if (age_ms != RT_NULL) {
        *age_ms = rt_tick_get() - latest_imu_packet.timestamp;
    }

    /* 6. 释放互斥锁，允许其他线程访问数据 */
    rt_mutex_release(imu_data_mutex);

    return RT_TRUE;  // 返回成功
}
