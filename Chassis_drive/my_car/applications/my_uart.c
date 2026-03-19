#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#define M_CTR    GET_PIN(A,7)


/* PWM */
#define PWM_DEV_14 "pwm14"
#define PWM_DEV_CH1 1
static struct rt_device_pwm *pwm_dev14;      /* PWM设备句柄 */
rt_uint32_t period_14 = 1000;  // 周期，单位为纳秒
rt_uint32_t pulse_14 = 500;       // 初始脉冲宽度

#define UART_NAME "uart3"  // 使用串口 3
#define RX_BUFFER_SIZE 2048  // 接收缓冲区大小

static rt_device_t serial;  // 串口设备句柄
static char rx_buffer[RX_BUFFER_SIZE + 1];  // 接收缓冲区（+1 用于字符串结束符）

// 串口接收回调函数（DMA 模式）
static rt_err_t uart_input(rt_device_t dev, rt_size_t size)
{
    static rt_size_t total_bytes = 0;  // 累计接收字节数
    static rt_uint8_t rx_dma_buffer[RX_BUFFER_SIZE];  // DMA 缓冲区

    // 从 DMA 缓冲区读取数据
    rt_size_t read_bytes = rt_device_read(dev, 0, rx_dma_buffer, size);
    if (read_bytes > 0)
    {
        // 将数据追加到 rx_buffer
        for (rt_size_t i = 0; i < read_bytes; i++)
        {
//            rx_buffer[total_bytes++] = rx_dma_buffer[i];
//            if (total_bytes >= RX_BUFFER_SIZE)
//            {
//                // 缓冲区满时强制打印
//                rx_buffer[total_bytes] = '\0';
//                rt_kprintf("%s", rx_buffer);
//                total_bytes = 0;  // 重置计数器
//            }

            rt_kprintf("%c",rx_dma_buffer[i]);
        }
    }

    return RT_EOK;
}

// 初始化串口
static int uart_dma_sample(int argc, char *argv[])
{
    serial = rt_device_find(UART_NAME);
    if (!serial)
    {
        rt_kprintf("Find %s failed!\n", UART_NAME);
        return RT_ERROR;
    }

    // 配置串口参数
    struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
    config.baud_rate = 115200;  // 波特率
    config.data_bits = DATA_BITS_8;
    config.stop_bits = STOP_BITS_1;
    config.parity = PARITY_NONE;
    config.bufsz = RX_BUFFER_SIZE;  // 设置缓冲区大小

    rt_device_control(serial, RT_DEVICE_CTRL_CONFIG, &config);

    // 以 DMA 接收方式打开串口
    rt_device_open(serial, RT_DEVICE_FLAG_DMA_RX);

    // 注册接收回调函数
    rt_device_set_rx_indicate(serial, uart_input);

    rt_kprintf("UART DMA sample started. Receiving data from %s...\n", UART_NAME);


    //pwm

    /* 查找设备 */
            pwm_dev14 = (struct rt_device_pwm *)rt_device_find(PWM_DEV_14);

            if (pwm_dev14 == RT_NULL)
                  {
                      rt_kprintf("pwm sample run failed! can't find %s device!\n", PWM_DEV_14);
                      return RT_ERROR;
                  }
               // 设置初始参数
                 if (rt_pwm_set(pwm_dev14, PWM_DEV_CH1, period_14, pulse_14) != RT_EOK ) {
                     rt_kprintf("Failed to set initial PWM parameters\n");
                     return -1;
                 }

                 // 启动设备
                 if (rt_pwm_enable(pwm_dev14, PWM_DEV_CH1) != RT_EOK ) {
                     rt_kprintf("Failed to enable PWM\n");
                     return -1;
                 }

    return RT_EOK;
}

// 注册为 MSH 命令
MSH_CMD_EXPORT(uart_dma_sample, UART DMA sample);
