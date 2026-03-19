#include "pid.h"


// PID对象
PID_LocTypeDef M1, M2, M3, M4;

// 数据保护和状态标志
static rt_mutex_t pid_mutex = RT_NULL;
static rt_bool_t system_running = RT_FALSE;
static rt_uint32_t error_count = 0;
control_mode_t current_mode = CONTROL_MODE_STOP;  // 默认停止模式

// 数据缓存（避免频繁读取消息队列失败）
static SpeedData last_speed_data = {0, 0, 0};
static Encoder_SpeedData last_encoder_data = {0, 0, 0, 0};

/**
 * 设置控制模式
 */
void set_control_mode(control_mode_t mode)
{
    rt_mutex_take(pid_mutex, RT_WAITING_FOREVER);

    control_mode_t old_mode = current_mode;
    current_mode = mode;

    rt_mutex_release(pid_mutex);

    // 模式切换时的处理
    if (old_mode != mode) {
        switch (mode) {
            case CONTROL_MODE_PID:
                rt_kprintf("[PID] 切换到PID闭环控制模式\n");
                // 清除PID历史数据，避免切换时的突跳
                PID_LocTypeDef *pids[] = {&M1, &M2, &M3, &M4};
                for (int i = 0; i < 4; i++) {
                    pids[i]->Ek = 0;
                    pids[i]->Ek1 = 0;
                    pids[i]->Ek2 = 0;
                    pids[i]->LocSum = 0;
                    pids[i]->u_prev = 0;
                }
                break;

            case CONTROL_MODE_RC:
                rt_kprintf("[PID] 切换到遥控开环模式\n");
                break;

            case CONTROL_MODE_STOP:
                rt_kprintf("[PID] 切换到停止模式\n");
                PID_Out_Stop();
                break;
        }
    }
}

/**
 * 获取当前控制模式
 */
control_mode_t get_control_mode(void)
{
    control_mode_t mode;
    rt_mutex_take(pid_mutex, RT_WAITING_FOREVER);
    mode = current_mode;
    rt_mutex_release(pid_mutex);
    return mode;
}



// 在PID控制文件顶部添加滤波器相关定义
typedef struct {
    float M1_filtered;
    float M2_filtered;
    float M3_filtered;
    float M4_filtered;
    rt_bool_t initialized;
} encoder_filter_t;

// 全局滤波器状态
static encoder_filter_t encoder_filter = {0};

/**
 * 低通滤波器函数
 * @param current_speed 当前速度
 * @param last_filtered_speed 上次滤波后的速度
 * @param alpha 滤波系数 (0-1)，越小滤波越强
 * @return 滤波后的速度
 */
float filter_encoder_speed(float current_speed, float last_filtered_speed, float alpha)
{
    return alpha * current_speed + (1.0f - alpha) * last_filtered_speed;
}

/**
 * 对编码器数据进行滤波处理
 * @param raw_data 原始编码器数据
 * @param filtered_data 输出滤波后的数据
 */
void apply_encoder_filtering(Encoder_SpeedData *raw_data, Encoder_SpeedData *filtered_data)
{
    const float alpha = 0.2f;  // 滤波系数，可以根据需要调整

    // 首次初始化
    if (!encoder_filter.initialized) {
        encoder_filter.M1_filtered = raw_data->M1;
        encoder_filter.M2_filtered = raw_data->M2;
        encoder_filter.M3_filtered = raw_data->M3;
        encoder_filter.M4_filtered = raw_data->M4;
        encoder_filter.initialized = RT_TRUE;
    }

    // 对每个轮子进行滤波
    encoder_filter.M1_filtered = filter_encoder_speed(raw_data->M1, encoder_filter.M1_filtered, alpha);
    encoder_filter.M2_filtered = filter_encoder_speed(raw_data->M2, encoder_filter.M2_filtered, alpha);
    encoder_filter.M3_filtered = filter_encoder_speed(raw_data->M3, encoder_filter.M3_filtered, alpha);
    encoder_filter.M4_filtered = filter_encoder_speed(raw_data->M4, encoder_filter.M4_filtered, alpha);

    // 输出滤波后的数据
    filtered_data->M1 = encoder_filter.M1_filtered;
    filtered_data->M2 = encoder_filter.M2_filtered;
    filtered_data->M3 = encoder_filter.M3_filtered;
    filtered_data->M4 = encoder_filter.M4_filtered;
}



/**
 * 增量式PID控制器实现（修复版）
 * @param SetValue     目标设定值
 * @param ActualValue  实际反馈值
 * @param PID          PID参数结构体
 * @return             PID输出值
 */
float PID_Loc(float SetValue, float ActualValue, PID_LocTypeDef *PID)
{
    float delta_u;

    // 计算当前误差
    PID->Ek = SetValue - ActualValue;

    // 标准增量式PID公式
    delta_u = PID->Kp * (PID->Ek - PID->Ek1) +          // 比例增量
              PID->Ki * PID->Ek +                        // 积分增量
              PID->Kd * (PID->Ek - 2*PID->Ek1 + PID->Ek2); // 微分增量

    // 更新输出值
    PID->u_prev += delta_u;

    // 输出限幅保护
    if (PID->u_prev > 100.0f) {
        PID->u_prev = 100.0f;
    } else if (PID->u_prev < -100.0f) {
        PID->u_prev = -100.0f;
    }

    // 检查输出是否异常（可能是参数设置问题）
    if (isnan(PID->u_prev) || isinf(PID->u_prev)) {
        PID->u_prev = 0;
        rt_kprintf("[PID] 输出异常，已重置\n");
    }

    // 更新历史误差
    PID->Ek2 = PID->Ek1;
    PID->Ek1 = PID->Ek;

    return PID->u_prev;
}


// 2. 增强的PID算法 - 带死区补偿和占空比优化
float PID_Loc_DutyCycle(float SetValue, float ActualValue, PID_LocTypeDef *PID)
{
    // 电机启动死区占空比（需要根据实际测试调整）
    static const float MIN_DUTY_POSITIVE = 15.0f;  // 正转最小占空比15%
    static const float MIN_DUTY_NEGATIVE = -15.0f; // 反转最小占空比-15%
    static const float MAX_DUTY = 90.0f;           // 最大占空比90%（留安全余量）

    float delta_u;
    PID->Ek = SetValue - ActualValue;

    // 增量式PID计算
    delta_u = PID->Kp * (PID->Ek - PID->Ek1) +
              PID->Ki * PID->Ek +
              PID->Kd * (PID->Ek - 2*PID->Ek1 + PID->Ek2);

    PID->u_prev += delta_u;

    // 死区补偿逻辑
    if (fabs(PID->Ek) > 0.05f) {  // 存在明显误差时才补偿
        if (PID->u_prev > 0 && PID->u_prev < MIN_DUTY_POSITIVE) {
            PID->u_prev = MIN_DUTY_POSITIVE;
        } else if (PID->u_prev < 0 && PID->u_prev > MIN_DUTY_NEGATIVE) {
            PID->u_prev = MIN_DUTY_NEGATIVE;
        }
    } else {
        // 误差很小时，允许输出为0停车
        if (fabs(PID->u_prev) < MIN_DUTY_POSITIVE) {
            PID->u_prev = 0;
        }
    }

    // 占空比限幅
    if (PID->u_prev > MAX_DUTY) {
        PID->u_prev = MAX_DUTY;
    } else if (PID->u_prev < -MAX_DUTY) {
        PID->u_prev = -MAX_DUTY;
    }

    // 异常检查
    if (isnan(PID->u_prev) || isinf(PID->u_prev)) {
        PID->u_prev = 0;
        rt_kprintf("[PID] 输出异常，已重置\n");
    }

    // 更新历史误差
    PID->Ek2 = PID->Ek1;
    PID->Ek1 = PID->Ek;

    return PID->u_prev;
}



/**
 * 停止所有PID输出
 */
void PID_Out_Stop(void)
{
    rt_mutex_take(pid_mutex, RT_WAITING_FOREVER);

    M1.u_prev = 0;
    M2.u_prev = 0;
    M3.u_prev = 0;
    M4.u_prev = 0;

    // 清除历史误差
    PID_LocTypeDef *pids[] = {&M1, &M2, &M3, &M4};
    for (int i = 0; i < 4; i++) {
        pids[i]->Ek = 0;
        pids[i]->Ek1 = 0;
        pids[i]->Ek2 = 0;
        pids[i]->LocSum = 0;
    }

    rt_mutex_release(pid_mutex);

    // 立即停止所有电机
    App_PWM_Set_M1(0);
    App_PWM_Set_M2(0);
    App_PWM_Set_M3(0);
    App_PWM_Set_M4(0);
    motor_stop();
}

/**
 * 初始化单个PID控制器
 */
void PID_Init_Single(PID_LocTypeDef *pid, float kp, float ki, float kd)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
    pid->Ek = 0;
    pid->Ek1 = 0;
    pid->Ek2 = 0;
    pid->LocSum = 0;
    pid->u_prev = 0;
}

/**
 * 初始化所有PID控制器
 */
void PID_Init_All(void)
{
    // 根据实际调试结果调整PID参数
    PID_Init_Single(&M1, 20.0f, 0.9f, 0.8f);  // 增加一点微分
    PID_Init_Single(&M2, 18.0f, 0.9f, 1.0f);
    PID_Init_Single(&M3, 22.0f, 0.9f, 0.7f);
    PID_Init_Single(&M4, 19.0f, 0.9f, 0.9f);

    rt_kprintf("[PID] 所有PID控制器初始化完成\n");
}

// 保持兼容性的单独初始化函数
void PID_Init_M1(void) { PID_Init_Single(&M1, 12.5f, 1.01f, 0.1f); }
void PID_Init_M2(void) { PID_Init_Single(&M2, 12.5f, 1.01f, 0.1f); }
void PID_Init_M3(void) { PID_Init_Single(&M3, 12.5f, 1.01f, 0.1f); }
void PID_Init_M4(void) { PID_Init_Single(&M4, 12.5f, 1.01f, 0.1f); }

/**
 * 数据有效性检查
 */
rt_bool_t is_encoder_data_valid(Encoder_SpeedData *data)
{
    // 检查编码器数据是否在合理范围内
    float max_speed = 15.0f; // 根据你的电机最大速度调整

    if (fabs(data->M1) > max_speed || fabs(data->M2) > max_speed ||
        fabs(data->M3) > max_speed || fabs(data->M4) > max_speed) {
        return RT_FALSE;
    }

    // 检查是否为NaN或无穷大
    if (isnan(data->M1) || isnan(data->M2) || isnan(data->M3) || isnan(data->M4) ||
        isinf(data->M1) || isinf(data->M2) || isinf(data->M3) || isinf(data->M4)) {
        return RT_FALSE;
    }

    return RT_TRUE;
}

/**
 * 速度数据有效性检查
 */
rt_bool_t is_speed_data_valid(SpeedData *data)
{
    float max_cmd_speed = 1.5f; // 最大命令速度

    if (fabs(data->x) > max_cmd_speed || fabs(data->y) > max_cmd_speed ||
        fabs(data->z) > max_cmd_speed) {
        return RT_FALSE;
    }

    if (isnan(data->x) || isnan(data->y) || isnan(data->z) ||
        isinf(data->x) || isinf(data->y) || isinf(data->z)) {
        return RT_FALSE;
    }

    return RT_TRUE;
}

/**
 * 麦轮运动学解算
 * 根据标准麦轮布局：前左、前右、后左、后右
 */
void calculate_wheel_speeds(SpeedData *cmd, float *motor_speeds)
{
    // 标准麦轮运动学公式
    // 假设轮子布局：M1=前左，M2=前右，M3=后左，M4=后右
    motor_speeds[0] = cmd->x - cmd->y - cmd->z; // M1: 前左轮
    motor_speeds[1] = cmd->x + cmd->y + cmd->z; // M2: 前右轮
    motor_speeds[2] = cmd->x - cmd->y + cmd->z; // M3: 后右轮
    motor_speeds[3] = cmd->x + cmd->y - cmd->z; // M4: 后左轮

    // 速度限制
    float max_wheel_speed = 3.0f;
    for (int i = 0; i < 4; i++) {
        if (motor_speeds[i] > max_wheel_speed) motor_speeds[i] = max_wheel_speed;
        if (motor_speeds[i] < -max_wheel_speed) motor_speeds[i] = -max_wheel_speed;
    }
}

/**
 * PID控制主任务
 */
void pid_entity(void *param)
{
    SpeedData current_data;
    Encoder_SpeedData encoder_current_data;
    Encoder_SpeedData encoder_filtered_data;
    float motor_speeds[4];
    float pid_outputs[4];
    rt_tick_t last_time = rt_tick_get();
    rt_uint32_t cycle_count = 0;

    rt_kprintf("[PID] 控制任务启动\n");
    system_running = RT_TRUE;

    while (system_running) {
        // 固定20ms控制周期（提高控制精度）
        rt_thread_delay_until(&last_time, rt_tick_from_millisecond(20));
        cycle_count++;

        // 检查当前控制模式
        control_mode_t mode = get_control_mode();

        // 如果是遥控模式，PID线程不进行任何电机控制
        if (mode == CONTROL_MODE_RC) {
            // 遥控模式下，PID线程休眠，让出控制权
            continue;
        }

        // 如果是停止模式
        if (mode == CONTROL_MODE_STOP) {
            PID_Out_Stop();
            continue;
        }

        // 以下是PID控制模式的处理
        if (mode != CONTROL_MODE_PID) {
            continue;
        }

        // 读取ROS速度指令（非阻塞，有超时）
        if (rt_mq_recv(speed_mq, &current_data, sizeof(SpeedData), 5) == RT_EOK) {
            if (is_speed_data_valid(&current_data)) {
                last_speed_data = current_data; // 保存有效数据
                error_count = 0; // 重置错误计数
            } else {
                rt_kprintf("[PID] 速度命令数据无效\n");
                error_count++;
            }
        } else {
            // 没有新的速度命令，使用上次的数据
            current_data = last_speed_data;
        }

        // 修改9/21 读取编码器反馈（非阻塞，有超时）
        Encoder_SpeedData encoder_current_data;
        rt_tick_t age_ms;
        // 使用互斥锁安全获取最新编码器数据
        if (get_latest_encoder_data_safe(&encoder_current_data, &age_ms)) {
            if (is_encoder_data_valid(&encoder_current_data)) {

                apply_encoder_filtering(&encoder_current_data, &encoder_filtered_data);//滤波
                last_encoder_data = encoder_filtered_data; // 保存有效数据
            } else {
                rt_kprintf("[PID] 编码器数据无效\n");
                encoder_current_data = last_encoder_data; // 使用上次数据
                error_count++;
            }
        } else {
            // 没有新的编码器数据，使用上次的数据
            encoder_current_data = last_encoder_data;
            error_count++;
        }

        // 错误检查：如果连续错误太多，停车保护
        if (error_count > 200) { // 连续1秒(50*20ms)无有效数据
            rt_kprintf("[PID] 数据异常，执行停车保护\n");
            PID_Out_Stop();
            error_count = 0;
            continue;
        }

        // 检查是否为停车命令
        if (current_data.x == 0 && current_data.y == 0 && current_data.z == 0) {
            PID_Out_Stop();
            continue;
        }

        // 麦轮运动学解算
        calculate_wheel_speeds(&current_data, motor_speeds);

        // 使用互斥锁保护PID计算
        rt_mutex_take(pid_mutex, RT_WAITING_FOREVER);

        // 计算每个轮子的PID输出
        pid_outputs[0] = PID_Loc_DutyCycle(motor_speeds[0], encoder_filtered_data.M1, &M1);
        pid_outputs[1] = PID_Loc_DutyCycle(motor_speeds[1], encoder_filtered_data.M2, &M2);
        pid_outputs[2] = PID_Loc_DutyCycle(motor_speeds[2], encoder_filtered_data.M3, &M3);
        pid_outputs[3] = PID_Loc_DutyCycle(motor_speeds[3], encoder_filtered_data.M4, &M4);

        rt_mutex_release(pid_mutex);

        // 输出到电机
        App_PWM_Set_M1((int)pid_outputs[0]);
        App_PWM_Set_M2((int)pid_outputs[1]);
        App_PWM_Set_M3((int)pid_outputs[2]);
        App_PWM_Set_M4((int)pid_outputs[3]);


        rt_kprintf("%.2f,%.2f,%.2f,%.2f,%.2f\n",motor_speeds[0],encoder_current_data.M1,encoder_current_data.M2,encoder_current_data.M3,encoder_current_data.M4);
        // 每1秒打印一次状态信息（可选）
        if (cycle_count % 50 == 0) {
//            rt_kprintf("[PID] 目标[%.2f,%.2f,%.2f,%.2f] 实际[%.2f,%.2f,%.2f,%.2f] 输出[%.0f,%.0f,%.0f,%.0f]\n",
//                      motor_speeds[0], motor_speeds[1], motor_speeds[2], motor_speeds[3],
//                      encoder_current_data.M1, encoder_current_data.M2,
//                      encoder_current_data.M3, encoder_current_data.M4,
//                      pid_outputs[0], pid_outputs[1], pid_outputs[2], pid_outputs[3]);




        }
    }

    rt_kprintf("[PID] 控制任务退出\n");
}

/**
 * 设置PID参数（线程安全）
 */
void set_pid_params(int motor_id, float kp, float ki, float kd)
{
    if (motor_id < 0 || motor_id > 3) {
        rt_kprintf("[PID] 电机ID错误: %d\n", motor_id);
        return;
    }

    rt_mutex_take(pid_mutex, RT_WAITING_FOREVER);

    PID_LocTypeDef *pids[] = {&M1, &M2, &M3, &M4};
    PID_Init_Single(pids[motor_id], kp, ki, kd);

    rt_mutex_release(pid_mutex);

    rt_kprintf("[PID] 电机%d PID参数更新: Kp=%.2f Ki=%.2f Kd=%.2f\n",
              motor_id, kp, ki, kd);
}

/**
 * 获取PID状态信息
 */
void get_pid_status(void)
{
    rt_mutex_take(pid_mutex, RT_WAITING_FOREVER);

    rt_kprintf("=== PID状态信息 ===\n");
    rt_kprintf("当前模式: ");
    switch (current_mode) {
        case CONTROL_MODE_PID: rt_kprintf("PID闭环控制\n"); break;
        case CONTROL_MODE_RC: rt_kprintf("遥控开环控制\n"); break;
        case CONTROL_MODE_STOP: rt_kprintf("停止模式\n"); break;
        default: rt_kprintf("未知模式\n"); break;
    }

    PID_LocTypeDef *pids[] = {&M1, &M2, &M3, &M4};
    const char *names[] = {"M1", "M2", "M3", "M4"};

    for (int i = 0; i < 4; i++) {
        rt_kprintf("%s: Kp=%.2f Ki=%.2f Kd=%.2f 误差=%.2f 输出=%.1f\n",
                  names[i], pids[i]->Kp, pids[i]->Ki, pids[i]->Kd,
                  pids[i]->Ek, pids[i]->u_prev);
    }

    rt_mutex_release(pid_mutex);
}

/**
 * 系统初始化
 */
int pid_entity_init(void)
{
    // 创建互斥锁
    pid_mutex = rt_mutex_create("pid_mutex", RT_IPC_FLAG_FIFO);
    if (pid_mutex == RT_NULL) {
        rt_kprintf("[PID] 创建互斥锁失败\n");
        return -RT_ERROR;
    }

    // 初始化所有PID控制器
    PID_Init_All();

    // 创建PID控制线程（提高优先级到15，确保实时性）
    rt_thread_t thread = rt_thread_create("pid", pid_entity, NULL, 2048, 15, 20);

    if (thread != RT_NULL) {
        rt_thread_startup(thread);
        rt_kprintf("[PID] PID控制线程创建成功\n");
    } else {
        rt_kprintf("[PID] 创建PID控制线程失败\n");
        rt_mutex_delete(pid_mutex);
        return -RT_ERROR;
    }

    return RT_EOK;
}

/**
 * 系统清理函数
 */
void pid_entity_cleanup(void)
{
    system_running = RT_FALSE;
    PID_Out_Stop();

    if (pid_mutex != RT_NULL) {
        rt_mutex_delete(pid_mutex);
        pid_mutex = RT_NULL;
    }

    rt_kprintf("[PID] 系统清理完成\n");
}

// MSH命令：设置PID参数
int cmd_set_pid(int argc, char **argv)
{
    if (argc != 5) {
        rt_kprintf("用法: set_pid <电机0-3> <kp> <ki> <kd>\n");
        return -1;
    }

    int motor_id = atoi(argv[1]);
    float kp = atof(argv[2]);
    float ki = atof(argv[3]);
    float kd = atof(argv[4]);

    set_pid_params(motor_id, kp, ki, kd);
    return 0;
}

// MSH命令：查看PID状态
int cmd_pid_status(int argc, char **argv)
{
    get_pid_status();
    return 0;
}

// MSH命令：停车
int cmd_pid_stop(int argc, char **argv)
{
    PID_Out_Stop();
    rt_kprintf("[PID] 执行紧急停车\n");
    return 0;
}

// MSH命令：设置控制模式
int cmd_set_mode(int argc, char **argv)
{
    if (argc != 2) {
        rt_kprintf("用法: set_mode <模式>\n");
        rt_kprintf("模式: 0=PID闭环 1=遥控开环 2=停止\n");
        return -1;
    }

    int mode = atoi(argv[1]);
    if (mode < 0 || mode > 2) {
        rt_kprintf("错误: 模式必须是 0-2\n");
        return -1;
    }

    set_control_mode((control_mode_t)mode);
    return 0;
}

// 注册MSH命令
MSH_CMD_EXPORT(cmd_set_pid, set_pid);
MSH_CMD_EXPORT(cmd_pid_status, pid_status);
MSH_CMD_EXPORT(cmd_pid_stop, pid_stop);
MSH_CMD_EXPORT(cmd_set_mode, set_mode);

// 自动初始化
INIT_APP_EXPORT(pid_entity_init);
