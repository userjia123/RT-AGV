

# 基于RT-Thread的智能搬运系统

## 项目简介

本项目是一款基于RT-Thread实时操作系统的智能物流搬运小车，用于枸杞的运输与配送。系统通过二维码识别技术实现物料配送，采用云端ROS架构降低小车端成本，实现自主动态避障和导航功能。

## 技术架构

### 核心技术栈

| 模块 | 技术方案 |
|------|----------|
| 主控 | STM32F407VET6 |
| 实时系统 | RT-Thread 4.1.1 |
| 运动控制 | 四轮电机驱动 + PID闭环算法 |
| 通信协议 | ROS (rosserial) |
| 视觉识别 | K230 二维码识别 |
| 建图导航 | 激光雷达 + Cartographer + Navigation |
| 前端显示 | Vue.js + WebSocket |

### 系统功能

- **自主导航**：通过激光雷达实现SLAM建图和自主导航
- **动态避障**：实时检测障碍物并自主绕行
- **物料配送**：通过K230识别二维码获取货物信息
- **状态监控**：Web前端实时显示小车状态和仓库信息

## 硬件配置

### 引脚配置

**PWM输出 (TIM1)**
- CH1: PE9, CH2: PE11, CH3: PE13, CH4: PE14

**编码器接口**
- 编码器1: TIM3 (PA6, PB5)
- 编码器2: TIM3 (PD12, PD13)
- 编码器3: TIM3 (PA0, PA1)
- 编码器4: TIM3 (PC6, PC7)

**串口通信**
- UART2: PA2 (TX), PA3 (RX)
- UART3: PD8 (TX), PD9 (RX)
- UART4: PC10 (TX), PC11 (RX)
- UART5: PC12 (TX), PD2 (RX)

**I2C接口**
- I2C1: SCL-PB6, SDA-PB7
- I2C2: SCL-PB10, SDA-PB11
- I2C3: SCL-PA8, SDA-PC9

**电机方向控制**
- 电机1: IN1-PA4, IN2-PC4
- 电机2: IN1-PB0, IN2-PE7
- 电机3: IN1-PE15, IN2-PB13
- 电机4: IN1-PB15, IN2-PD11

**传感器接口**
- 循迹传感器: PD13, PC8, PC12, PD2, PE6
- 超声波: ECHO-PC5, TRIG-PB1
- 按钮: KEY_S-PE5, KEY_M-PE3
- LED: LED_S-PC0, LED_M-PC2, LED_L-PE1

## 软件架构

```
Chassis_drive/my_car/
├── applications/          # 应用层代码
│   ├── main.c            # 主程序入口
│   ├── my_uart.c        # 串口通信
│   └── mymain.cpp        # ROS通信节点
├── Hardware/             # 硬件抽象层
│   ├── Delay.c/h        # 延时函数
│   ├── OLED.c/h         # OLED显示
│   └── OLED_Data.c/h    # 显示字模数据
└── cubemx/              # STM32外设驱动
    └── Drivers/         # CMSIS和HAL库
```

## 安装指南

### 1. RT-Thread开发环境

参考：[RT-Thread移植教程](https://blog.csdn.net/2301_80066900/article/details/144024976)

### 2. ROS通信配置

```bash
# 安装ROS依赖
sudo apt update
sudo apt install ros-noetic-rosbridge-suite
sudo apt install ros-noetic-tf2-web-republisher
sudo apt install ros-noetic-map-server

# 安装RTAB-Map
sudo apt install ros-noetic-rtabmap-ros
```

### 3. 前端环境

```bash
# 安装Vue依赖
yarn add roslib
yarn add --dev @types/roslib
```

## 使用说明

### 启动ROS服务

```bash
# 启动rosbridge
roslaunch rosbridge_server rosbridge_websocket.launch

# 启动地图服务器
yarn map-server
```

### 启动前端

```bash
yarn serve
```

### 登录信息

- 默认用户名：`admin`
- 默认密码：`admin123`

### 操作流程

1. 在前端输入ROS服务器IP地址并连接
2. 设置目标点和初始位置
3. 选择操作模式（手动/自动）
4. 实时监控小车状态和地图

## 版本支持

- RT-Thread: 4.1.1
- ROS: Noetic
- STM32: STM32F4系列

## 项目展示

系统前端界面提供：
- 小车实时位置显示
- 地图浏览（支持自由缩放/自动铺满）
- 仓库存储状态查看
- 巡检功能

## 参考资源

- [AGV Web可视化](https://gitee.com/medicalprogrammer/agv-web-visible)
- [RT-Thread官方文档](https://www.rt-thread.org/)

## 许可证

本项目仅供学习交流使用。

## 致谢

感谢所有为本项目提供参考的开源项目和技术博客。