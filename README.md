

# 基于RT-Thread的智能搬运系统

## 项目简介

本项目是一个基于 **RT-Thread** 实时操作系统的智能物流搬运系统。系统通过物流小车实现对枸杞等物料的自动化运输，利用二维码识别技术完成物料分拣与配送。项目创新性地采用云端部署 ROS 架构，有效降低了车载硬件成本，实现了小车自主动态避障、SLAM 建图导航以及前端可视化监控。

## 功能特性

-   **自主导航与避障**：基于激光雷达与 Cartographer 实现 SLAM 建图，结合 ROS Navigation 进行路径规划，支持动态避障。
-   **智能二维码识别**：搭载 K230 视觉模块，识别货物二维码，实现物料信息的自动录入与分拣。
-   **运动控制**：基于 STM32 与 RT-Thread 多线程机制，通过 PID 算法实现电机速度闭环控制。
-   **云端协同**：通过星闪/WiFi 传输雷达数据至 PC 端，利用 PC 端算力运行 ROS 进行复杂的 SLAM 与导航计算。
-   **强化学习路径规划**：支持传统算法与强化学习（DRL）结合的路径规划，在特定环境下优化通行效率。
-   **Web 可视化**：基于 Vue 的前端界面，实时查看小车运输状态、仓库储存情况及地图数据。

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

### 软件架构

系统主要由 **嵌入式下位机**、**ROS 上位机** 和 **Web 前端** 三部分组成：

1.  **下位机 (STM32 + RT-Thread)**：负责电机驱动、PID 速度闭环、编码器/IMU 数据采集，通过 rosserial 与上位机通信。
2.  **上位机**：运行 SLAM 建图与导航算法，处理雷达数据，进行全局与局部路径规划。
3.  **前端**：通过 Rosbridge 与 ROS 系统通信，实时展示地图与小车状态。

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
├── applications/                    # 应用层代码 (系统入口与对外通信)
│   ├── main.c                      # 主程序入口 (系统初始化与主循环)
│   ├── my_uart.c                   # 串口通信底层封装 (数据收发与协议解析)
│   ├── mymain.cpp                  # ROS通信节点 (C++实现，与上位机交互)
│   └── WatchDog.c                  # 看门狗管理 (提升系统抗干扰能力)
│
├── Hardware/                        # 硬件抽象层 (MCU外设驱动)
│   ├── Delay.c/h                   # 延时函数 (us/ms级精度延时)
│   ├── OLED.c/h                    # OLED显示驱动 (I2C/SPI接口)
│   └── OLED_Data.c/h               # 显示字模数据 (ASCII/汉字取模数据)
│
├── my_app/                          # 核心业务模块 (算法与逻辑)
│   ├── motor.c/h                   # 电机控制 (方向与使能控制)
│   ├── my_encoder.c/h              # 编码器读取 (捕获测速/测距)
│   ├── my_motor_thread.c/h         # 电机控制线程 (周期性调用PID与电机更新)
│   ├── pid.c/h                     # PID控制器 (位置环/速度环算法)
│   ├── pwm.c/h                     # PWM输出 (定时器输出电机驱动波形)
│   ├── imu.c/h                     # IMU姿态传感器 (I2C读取与数据滤波)
│   ├── HC-14.c/h                   # 无线模块驱动 (HC-14配置与收发)
│   ├── HC_08.c/h                   # 蓝牙模块驱动 (HC-08配置与收发)
│   ├── oled_thread.c/h             # OLED显示线程 (UI周期性刷新逻辑)
│   ├── task.c/h                    # 任务调度 (各线程的堆栈分配与优先级管理)
│   └── file_a.c/h                  # 辅助功能模块 (其他工具函数)
│
└── my_ui/                           # 自定义UI组件 (基于OLED的轻量级GUI)
    ├── my_ui.cpp/h                 # UI主逻辑 (界面切换、组件渲染管理)
    ├── button.cpp/h                # 按钮控件 (虚拟按键逻辑处理)
    └── bmp.h                       # 位图资源 (UI图标/Logo的图像数组)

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
 **服务端**：使用 Rosbridge 连接 ROS，提供地图展示和远程控制界面。
   - 👉 [📖 Web 端详细说明](web/README.md)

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
- 默认密码：`admin123(初始密码)`

### Web 控制中心操作

1.  **连接小车**：输入 ROS 端 IP 地址点击连接（确保 ROS 端已运行 `roslaunch rosbridge_server rosbridge_websocket.launch`）。
2.  **操作模式**：支持设置目标点、设置初始位置。
3.  **显示模式**：切换自由缩放模式与自动铺满模式。
4.  **保存地图**：保存前请确保后端服务已开启。

### 关于强化学习导航

#### 使用TD3网络于传统算法融合
👉 [📖 架构详细说明](ros/robot_ws/src/drl_navigator/README.md)
#### 整体架构:

```
外部目标输入
    │
    ▼
navigation_controller (状态机 10Hz)
    │
    ├─ 独立模式: goalCallback → global_planner → 路径
    └─ 插件模式: move_base → setPlan() → 路径
            │
            ▼
    状态机处理
    ├─ 正常导航: 纯追踪算法
    └─ 障碍避让: 调用 DRL 服务
                    │
                    ▼
            move_srv.py (TD3网络)
                    │
                    ▼
            car_srvenv.py (环境感知)
```

#### 模型训练
- 参考源项目搭建训练环境[DRL源地址](https://github.com/reiniscimurs/DRL-robot-navigation)

> 👉 [📖 关于模型训练详细说明](ros/robot_ws/src/TD3/TD3_README.md)

- 相较原项目改进文件
```
各文件职责
lidar_env.py — 替换原版velodyne_env.py

适配  话题，360度激光，450采样点/scan
激光分20个区间，取每区间最小值
在 Gazebo 中生成红色小球作为目标点标记
目标点和机器人位置每次 reset 随机生成
奖励函数：到达+100，碰撞-100，距离惩罚+近障碍惩罚

train_td3.py — 替换原版train_velodyne_td3.py

Critic 网络改成标准拼接写法（修复原版 bias 丢失问题）
discount 改为 0.99，batch_size 改为 100
激光索引修正为state[:20]
每次评估额外保存带 epoch 编号的备份模型

train.launch — 训练专用启动文件

不启动 Cartographer、move_base、RViz，节省资源
gui=false加快训练速度，需要观察时改成true
```
- 这里是列表文本使用前需要修改的地方:
```

lidar_env.py里的：
GOAL_X_RANGE = (-4.0, 4.0)   # 根据你的地图大小调整
GOAL_Y_RANGE = (-4.0, 4.0)
state.model_name = "my_robot" # 确认和URDF里的模型名一致

train_td3.py里的：
LAUNCH_FILE = "train.launch"  # 改成完整路径
MAX_TIMESTEPS = 1_000_000     # 根据需要调整训练总步数

```



项目中集成了强化学习（DRL）进行局部路径规划。
-   训练模型已迭代 400+ 轮。

![输入图片说明](img/RL1.jpg)

#### 训练参数与效果评估

#### Average Reward over 10 Evaluation Episodes
- **含义**：强化学习模型在10个独立评估周期中的平均奖励值，用于量化模型在导航任务（如避障、路径规划）中的性能表现。
- **解读**：奖励值越高，说明模型在该轮次中成功完成导航任务（如避开障碍、到达目标）的概率越大；奖励值的波动（如Epoch 491的78.35、Epoch 494的27.68）可能由环境随机性（如障碍物位置变化）或探索策略调整导致。

#### Epoch 491 - 496
- **含义**：强化学习的训练轮次（Epoch），每个Epoch包含多轮训练步骤，用于迭代优化模型策略（如调整神经网络权重）。
- **解读**：通过多轮训练，模型逐步学习更优的导航策略，提升在复杂环境中的决策能力。

#### Validating
- **含义**：当前处于验证阶段，模型在“未见过的数据”上评估泛化能力，避免“过拟合”（即模型在训练数据上表现好，但实际环境中表现差）。
- **解读**：验证阶段的奖励表现反映了模型在实际应用场景中的稳定性，是判断模型是否具备实用性的关键指标。


-**注意**：强化学习模型在特定训练环境下的规划效果优于传统算法，但在实际部署中效果与训练程度强相关，请根据实际环境调整参数。

## 版本支持

- RT-Thread: 4.1.1
- ROS: Noetic
- STM32: STM32F4系列

## 项目展示
登录界面:

![输入图片说明](img/USER.png)


系统前端界面提供：
- 小车实时位置显示
- 地图浏览（支持自由缩放/自动铺满）
- 仓库存储状态查看
- 巡检功能

> 建图与导航效果:

![输入图片说明](img/ROS_XJ.png)

> 巡检功能效果:

![输入图片说明](img/XJ_1.png)

![输入图片说明](img/xj22image.png)

> 巡检快照和多任务管理功能:
![输入图片说明](img/%E5%B7%A1%E6%A3%80%E5%BF%AB%E7%85%A7ccca3ed1c5493dbe372eab7554e40212.png)

> 后端巡检日志功能:

![输入图片说明](img/log104b0cec72e50bac402f720bbcc7de71c.png)

![输入图片说明](img/logimage.png)

## 参考资源

- [AGV Web可视化](https://gitee.com/medicalprogrammer/agv-web-visible)
- [RT-Thread官方文档](https://www.rt-thread.org/)

## 许可证

本项目仅供学习交流使用。

## 致谢

感谢所有为本项目提供参考的开源项目和技术博客。


## 📜 开源协议
本项目采用 **GPL3.0 开源协议**，详见 [LICENSE](LICENSE)

## ⚠️ 安全声明
本项目**不包含任何默认密码、公网 IP、远程控制接口**。  
所有通信仅限本地串口/蓝牙，**无网络暴露**。  
如误判，请人工审核，感谢理解！

作者：su-jinx  
日期：2025-04-05
