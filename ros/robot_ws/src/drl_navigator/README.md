# drl_navigator

基于深度强化学习（TD3）的 ROS 导航功能包，支持作为 move_base 局部规划器插件使用，也支持独立运行模式。

---

## 功能概述

- **全局路径跟踪**：基于纯追踪算法跟随 global_planner 规划的路径
- **DRL 动态避障**：检测到前方障碍物时，切换到 TD3 强化学习网络进行局部避障
- **双模式支持**：可作为 move_base 插件使用，也可独立运行
- **状态机架构**：清晰的导航状态管理，包含错误恢复机制

---

## 系统架构

```
外部目标输入 (RViz / move_base)
          │
          ▼
 navigation_controller
 ┌─────────────────────────────┐
 │  STATE_IDLE                 │  等待 costmap 和路径
 │  STATE_NAVIGATING           │  纯追踪算法跟路径
 │  STATE_OBSTACLE_AVOID       │  TD3 网络避障
 │  STATE_POSE_ADJUST          │  终点姿态调整
 │  STATE_GOAL_REACHED         │  到达目标
 │  STATE_ERROR                │  错误处理
 └─────────────────────────────┘
          │ 障碍物检测触发
          ▼
   DRLforSpeed 服务 (move_srv.py)
          │
          ▼
   car_srvenv.py (环境感知)
   ├─ Velodyne 点云 → 20维激光状态
   └─ /odom → 机器人位姿和速度
```

---

## 依赖

### ROS 包
- `roscpp` / `rospy`
- `nav_core`
- `costmap_2d`
- `tf`
- `nav_msgs`
- `geometry_msgs`
- `sensor_msgs`
- `pluginlib`

### Python 环境
- Python 3.8
- PyTorch
- NumPy

```bash
conda activate ros_drl
pip install torch numpy
```

---

## 安装

```bash
cd ~/robot_ws/src
git clone <your_repo_url> drl_navigator
cd ~/robot_ws
catkin_make --pkg drl_navigator
source devel/setup.bash
```

---

## 使用方式

### 模式一：独立运行

不依赖 move_base，自行管理 global_planner 和 costmap。

```bash
roslaunch drl_navigator navigation.launch
```

启动后在 RViz 中使用 **2D Nav Goal** 发布目标点，节点会自动：
1. 将目标转发给 global_planner
2. 接收规划路径
3. 开始导航

**话题说明：**

| 话题 | 类型 | 说明 |
|------|------|------|
| `/move_base_simple/goal` | `geometry_msgs/PoseStamped` | 导航目标输入 |
| `/cmd_vel` | `geometry_msgs/Twist` | 速度指令输出 |
| `/global_planner/goal` | `geometry_msgs/PoseStamped` | 转发给规划器的目标 |
| `/global_planner/planner/plan` | `nav_msgs/Path` | 接收全局路径 |
| `/global_planner/costmap/costmap` | `nav_msgs/OccupancyGrid` | 代价地图 |

**自定义话题名（launch 参数）：**

```xml
<node pkg="drl_navigator" type="drl_navigator_node" name="navigation_controller">
    <param name="costmap_topic" value="/global_planner/costmap/costmap" />
    <param name="plan_topic"    value="/global_planner/planner/plan" />
</node>
```

---

### 模式二：move_base 插件

将 DRL 避障作为 move_base 的局部规划器插件使用。

在 move_base 的 launch 文件中指定插件：

```xml
<node pkg="move_base" type="move_base" name="move_base">
    <param name="base_local_planner" value="drl_navigator/DRLNavigator" />
    <rosparam file="$(find drl_navigator)/config/drl_planner.yaml" command="load" />
</node>
```

插件模式下，move_base 统一管理 TF、costmap 和路径规划，`navigation_controller` 只负责速度计算和避障。

---

## 参数说明

### navigation_controller 参数

| 参数 | 默认值 | 说明 |
|------|--------|------|
| `base_frame` | `base_footprint` | 机器人基坐标系 |
| `map_frame` | `map` | 地图坐标系 |
| `drl_service_name` | `DRLforSpeed` | DRL 服务名称 |
| `obstacle_threshold` | `240` | 障碍物代价阈值 |
| `safe_cost_threshold` | `100` | 安全路径代价阈值 |
| `obstacle_check_distance` | `40` | 前方检查路径点数量 |
| `drl_activation_distance` | `0.3` | 切换回正常导航的距离阈值 |
| `goal_tolerance` | `0.3` | 目标到达容忍距离（米）|
| `max_linear_velocity` | `0.3` | 最大线速度（m/s）|
| `max_angular_velocity` | `0.3` | 最大角速度（rad/s）|
| `costmap_topic` | `/global_planner/costmap/costmap` | costmap 话题 |
| `plan_topic` | `/global_planner/planner/plan` | 路径话题 |

### DRL 环境参数（car_srvenv.py）

| 参数 | 值 | 说明 |
|------|-----|------|
| `environment_dim` | `20` | 激光扫描分区数量 |
| `GOAL_REACHED_DIST` | `0.3 m` | 临时目标到达距离 |
| `COLLISION_DIST` | `0.2` | 碰撞检测阈值（缩放后） |

---

## DRL 服务接口

**服务名：** `DRLforSpeed`  
**服务类型：** `drl_navigator/srvmsgs`

```
# 请求
float64 goal_x    # 临时目标点 x（map 坐标系）
float64 goal_y    # 临时目标点 y（map 坐标系）
---
# 响应
float64 vx        # 线速度指令
float64 wz        # 角速度指令
```

**特殊返回值：**

| vx | wz | 含义 |
|----|-----|------|
| -1 | -1 | 已到达临时目标点 → 切回正常导航 |
| -2 | -2 | 检测到碰撞 → 后退处理 |

---

## 状态机说明

```
         新目标到达
            │
            ▼
         STATE_IDLE
     等待 costmap + 路径
            │ 数据就绪
            ▼
      STATE_NAVIGATING ◄────────────────────┐
      纯追踪算法跟路径                       │
            │                               │
     ┌──────┴──────┐                        │
     │ 检测到障碍物 │                   避障成功/障碍消失
     ▼             │                        │
STATE_OBSTACLE_AVOID                        │
   TD3网络避障  ───────────────────────────►┘
                          │ 碰撞
                          ▼
                       后退0.05m/s

      STATE_NAVIGATING
            │ 距终点<0.05m
            ▼
      STATE_POSE_ADJUST
       调整终点朝向
            │ 朝向误差<0.1rad
            ▼
     STATE_GOAL_REACHED
          停止
```

---

## 模型文件

TD3 模型文件需放置在：

```
drl_navigator/scripts/models/actor.pth
```

模型输入为 **24 维**状态向量：
- 前20维：Velodyne 点云处理后的 20 个方向最小距离（前方180度均分）
- 后4维：到目标距离、角度偏差、当前线速度、当前角速度

模型输出为 **2 维**动作：
- `output[0]`：线速度，映射到 [0, 0.5] m/s
- `output[1]`：角速度，映射到 [-0.5, 0.5] rad/s

---

## 常见问题

**Q：启动后一直显示 "Waiting for global path"**  
A：检查 global_planner 是否收到目标点，确认 `/global_planner/goal` 话题有数据。

**Q：TF transform failed 错误**  
A：Cartographer 做 loop closure 时会短暂中断 TF，代码已做容错处理，会自动重试，不影响导航。

**Q：小车速度很慢**  
A：调整 `max_linear_velocity` 参数，同时检查 `move_srv.py` 中的速度缩放系数。

**Q：DRL 服务调用失败**  
A：确认 `move_srv.py` 节点正常运行，检查 conda 环境是否激活，模型文件路径是否正确。

---

## 文件结构

```
drl_navigator/
├── CMakeLists.txt
├── package.xml
├── README.md
├── config/
│   └── cartographer/
├── include/
│   └── drl_navigator/
│       └── navigation_controller.h
├── nav_lidar/
│   ├── costmap_common_params.yaml
│   ├── global_costmap_params.yaml
│   └── global_planner.yaml
├── scripts/
│   ├── move_srv.py          # DRL 服务节点
│   ├── car_srvenv.py        # 环境感知
│   └── models/
│       └── actor.pth        # TD3 模型文件
├── src/
│   ├── drl_navigator.cpp    # 插件模式实现
│   ├── navigation_controller.cpp  # 独立模式实现
│   └── navigation_controller_node.cpp
└── srv/
    └── srvmsgs.srv
```
