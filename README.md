# 基于RT-threa的智能搬运系统

#### 介绍
项目简介:
本项目通过物流小车实现对枸杞的运输,系统通过二维码识别技术，实现物料配送。搭载RT-Thread实时操作系统进行任务调度。并且通过云端部署ROS降低小车成本,实现有效控制配送车可自主动态避
障，并将枸杞配送在前端显示。
项目所运用的技术栈:
1. 机器人运动算法控制：小车使用STM32VET作为主控通过rtthread开发，通过多线程，完成电机驱动与PID算法的线程间通信，实现小车速度闭环
2. ROS系统：通过移植rosserial库与PC端ros实现通信
3. 机器人建图与导航：使用激光雷达通过Cartographer完成slam建图和通过navigation实现导航功能
4. 视觉识别:通过K230实现货物识别并发送给主控
5. web前端：通过HTML，css，js实现web前端搭建，将单片机通过WiFi模块上传的物料信息进行展示
项目主要实现功能:
1. 通过星闪传输激光雷达数据并通过PC进行路径规划和导航
2. PC运行ros系统订阅处理小车的数据（激光雷达，编码器，imu），并进行slam建图和导航，然后接收运输任务，将速度话题再发给小车执行。
3. 小车接收指令到达取货点,通过K230扫码,将货物送至相应仓库.
4. web前端可以实时查看小车运输情况和仓库储存。
#### 软件架构
软件架构说明
软件平台:RT-ThreadStudio
RT-Thread版本:rtthread4.1.1
![RT-Thread](img222image.png)
ros平台:Ubuntu20.04
引脚:
PWM输出:
TIM1:
CH_1:PWM1.PE9
CH_2:PWM2.PE11
CH_3:PWM3.PE13
CH_4:PWM4.PE14

编码器1:
TIM3:PA6 PB5
编码器2:
TIM3:PD12 PD13
编码器3:
TIM3:PA0 PA1
编码器4:
TIM3:PC6 PC7
UART2:TXPA2 RXPA3
UART3:TXPD8 RXPD9
UART4:TXPC10 RXPC11
UART5:TXPC12 RXPD2
I2C1:SCLPB6 SDAPB7
I2C2:SCLPB10 SDAPB11
I2C3:SCLPA8 SDAPC9

电机方向:
1IN1:PA4  1IN2:PC4
2IN1:PB0  2IN2:PE7
3IN1:PE15 3IN2:PB13
4IN1:PB15 4IN2:PD11

循迹:
PD13(XJ01)
PC8(XJ02)
PC12(XJ03)
PD2(XJ04)
PE6(XJ05)

超声波模块:
PC5(ECHO)
PB1(TRIQ)

按钮:
PE5(KEY_S)
PE3(KEY_M)
led:
PC0(LED_S)
PC2(LED_M)
PE1(LED_L)


#### 安装教程

1.  [RT-Thread版本](https://blog.csdn.net/2301_80066900/article/details/144024976?spm=1001.2014.3001.5501)
2.  [RT-Thread移植rosserial](https://blog.csdn.net/2301_80066900/article/details/148366263?spm=1001.2014.3001.5501)
3.  [DRL-robot-navigation](https://blog.csdn.net/2301_80066900/article/details/152459606?spm=1001.2014.3001.5501)

#### 使用说明
ros导航中有使用传统算法进行局部路径规划,也有通过强化学习与传统方法进行结合,但是实际效果与强化学习效果挂钩,
我代码中训练了400多轮,但是效果只在强化学习的环境中,其规划效果强于传统算法.
![强化学习](73b41c7535828801544b48c93a636f93.jpg)
![强化学习测试](imgimage.png)
前端:
### 安装
Ubuntu执行:

1. `sudo apt update`
2. `sudo apt install ros-noetic-rosbridge-suite`
3. `sudo apt install ros-noetic-tf2-web-republisher`
4. `sudo apt install ros-noetic-map-server`

RTAB-Map 安装（ROS Noetic）:

- `sudo apt update`
- `sudo apt install ros-noetic-rtabmap-ros`


# 验证安装

- `rospack find rtabmap_ros`
- 



vue环境:

1. `yarn add roslib`
2. `yarn add --dev @types/roslib`

# 前端
`yarn serve`

# 后端

`yarn map-server`




格式错误:
1. - npx eslint --fix src/views/RosMapView.vue

### 登录界面默认账户:username === "admin" && password === "admin123"

![前端](imgqianimage.png)

前端ros控制中心
![web_ros](rosweb1image.png)

1. 连接小车:输入ros端ip地址点击连接.连接之间确保ros端运行`roslaunch rosbridge_server rosbridge_websocket.launch`
2. 操作模式:查看 设置目标点 设置初始位置
3. 显示模式:可以切换自由缩放模式和自动铺满模式
4. 保存地图:保存地图之前确保打开后端服务

### 效果展示
![效果展示](webxiaoguo3887c4d77a194e5ca7189aac8b210395.png)
### 巡检功能
![巡检](%E5%B7%A1%E6%A3%80c908804bf1a1d674e63219789bba8be3.png)


### 版本支持:

1.  ros-noetic
2.  rtthread4.1.1
3.  git clone https://gitee.com/su-jinx/User.git

#### 参与贡献
web端参考
1.  [web前端](https://gitee.com/medicalprogrammer/agv-web-visible/tree/master/)




#### 特技

1.  使用 Readme\_XXX.md 来支持不同的语言，例如 Readme\_en.md, Readme\_zh.md
2.  Gitee 官方博客 [blog.gitee.com](https://blog.gitee.com)
3.  你可以 [https://gitee.com/explore](https://gitee.com/explore) 这个地址来了解 Gitee 上的优秀开源项目
4.  [GVP](https://gitee.com/gvp) 全称是 Gitee 最有价值开源项目，是综合评定出的优秀开源项目
5.  Gitee 官方提供的使用手册 [https://gitee.com/help](https://gitee.com/help)
6.  Gitee 封面人物是一档用来展示 Gitee 会员风采的栏目 [https://gitee.com/gitee-stars/](https://gitee.com/gitee-stars/)
