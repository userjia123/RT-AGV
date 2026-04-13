# TD3 移动机器人导航训练包

基于 TD3（Twin Delayed Deep Deterministic Policy Gradient）算法的移动机器人局部避障训练包，使用2D激光雷达作为感知输入，在 Gazebo 仿真环境中训练。训练完成的模型可直接接入 `drl_navigator` 功能包使用。

---

## 目录结构

```
TD3/
├── launch/
│   └── train.launch          # 训练专用仿真启动文件（无Cartographer/move_base）
├── assets/                   # 资源文件
├── pytorch_models/           # 训练保存的模型文件（.pth）
├── results/                  # 训练评估奖励曲线（.npy）
├── runs/                     # TensorBoard 日志
├── lidar_env.py              # Gazebo 训练环境（2D激光雷达接口）
├── train_td3.py              # TD3 训练主脚本
├── replay_buffer.py          # 经验回放缓冲区
├── test_velodyne_td3.py      # 测试脚本
├── run_training.sh           # 训练启动脚本
├── run_test_velodyne_td3.sh  # 测试启动脚本
├── CMakeLists.txt
└── package.xml
```

---

## 环境依赖

### ROS 环境
- ROS Noetic
- Gazebo 11
- `gazebo_ros` 功能包

### Python 环境
```bash
conda activate ros_drl
pip install torch numpy tensorboard
```

### 依赖的功能包
- `sim_env`：提供 warehouse 仿真世界文件
- `my_robot_gazebo`：提供机器人 URDF 模型
- `drl_navigator`：部署训练好的模型

---

## 快速开始

### 训练

```bash
# 激活环境
conda activate ros_drl
source ~/robot_ws/devel/setup.bash

# 进入包目录
cd ~/robot_ws/src/TD3

# 启动训练（自动启动Gazebo仿真）
python3 train_td3.py
```

训练过程中终端会输出：
```
Using device: cpu
Roslaunch started, waiting for Gazebo...
Environment initialized.
==================================================
Eval Epoch   1 | Avg Reward: -45.32 | Avg Collision: 3.20
==================================================
```

### 查看训练曲线

```bash
cd ~/robot_ws/src/TD3
tensorboard --logdir runs/
# 浏览器打开 http://localhost:6006
```

### 测试已训练模型

```bash
conda activate ros_drl
source ~/robot_ws/devel/setup.bash
cd ~/robot_ws/src/TD3
python3 test_velodyne_td3.py
```

---

## 核心参数说明

### 环境参数（`lidar_env.py`）

| 参数 | 默认值 | 说明 |
|------|--------|------|
| `GOAL_REACHED_DIST` | `0.3 m` | 到达目标点的距离阈值 |
| `COLLISION_DIST` | `0.18 m` | 碰撞检测距离阈值 |
| `TIME_DELTA` | `0.1 s` | 每步仿真时间 |
| `MAX_LASER_RANGE` | `10.0 m` | 激光最大有效距离 |
| `GOAL_X_RANGE` | `(-10, 10)` | 目标点x坐标随机范围 |
| `GOAL_Y_RANGE` | `(-10, 10)` | 目标点y坐标随机范围 |
| `ROBOT_INIT_X_RANGE` | `(-3, 3)` | 机器人初始x坐标范围 |
| `ROBOT_INIT_Y_RANGE` | `(-3, 3)` | 机器人初始y坐标范围 |

### 训练参数（`train_td3.py`）

| 参数 | 默认值 | 说明 |
|------|--------|------|
| `MAX_TIMESTEPS` | `1,000,000` | 总训练步数 |
| `EVAL_FREQ` | `5,000` | 每隔多少步评估一次 |
| `MAX_EP` | `500` | 每个episode最大步数 |
| `BATCH_SIZE` | `100` | 批量大小 |
| `DISCOUNT` | `0.99` | 折扣因子 |
| `EXPL_NOISE` | `1.0` | 初始探索噪声 |
| `EXPL_DECAY_STEPS` | `200,000` | 噪声衰减步数 |
| `EXPL_MIN` | `0.1` | 最小探索噪声 |
| `ENVIRONMENT_DIM` | `20` | 激光雷达分区数量 |

---

## 状态空间与动作空间

### 状态空间（24维）

```
[l₁, l₂, ..., l₂₀, distance, theta, vx, wz]
```

| 维度 | 内容 | 范围 |
|------|------|------|
| 0~19 | 激光雷达20个分区最小距离（归一化） | [0, 1] |
| 20 | 到目标点距离（归一化） | [0, 1] |
| 21 | 到目标点角度偏差（归一化） | [-1, 1] |
| 22 | 当前线速度（归一化） | [0, 1] |
| 23 | 当前角速度（归一化） | [-1, 1] |

### 动作空间（2维）

| 维度 | 内容 | 范围 |
|------|--------|------|
| 0 | 线速度 | [0, 0.5] m/s |
| 1 | 角速度 | [-0.5, 0.5] rad/s |

---

## 奖励函数

| 情形 | 奖励 |
|------|------|
| 到达目标点（距离 < 0.3m） | +100 |
| 发生碰撞（激光 < 0.18m） | -100 |
| 距离惩罚 | -dist × 0.1 |
| 近障碍物惩罚（激光 < 0.5m） | -(0.5 - min_laser) × 1.0 |

---

## 网络结构

### Actor 网络
```
输入(24) → FC(800) → ReLU → FC(600) → ReLU → FC(2) → Tanh → 输出(2)
```

### Critic 网络（双Q网络）
```
输入: [state(24), action(2)]
→ FC(800) → ReLU → FC([800+2→600]) → ReLU → FC(1) → Q值
（两个独立Q网络，取较小值）
```

---

## 模型文件

训练完成后模型保存在 `pytorch_models/` 目录：

```
pytorch_models/
├── TD3_lidar_actor.pth          # 最新Actor模型
├── TD3_lidar_critic.pth         # 最新Critic模型
├── TD3_lidar_epoch1_actor.pth   # 第1轮评估时的备份
├── TD3_lidar_epoch2_actor.pth   # 第2轮评估时的备份
└── ...
```

将 `TD3_lidar_actor.pth` 复制到 `drl_navigator` 功能包使用：

```bash
cp pytorch_models/TD3_lidar_actor.pth \
   ~/robot_ws/src/drl_navigator/scripts/models/actor.pth
```

---

## 训练说明

**初期行为（正常现象）：**
- 小车频繁碰撞重置，这是探索阶段的正常行为
- 探索噪声从1.0开始衰减，前20万步动作基本随机

**收敛判断：**
- TensorBoard 中 `Episode/reward` 曲线持续上升
- 评估输出的 `Avg Collision` 逐渐下降
- 一般需要50万步以上才能看到明显避障能力

**训练中断恢复：**
```bash
# 修改 train_td3.py
LOAD_MODEL = True   # 改为True
# 重新运行，自动加载最新模型继续训练
python3 train_td3.py
```

---

## 常见问题

**Q：启动报错 `FileNotFoundError: roslaunch`**

```bash
# 确认roslaunch路径
which roslaunch
# 修改 lidar_env.py 中的路径为实际路径
```

**Q：`Environment initialized` 后小车不动**

检查 `step` 函数中是否误加了 `self.pause()`，训练时仿真应始终保持运行状态。

**Q：训练速度很慢**

使用 CPU 训练时速度较慢属正常现象。可适当减小 `MAX_TIMESTEPS` 先验证流程，或关闭 Gazebo GUI：

```xml
<!-- train.launch 中 -->
<arg name="gui" value="false"/>
```

**Q：Gazebo 崩溃后训练报错**

`reset` 函数中已加入服务重连逻辑，重启训练脚本即可：

```bash
# 清理残留进程
killall -9 gzserver gzclient rosmaster 2>/dev/null
# 重新训练
python3 train_td3.py
```
