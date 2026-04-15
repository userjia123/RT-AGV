# ROS导航系统说明文档

> 最后更新：2026年4月15日  
> 适用于：ROS Noetic，Ubuntu 20.04  
> 系统状态：TEB局部规划器（已从DRL切换），经过多轮参数优化

---

## 文档导航

- [第1章：系统概述](#第1章系统概述)
- [第2章：快速启动指南](#第2章快速启动指南)
- [第3章：系统架构详解](#第3章系统架构详解)
- [第4章：参数配置说明](#第4章参数配置说明)
- [第5章：接口说明](#第5章接口说明)
- [第6章：开发对接指南](#第6章开发对接指南)
- [第7章：测试验证方法](#第7章测试验证方法)
- [第8章：故障排除](#第8章故障排除)
- [第9章：扩展与定制](#第9章扩展与定制)
- [第10章：附录](#第10章附录)

---

## 第1章：系统概述

### 1.1 项目背景

本系统是一个基于ROS（机器人操作系统）的自主导航解决方案，集成Gazebo仿真、Cartographer SLAM建图、TEB局部规划器和全局路径规划。系统经过多轮优化，在保证安全的前提下实现了高效的导航性能。

### 1.2 系统架构总览

```
┌─────────────────────────────────────────────────────────────┐
│                     Gazebo仿真环境                          │
│  (warehouse.world / workshop.world)                         │
└────────────────────────────┬────────────────────────────────┘
                             │
┌────────────────────────────▼────────────────────────────────┐
│                    机器人模型加载                           │
│  (my_robot.urdf.xacro)                                      │
└────────────────────────────┬────────────────────────────────┘
                             │
┌────────────────────────────▼────────────────────────────────┐
│                    TF树构建系统                             │
│  ├── robot_state_publisher                                  │
│  └── joint_state_publisher                                  │
└────────────────────────────┬────────────────────────────────┘
                             │
┌────────────────────────────▼────────────────────────────────┐
│                    SLAM建图系统                             │
│  ├── cartographer_node (cartographer_imu.lua)               │
│  └── cartographer_occupancy_grid_node                       │
└────────────────────────────┬────────────────────────────────┘
                             │
┌────────────────────────────▼────────────────────────────────┐
│                    move_base导航栈                          │
│  ├── 全局代价地图 (static_layer + obstacle_layer)          │
│  ├── 局部代价地图 (obstacle_layer + inflation_layer)       │
│  ├── 全局规划器 (GlobalPlanner - A*算法)                   │
│  └── 局部规划器 (TebLocalPlannerROS - TEB算法)             │
└────────────────────────────┬────────────────────────────────┘
                             │
┌────────────────────────────▼────────────────────────────────┐
│                    速度控制输出                             │
│  (cmd_vel话题 → Gazebo控制器)                              │
└─────────────────────────────────────────────────────────────┘
```

### 1.3 技术栈

| 组件 | 技术/工具 | 版本/说明 |
|------|-----------|-----------|
| **操作系统** | Ubuntu | 20.04 LTS |
| **机器人框架** | ROS | Noetic |
| **仿真环境** | Gazebo | 11.x |
| **SLAM建图** | Cartographer | ROS集成版 |
| **全局规划器** | GlobalPlanner | A*算法 |
| **局部规划器** | TebLocalPlannerROS | 已从DRL切换 |
| **可视化** | RViz | ROS标准工具 |

### 1.4 当前状态

- **局部规划器**：TEB（Timed Elastic Band） - **当前启用**
- **DRL规划器**：已注释，可随时启用
- **速度性能**：最大线速度0.4m/s，角速度0.8rad/s（经过优化）
- **安全配置**：碰撞检测距离0.25m，膨胀半径0.4m
- **系统响应**：控制器频率20Hz，局部代价地图更新频率15Hz

### 1.5 优化历史

| 优化阶段 | 主要改进 | 效果 |
|----------|----------|------|
| **安全基础** | 修正参数不一致，增加安全裕度 | 减少突然碰撞 |
| **性能优化** | 提高速度、响应频率 | 导航更流畅 |
| **速度优化** | 线速度0.1→0.4m/s，角速度0.1→0.8rad/s | 速度提升300% |
| **规划器切换** | DRL → TEB | 更稳定的轨迹生成 |

---

## 第2章：快速启动指南

### 2.1 环境准备

```bash
# 1. 确认ROS环境已配置
echo $ROS_DISTRO  # 应返回"noetic"
source /opt/ros/noetic/setup.bash

# 2. 进入工作空间
cd /home/su/robot_ws

# 3. 编译系统（首次或代码更新后）
catkin_make
# 或仅编译特定包
catkin_make --pkg nav_global_planner
catkin_make --pkg drl_navigator

# 4. 配置环境变量
source devel/setup.bash
```

### 2.2 启动系统

#### 主启动方式（推荐）
```bash
# 使用drl_navigator_movebase.launch（当前主启动文件）
roslaunch nav_global_planner drl_navigator_movebase.launch
```

#### 备用启动方式
```bash
# 使用robot.launch（基础配置）
roslaunch nav_global_planner robot.launch
```

#### DRL模式（如需启用）
```bash
# 1. 修改启动文件，取消注释DRL相关配置
# 2. 重新启动
roslaunch nav_global_planner drl_navigator_standalone.launch
```

### 2.3 系统验证

```bash
# 1. 检查核心节点是否运行
rosnode list
# 应包含：/move_base, /gazebo, /robot_state_publisher等

# 2. 验证规划器配置
rosparam get /move_base/base_local_planner
# 应返回："teb_local_planner/TebLocalPlannerROS"

# 3. 检查关键参数
rosparam get /move_base/TebLocalPlannerROS/max_vel_x
# 应返回：0.4

rosparam get /move_base/controller_frequency
# 应返回：20.0

# 4. 验证传感器数据
rostopic hz /scan      # 激光雷达数据
rostopic hz /odom      # 里程计数据
rostopic hz /cmd_vel   # 速度命令

# 5. 打开RViz可视化
rosrun rviz rviz -d $(rospack find nav_global_planner)/rviz/rviz.rviz
```

### 2.4 发送导航目标

#### 方法1：使用RViz工具
1. 在RViz中打开配置好的rviz.rviz
2. 使用"2D Nav Goal"工具在地图上点击目标点
3. 观察机器人移动和路径规划

#### 方法2：命令行发送
```bash
# 发送目标点到(5.0, 3.0)，方向朝东
rostopic pub /move_base_simple/goal geometry_msgs/PoseStamped "header:
  seq: 0
  stamp:
    secs: $(date +%s)
    nsecs: 0
  frame_id: 'map'
pose:
  position:
    x: 5.0
    y: 3.0
    z: 0.0
  orientation:
    x: 0.0
    y: 0.0
    z: 0.0
    w: 1.0"
```

---

## 第3章：系统架构详解

### 3.1 组件关系图

```
drl_navigator_movebase.launch（主启动文件）
├── gazebo_ros/empty_world.launch (仿真环境)
├── robot_description (机器人URDF模型)
├── robot_state_publisher (机器人状态发布)
├── joint_state_publisher (关节状态发布)
├── cartographer_node (SLAM建图)
├── cartographer_occupancy_grid_node (栅格地图生成)
├── move_base (导航核心)
│   ├── move_base_params.yaml
│   ├── costmap_common_params.yaml (全局+局部)
│   ├── global_costmap_params.yaml
│   ├── local_costmap_params.yaml
│   ├── global_planner.yaml
│   └── teb_local_planner_params.yaml
└── rviz (可视化)
```

### 3.2 节点启动顺序和依赖关系

1. **仿真环境启动**（0-5秒）
   - Gazebo加载world文件（warehouse.world等）
   - 机器人模型spawn到仿真环境

2. **机器人状态管理**（5-10秒）
   - robot_state_publisher启动，发布TF变换
   - joint_state_publisher处理关节状态

3. **SLAM建图系统**（10-20秒）
   - cartographer_node开始建图
   - cartographer_occupancy_grid_node生成栅格地图

4. **导航系统启动**（20-25秒）
   - move_base加载所有配置文件
   - 代价地图初始化
   - 规划器就绪

5. **可视化界面**（全程）
   - RViz连接，显示地图、机器人、路径等

### 3.3 数据流

#### 传感器数据流：
```
激光雷达(/scan/velodyne_points) 
    → 代价地图障碍物层
    → 局部/全局规划器
    → 速度控制(/cmd_vel)
```

#### 定位数据流：
```
里程计(/odom) 
    → TF树(/tf)
    → 机器人定位
    → 路径规划
```

#### 控制数据流：
```
导航目标(/move_base_simple/goal)
    → 全局规划器
    → 全局路径(/move_base/GlobalPlanner/plan)
    → 局部规划器
    → 速度命令(/cmd_vel)
    → Gazebo控制器
```

### 3.4 关键配置文件加载顺序

```xml
<!-- move_base节点内部参数加载顺序 -->
<node pkg="move_base" type="move_base" name="move_base" output="screen">
    <!-- 1. 核心参数 -->
    <rosparam file="$(find nav_global_planner)/nav_lidar/move_base_params.yaml" command="load" />
    
    <!-- 2. 代价地图公共参数 -->
    <rosparam file="$(find nav_global_planner)/nav_lidar/costmap_common_params.yaml" command="load" ns="global_costmap" />
    <rosparam file="$(find nav_global_planner)/nav_lidar/costmap_common_params.yaml" command="load" ns="local_costmap" />
    
    <!-- 3. 代价地图专用参数 -->
    <rosparam file="$(find nav_global_planner)/nav_lidar/global_costmap_params.yaml" command="load" />
    <rosparam file="$(find nav_global_planner)/nav_lidar/local_costmap_params.yaml" command="load" />
    
    <!-- 4. 全局规划器参数 -->
    <rosparam file="$(find nav_global_planner)/nav_lidar/global_planner.yaml" command="load" />
    <param name="base_global_planner" value="global_planner/GlobalPlanner" />
    
    <!-- 5. 局部规划器参数 -->
    <rosparam file="$(find nav_global_planner)/nav_lidar/teb_local_planner_params.yaml" command="load" />
    <param name="base_local_planner" value="teb_local_planner/TebLocalPlannerROS" />
</node>
```

### 3.5 当前规划器配置

| 规划器类型 | 算法 | 配置文件 | 状态 |
|------------|------|----------|------|
| **全局规划器** | GlobalPlanner (A*算法) | `global_planner.yaml` | 启用 |
| **局部规划器** | TebLocalPlannerROS (TEB算法) | `teb_local_planner_params.yaml` | **当前启用** |
| **DRL规划器** | 深度强化学习 | `drl_navigator_movebase.yaml` | 注释状态，可启用 |

---

## 第4章：参数配置说明

### 4.1 代价地图参数

#### 公共代价地图参数（`costmap_common_params.yaml`）
| 参数 | 当前值 | 默认值 | 优化历史 | 说明 |
|------|--------|--------|----------|------|
| `footprint` | `[[0.18,0.20], [0.18,-0.20], [-0.18,-0.20], [-0.18,0.20]]` | 原始尺寸 | 增加0.02m安全裕度 | 机器人轮廓多边形 |
| `inflation_radius` | `0.4` | `0.35` | 0.35→0.4 | 膨胀半径，影响避障安全距离 |
| `cost_scaling_factor` | `12.0` | `2.0` | 2.0→10.0→12.0 | 代价缩放因子，值越大越"软" |
| `transform_tolerance` | `0.15` | `0.2` | 0.2→0.15 | TF变换容差，越小越及时 |
| `update_frequency` | `5.0` | `5.0` | 不变 | 代价地图更新频率 |
| `obstacle_range` | `2.5` | `2.5` | 不变 | 障碍物检测范围 |
| `raytrace_range` | `3.0` | `3.0` | 不变 | 射线追踪范围 |

#### 局部代价地图参数（`local_costmap_params.yaml`）
| 参数 | 当前值 | 优化历史 | 说明 |
|------|--------|----------|------|
| `update_frequency` | `15.0` | 10.0→15.0 | 提高局部地图更新频率 |
| `obstacle_range` | `3.0` | 2.5→3.0 | 增加障碍物检测范围 |
| `cost_scaling_factor` | `12.0` | 10.0→12.0 | 与公共配置保持一致 |
| `global_frame` | `odom` | 不变 | 局部代价地图坐标系 |
| `rolling_window` | `true` | 不变 | 滚动窗口模式 |
| `width/height` | `4.0` | 不变 | 局部地图尺寸 |

#### 全局代价地图参数（`global_costmap_params.yaml`）
| 参数 | 当前值 | 说明 |
|------|--------|------|
| `update_frequency` | `3.0` | 全局地图更新频率 |
| `global_frame` | `map` | 全局坐标系 |
| `static_map` | `true` | 使用静态地图 |

### 4.2 规划器参数

#### TEB局部规划器参数（`teb_local_planner_params.yaml`）
| 参数 | 当前值 | 优化历史 | 说明 |
|------|--------|----------|------|
| `max_vel_x` | `0.4` | 0.25→0.4 | 最大线速度（m/s） |
| `max_vel_x_backwards` | `0.2` | 0.15→0.2 | 最大倒车速度 |
| `max_vel_theta` | `0.8` | 0.6→0.8 | 最大角速度（rad/s） |
| `acc_lim_x` | `0.6` | 0.4→0.6 | 线加速度限制 |
| `acc_lim_theta` | `1.0` | 0.8→1.0 | 角加速度限制 |
| `min_turning_radius` | `0.0` | 不变 | 最小转弯半径（0=可原地转弯） |
| `wheelbase` | `0.30` | 不变 | 轮距（差速驱动机器人） |
| `xy_goal_tolerance` | `0.20` | 不变 | 位置容差（米） |
| `yaw_goal_tolerance` | `0.15` | 不变 | 朝向容差（弧度） |
| `min_obstacle_dist` | `0.008` | 不变 | 与障碍物最小距离 |
| `footprint_model` | `polygon` | circular→polygon | 轮廓模型（更精确） |

#### 全局规划器参数（`global_planner.yaml`）
| 参数 | 当前值 | 优化历史 | 说明 |
|------|--------|----------|------|
| `use_dijkstra` | `false` | 不变 | 使用A*算法（false） |
| `allow_unknown` | `true` | 不变 | 允许通过未知区域 |
| `default_tolerance` | `0.2` | 不变 | 目标点容差 |
| `cost_factor` | `5.0` | 3.0→5.0 | 代价因子，值越大路径越保守 |

#### DRL参数（`drl_navigator_movebase.yaml` - 注释状态）
| 参数 | 当前值 | 优化历史 | 说明 |
|------|--------|----------|------|
| `max_linear_velocity` | `0.4` | 0.1→0.4 | 最大线速度 |
| `max_angular_velocity` | `0.6` | 0.1→0.6 | 最大角速度 |
| `linear_gain` | `0.3` | 0.2→0.3 | 线速度增益 |
| `angular_gain` | `0.3` | 0.2→0.3 | 角速度增益 |
| `drl_activation_distance` | `0.6` | 0.3→0.6 | DRL激活距离 |
| `obstacle_threshold` | `200` | 240→200 | 障碍物阈值 |

### 4.3 move_base参数（`move_base_params.yaml`）
| 参数 | 当前值 | 优化历史 | 说明 |
|------|--------|----------|------|
| `controller_frequency` | `20.0` | 15.0→20.0 | 控制器频率（Hz） |
| `planner_frequency` | `5.0` | 不变 | 规划器频率（Hz） |
| `transform_tolerance` | `0.15` | 0.2→0.15 | TF变换容差（秒） |
| `controller_patience` | `15.0` | 不变 | 控制器耐心时间 |
| `planner_patience` | `5.0` | 不变 | 规划器耐心时间 |
| `recovery_behavior_enabled` | `true` | 不变 | 启用恢复行为 |
| `clearing_rotation_allowed` | `true` | 不变 | 允许清除旋转 |

### 4.4 碰撞检测参数
| 参数位置 | 参数 | 当前值 | 优化历史 | 说明 |
|----------|------|--------|----------|------|
| `lidar_env.py` | `COLLISION_DIST` | `0.25` | 0.18→0.25 | 训练环境碰撞距离 |
| `car_srvenv.py` | `COLLISION_DIST` | `0.25` | 0.2→0.25 | DRL服务碰撞距离 |

### 4.5 机器人配置
- **基座尺寸**：`0.305m × 0.230m`（base_link）
- **轮子位置**：x方向 ±0.1m，y方向 ±0.15m
- **轮子半径**：`0.06m`
- **安全裕度**：`0.03m` + `0.02m`额外安全裕度
- **传感器范围**：激光雷达，检测范围 `2.5-3.0m`

### 4.6 优化参数总结表

| 参数类别 | 关键参数 | 优化前 | 优化后 | 提升比例 |
|----------|----------|--------|--------|----------|
| **速度性能** | 最大线速度 | 0.1 m/s | 0.4 m/s | 300% |
| **速度性能** | 最大角速度 | 0.1 rad/s | 0.8 rad/s | 700% |
| **响应性能** | 控制器频率 | 15 Hz | 20 Hz | 33% |
| **安全性能** | 碰撞检测距离 | 0.18 m | 0.25 m | 39% |
| **安全性能** | 膨胀半径 | 0.35 m | 0.4 m | 14% |
| **规划性能** | 代价缩放因子 | 2.0 | 12.0 | 500% |

---

## 第5章：接口说明

### 5.1 话题（Topics）接口

#### 输入话题（系统接收）
| 话题 | 消息类型 | 说明 | 典型频率 |
|------|----------|------|----------|
| `/move_base_simple/goal` | `geometry_msgs/PoseStamped` | 导航目标点 | 按需 |
| `/scan` | `sensor_msgs/LaserScan` | 2D激光雷达数据 | 10-40Hz |
| `/velodyne_points` | `sensor_msgs/PointCloud2` | 3D激光雷达点云 | 5-20Hz |
| `/odom` | `nav_msgs/Odometry` | 里程计信息 | 30-100Hz |

#### 输出话题（系统发布）
| 话题 | 消息类型 | 说明 | 典型频率 |
|------|----------|------|----------|
| `/cmd_vel` | `geometry_msgs/Twist` | 速度控制命令 | 20Hz |
| `/move_base/GlobalPlanner/plan` | `nav_msgs/Path` | 全局规划路径 | 5Hz |
| `/move_base/TebLocalPlannerROS/local_plan` | `nav_msgs/Path` | 局部规划轨迹 | 20Hz |
| `/move_base/global_costmap/costmap` | `nav_msgs/OccupancyGrid` | 全局代价地图 | 2Hz |
| `/move_base/local_costmap/costmap` | `nav_msgs/OccupancyGrid` | 局部代价地图 | 5Hz |
| `/map` | `nav_msgs/OccupancyGrid` | Cartographer生成地图 | 1Hz |

#### 状态话题
| 话题 | 消息类型 | 说明 |
|------|----------|------|
| `/move_base/status` | `actionlib_msgs/GoalStatusArray` | 导航状态 |
| `/tf` | `tf2_msgs/TFMessage` | TF变换树 |

### 5.2 服务（Services）接口

#### DRL导航服务
| 服务 | 服务类型 | 请求 | 响应 | 说明 |
|------|----------|------|------|------|
| `DRLforSpeed` | `drl_navigator/srvmsgs` | `goal_x, goal_y` (float64) | `vx, wz` (float64) | DRL导航服务，根据当前状态和目标返回控制速度 |

**服务定义文件**：`/home/su/robot_ws/src/drl_navigator/srv/srvmsgs.srv`

```srv
float64 goal_x
float64 goal_y
---
float64 vx
float64 wz
```

#### Gazebo控制服务
| 服务 | 服务类型 | 说明 |
|------|----------|------|
| `/gazebo/pause_physics` | `std_srvs/Empty` | 暂停仿真 |
| `/gazebo/unpause_physics` | `std_srvs/Empty` | 恢复仿真 |
| `/gazebo/reset_world` | `std_srvs/Empty` | 重置仿真世界 |
| `/gazebo/set_model_state` | `gazebo_msgs/SetModelState` | 设置模型状态 |

### 5.3 消息类型说明

#### `geometry_msgs/PoseStamped` - 导航目标
```yaml
header:      # 头信息
  seq: 0     # 序列号
  stamp:     # 时间戳
    secs: 0
    nsecs: 0
  frame_id: "map"  # 坐标系
pose:        # 位姿
  position:  # 位置
    x: 5.0
    y: 3.0
    z: 0.0
  orientation: # 方向
    x: 0.0
    y: 0.0
    z: 0.0
    w: 1.0
```

#### `geometry_msgs/Twist` - 速度命令
```yaml
linear:   # 线速度
  x: 0.3  # 前进速度（m/s）
  y: 0.0
  z: 0.0
angular:  # 角速度
  x: 0.0
  y: 0.0
  z: 0.2  # 旋转速度（rad/s）
```

#### `nav_msgs/Path` - 规划路径
```yaml
header:     # 头信息
  frame_id: "map"
poses:      # 路径点列表
  - header: 
      frame_id: "map"
    pose:   # 每个点的位姿
      position: {x: 1.0, y: 2.0, z: 0.0}
      orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}
```

### 5.4 状态机说明

导航控制器使用状态机管理导航过程：

| 状态 | 说明 | 触发条件 |
|------|------|----------|
| `STATE_IDLE` | 空闲状态 | 系统启动后 |
| `STATE_NAVIGATING` | 正常导航 | 收到目标点后 |
| `STATE_OBSTACLE_AVOID` | 障碍物避让 | 检测到障碍物时 |
| `STATE_POSE_ADJUST` | 姿态调整 | 接近目标时 |
| `STATE_GOAL_REACHED` | 目标到达 | 到达目标容差内 |
| `STATE_ERROR` | 错误状态 | 规划失败或其他错误 |

---

## 第6章：开发对接指南

### 6.1 前端开发对接

#### 发送导航目标
```python
#!/usr/bin/env python3
import rospy
from geometry_msgs.msg import PoseStamped

def send_navigation_goal(x, y, theta=0.0, frame_id="map"):
    """
    发送导航目标点
    
    参数：
    x, y: 目标位置（米）
    theta: 目标朝向（弧度）
    frame_id: 坐标系，默认为"map"
    """
    rospy.init_node('navigation_client', anonymous=True)
    goal_pub = rospy.Publisher('/move_base_simple/goal', PoseStamped, queue_size=10)
    
    # 等待发布者就绪
    rospy.sleep(1.0)
    
    # 创建目标消息
    goal_msg = PoseStamped()
    goal_msg.header.frame_id = frame_id
    goal_msg.header.stamp = rospy.Time.now()
    goal_msg.pose.position.x = x
    goal_msg.pose.position.y = y
    goal_msg.pose.position.z = 0.0
    
    # 计算四元数（从yaw角）
    from tf.transformations import quaternion_from_euler
    q = quaternion_from_euler(0, 0, theta)
    goal_msg.pose.orientation.x = q[0]
    goal_msg.pose.orientation.y = q[1]
    goal_msg.pose.orientation.z = q[2]
    goal_msg.pose.orientation.w = q[3]
    
    # 发布目标
    goal_pub.publish(goal_msg)
    rospy.loginfo(f"导航目标已发送: ({x}, {y}), 朝向: {theta} rad")
    
    return True

# 使用示例
if __name__ == "__main__":
    try:
        # 发送目标到(5.0, 3.0)，朝向0度（朝东）
        send_navigation_goal(5.0, 3.0, 0.0)
    except rospy.ROSInterruptException:
        pass
```

#### 接收机器人状态
```python
#!/usr/bin/env python3
import rospy
from nav_msgs.msg import Odometry
from geometry_msgs.msg import Twist

class RobotMonitor:
    def __init__(self):
        rospy.init_node('robot_monitor')
        
        # 订阅里程计信息
        self.odom_sub = rospy.Subscriber('/odom', Odometry, self.odom_callback)
        
        # 订阅速度命令
        self.cmd_vel_sub = rospy.Subscriber('/cmd_vel', Twist, self.cmd_vel_callback)
        
        # 机器人当前状态
        self.current_pose = None
        self.current_velocity = None
        
    def odom_callback(self, msg):
        """处理里程计信息"""
        self.current_pose = msg.pose.pose
        linear_vel = msg.twist.twist.linear.x
        angular_vel = msg.twist.twist.angular.z
        
        rospy.loginfo_throttle(1.0, 
            f"位置: ({self.current_pose.position.x:.2f}, {self.current_pose.position.y:.2f}), "
            f"速度: {linear_vel:.2f} m/s, {angular_vel:.2f} rad/s")
    
    def cmd_vel_callback(self, msg):
        """处理速度命令"""
        self.current_velocity = msg
        rospy.loginfo_throttle(1.0,
            f"控制命令: 线速度={msg.linear.x:.2f}, 角速度={msg.angular.z:.2f}")
    
    def get_current_position(self):
        """获取当前位置"""
        if self.current_pose:
            return (self.current_pose.position.x, 
                    self.current_pose.position.y)
        return None
    
    def run(self):
        rospy.spin()

# 使用示例
if __name__ == "__main__":
    monitor = RobotMonitor()
    monitor.run()
```

#### 可视化数据
```python
#!/usr/bin/env python3
import rospy
import numpy as np

def visualize_navigation_data():
    """
    可视化导航数据的辅助函数
    """
    # 1. 在RViz中显示全局路径
    # 话题：/move_base/GlobalPlanner/plan (nav_msgs/Path)
    
    # 2. 在RViz中显示局部轨迹  
    # 话题：/move_base/TebLocalPlannerROS/local_plan (nav_msgs/Path)
    
    # 3. 在RViz中显示代价地图
    # 话题：/move_base/global_costmap/costmap (nav_msgs/OccupancyGrid)
    # 话题：/move_base/local_costmap/costmap (nav_msgs/OccupancyGrid)
    
    # 4. 在RViz中显示TEB轨迹点
    # 话题：/move_base/TebLocalPlannerROS/teb_markers (visualization_msgs/MarkerArray)
    
    rospy.loginfo("导航可视化数据已配置")
```

### 6.2 后端开发对接

#### 修改参数配置
```bash
# 1. 在线修改参数（临时生效）
rosparam set /move_base/TebLocalPlannerROS/max_vel_x 0.35
rosparam set /move_base/controller_frequency 15.0

# 2. 修改配置文件（永久生效）
# 编辑对应yaml文件，然后重新启动系统

# 3. 动态调参（需要dynamic_reconfigure支持）
rosrun rqt_reconfigure rqt_reconfigure
```

#### 扩展传感器接口
```yaml
# 在costmap_common_params.yaml中添加新传感器
obstacle_layer:
  observation_sources: scan velodyne_points new_sensor
  scan: {data_type: LaserScan, topic: /scan, marking: true, clearing: true}
  velodyne_points: {data_type: PointCloud2, topic: /velodyne_points, marking: true, clearing: true}
  new_sensor: {data_type: PointCloud2, topic: /new_sensor_topic, marking: true, clearing: true}
```

#### 集成新规划器
```xml
<!-- 在启动文件中修改局部规划器配置 -->
<node pkg="move_base" type="move_base" name="move_base" output="screen">
    <!-- ... 其他参数 ... -->
    
    <!-- 切换局部规划器 -->
    <param name="base_local_planner" value="dwa_local_planner/DWAPlannerROS" />
    <rosparam file="$(find nav_global_planner)/nav_lidar/dwa_local_planner_params.yaml" command="load" />
</node>
```

#### 调用DRL服务
```python
#!/usr/bin/env python3
import rospy
from drl_navigator.srv import srvmsgs

def call_drl_service(goal_x, goal_y):
    """
    调用DRL导航服务
    
    参数：
    goal_x, goal_y: 目标点坐标
    
    返回：
    (vx, wz): 线速度和角速度
    """
    rospy.wait_for_service('DRLforSpeed')
    try:
        drl_service = rospy.ServiceProxy('DRLforSpeed', srvmsgs)
        response = drl_service(goal_x, goal_y)
        rospy.loginfo(f"DRL响应: vx={response.vx:.2f}, wz={response.wz:.2f}")
        return response.vx, response.wz
    except rospy.ServiceException as e:
        rospy.logerr(f"服务调用失败: {e}")
        return None, None

# 使用示例
if __name__ == "__main__":
    rospy.init_node('drl_client')
    vx, wz = call_drl_service(5.0, 3.0)
    if vx is not None:
        print(f"获得控制速度: 线速度={vx:.2f}, 角速度={wz:.2f}")
```

### 6.3 C++接口示例

```cpp
// C++示例：发送导航目标
#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <tf/transform_datatypes.h>

void sendGoal(double x, double y, double yaw) {
    ros::NodeHandle nh;
    ros::Publisher goal_pub = nh.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 10);
    
    // 等待发布者连接
    while (goal_pub.getNumSubscribers() < 1 && ros::ok()) {
        ROS_INFO("等待订阅者连接...");
        ros::Duration(0.5).sleep();
    }
    
    geometry_msgs::PoseStamped goal;
    goal.header.frame_id = "map";
    goal.header.stamp = ros::Time::now();
    goal.pose.position.x = x;
    goal.pose.position.y = y;
    goal.pose.position.z = 0.0;
    
    // 设置朝向
    goal.pose.orientation = tf::createQuaternionMsgFromYaw(yaw);
    
    goal_pub.publish(goal);
    ROS_INFO("导航目标已发送: (%.2f, %.2f), yaw=%.2f", x, y, yaw);
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "navigation_client_cpp");
    sendGoal(5.0, 3.0, 0.0);
    return 0;
}
```

---

## 第7章：测试验证方法

### 7.1 单元测试

#### 参数验证测试
```bash
# 验证关键参数是否正确加载
./scripts/verify_parameters.sh

# 验证脚本内容示例
#!/bin/bash
echo "=== 参数验证测试 ==="

# 检查TEB参数
MAX_VEL_X=$(rosparam get /move_base/TebLocalPlannerROS/max_vel_x 2>/dev/null)
if [ "$MAX_VEL_X" = "0.4" ]; then
    echo "✓ TEB最大线速度: 0.4 m/s"
else
    echo "✗ TEB最大线速度错误: $MAX_VEL_X"
fi

# 检查控制器频率
CTRL_FREQ=$(rosparam get /move_base/controller_frequency 2>/dev/null)
if [ "$CTRL_FREQ" = "20.0" ]; then
    echo "✓ 控制器频率: 20.0 Hz"
else
    echo "✗ 控制器频率错误: $CTRL_FREQ"
fi

echo "=== 测试完成 ==="
```

#### 接口测试
```bash
# 测试话题发布/订阅
./scripts/test_topics.sh

# 测试服务调用
./scripts/test_services.sh
```

### 7.2 集成测试

#### 系统启动测试
```bash
# 1. 启动系统
roslaunch nav_global_planner drl_navigator_movebase.launch

# 2. 检查节点状态
rosnode list | grep -E "(move_base|gazebo|cartographer|rviz)"

# 3. 检查话题状态
rostopic list | grep -E "(cmd_vel|scan|odom|goal)"

# 4. 检查TF树
rosrun tf view_frames
```

#### 导航功能测试
```bash
# 1. 直线导航测试
./scripts/test_straight_navigation.sh

# 2. 转弯测试
./scripts/test_turn_navigation.sh

# 3. 避障测试
./scripts/test_obstacle_avoidance.sh

# 4. 目标到达测试
./scripts/test_goal_reaching.sh
```

### 7.3 性能测试

#### 计算性能测试
```bash
# 1. CPU使用率监控
top -p $(pgrep -f "move_base")

# 2. 内存使用监控
ps aux | grep move_base | grep -v grep

# 3. 规划频率测试
rostopic hz /move_base/TebLocalPlannerROS/local_plan

# 4. 控制频率测试
rostopic hz /cmd_vel
```

#### 延迟测试
```bash
# 1. 传感器到控制延迟
./scripts/test_latency.sh

# 2. TF变换延迟
rosrun tf tf_monitor
```

### 7.4 功能验证清单

| 测试项目 | 测试方法 | 预期结果 | 通过标准 |
|----------|----------|----------|----------|
| **建图功能** | 启动SLAM，移动机器人 | 地图逐渐生成 | 地图覆盖环境，无空洞 |
| **全局规划** | 发送远距离目标 | 生成全局路径 | 路径可行，避开已知障碍 |
| **局部规划** | 发送近距离目标 | 生成局部轨迹 | 轨迹平滑，符合动力学约束 |
| **避障能力** | 在路径上放置障碍物 | 成功避开障碍物 | 无碰撞，路径重新规划 |
| **目标到达** | 发送目标点 | 机器人到达目标 | 位置误差<0.2m，朝向误差<0.15rad |
| **速度性能** | 直线导航测试 | 达到设定速度 | 线速度接近0.4m/s，角速度接近0.8rad/s |
| **系统稳定性** | 长时间运行测试 | 系统稳定运行 | 无崩溃，无内存泄漏 |

### 7.5 自动化测试脚本

```bash
#!/bin/bash
# 自动化测试脚本示例：test_navigation_system.sh

echo "=== ROS导航系统自动化测试 ==="
echo "开始时间: $(date)"

# 1. 启动系统
echo "步骤1: 启动导航系统..."
roslaunch nav_global_planner drl_navigator_movebase.launch > launch.log 2>&1 &
LAUNCH_PID=$!
sleep 30  # 等待系统启动

# 2. 验证系统状态
echo "步骤2: 验证系统状态..."
if rosnode list | grep -q move_base; then
    echo "✓ move_base节点运行正常"
else
    echo "✗ move_base节点未运行"
    exit 1
fi

# 3. 发送测试目标
echo "步骤3: 发送测试目标..."
rostopic pub -1 /move_base_simple/goal geometry_msgs/PoseStamped "
header:
  frame_id: 'map'
pose:
  position: {x: 5.0, y: 0.0, z: 0.0}
  orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}"

# 4. 监控导航过程
echo "步骤4: 监控导航过程..."
TIMEOUT=60
START_TIME=$(date +%s)
while true; do
    CURRENT_TIME=$(date +%s)
    ELAPSED=$((CURRENT_TIME - START_TIME))
    
    if [ $ELAPSED -ge $TIMEOUT ]; then
        echo "✗ 导航超时"
        break
    fi
    
    # 检查是否到达目标
    # 这里可以添加更复杂的状态检查
    sleep 5
done

# 5. 清理
echo "步骤5: 清理测试环境..."
kill $LAUNCH_PID
sleep 5

echo "=== 测试完成 ==="
echo "结束时间: $(date)"
```

---

## 第8章：故障排除

### 8.1 常见问题及解决方法

#### 问题1：节点启动失败
**症状**：`roslaunch`命令报错，节点未启动

**可能原因**：
1. ROS环境未配置
2. 工作空间未编译
3. 依赖包缺失
4. 配置文件路径错误

**解决方法**：
```bash
# 1. 检查ROS环境
echo $ROS_DISTRO
source /opt/ros/noetic/setup.bash

# 2. 检查工作空间
cd /home/su/robot_ws
source devel/setup.bash

# 3. 重新编译
catkin_make clean
catkin_make

# 4. 检查依赖
rosdep install --from-paths src --ignore-src -r -y
```

#### 问题2：地图不显示
**症状**：RViz中地图空白，`/map`话题无数据

**可能原因**：
1. Cartographer未启动
2. 地图话题名称不匹配
3. TF变换错误

**解决方法**：
```bash
# 1. 检查Cartographer节点
rosnode list | grep cartographer

# 2. 检查地图话题
rostopic echo /map -n 1

# 3. 检查TF树
rosrun tf view_frames
rosrun tf tf_echo map odom

# 4. 检查launch文件配置
# 确保cartographer节点正确配置
```

#### 问题3：机器人不移动
**症状**：发送目标后机器人不动，`/cmd_vel`无输出

**可能原因**：
1. 规划器配置错误
2. 代价地图无数据
3. TF变换问题
4. 速度限制过低

**解决方法**：
```bash
# 1. 检查规划器配置
rosparam get /move_base/base_local_planner

# 2. 检查代价地图
rostopic echo /move_base/local_costmap/costmap -n 1 | head -20

# 3. 检查TF变换
rosrun tf tf_echo base_link odom

# 4. 检查速度参数
rosparam get /move_base/TebLocalPlannerROS/max_vel_x
rosparam get /move_base/TebLocalPlannerROS/max_vel_theta

# 5. 检查导航状态
rostopic echo /move_base/status
```

#### 问题4：规划失败
**症状**：规划器报错，无法生成路径

**可能原因**：
1. 目标点不可达
2. 代价地图障碍物过多
3. 规划器参数不合理

**解决方法**：
```bash
# 1. 检查目标点是否在已知区域
rostopic echo /map -n 1 | grep -A5 "info:"

# 2. 检查局部代价地图
rostopic echo /move_base/local_costmap/costmap -n 1 | grep -A5 "info:"

# 3. 调整规划器参数
rosparam set /move_base/TebLocalPlannerROS/xy_goal_tolerance 0.3
rosparam set /move_base/TebLocalPlannerROS/yaw_goal_tolerance 0.5

# 4. 尝试简化环境
# 移除部分障碍物，测试基础功能
```

#### 问题5：TF变换错误
**症状**：TF树不完整，坐标系转换失败

**可能原因**：
1. TF发布频率过低
2. 坐标系名称不一致
3. 时间戳不同步

**解决方法**：
```bash
# 1. 检查TF树完整性
rosrun rqt_tf_tree rqt_tf_tree

# 2. 检查TF发布频率
rostopic hz /tf

# 3. 检查transform_tolerance参数
rosparam get /move_base/transform_tolerance

# 4. 检查坐标系名称
rostopic echo /tf -n 1 | grep child_frame_id
```

### 8.2 调试命令

#### 系统状态检查
```bash
# 1. 节点状态
rosnode list
rosnode info /move_base

# 2. 话题状态
rostopic list
rostopic hz /cmd_vel
rostopic bw /scan

# 3. 服务状态
rosservice list
rosservice info /DRLforSpeed

# 4. 参数状态
rosparam list
rosparam get /move_base
```

#### 日志查看
```bash
# 1. 查看ROS日志
roscd
ls log/

# 2. 查看特定节点日志
rosrun rqt_console rqt_console

# 3. 实时日志监控
tail -f ~/.ros/log/latest/move_base*.log

# 4. 日志级别设置
rosparam set /move_base/log_level DEBUG
```

#### 性能监控
```bash
# 1. 系统资源监控
htop
nvidia-smi  # 如果使用GPU

# 2. ROS进程监控
rosrun rqt_top rqt_top

# 3. 网络延迟测试
ping localhost
rostopic hz /tf
```

### 8.3 性能优化建议

#### Gazebo性能优化
```bash
# 1. 降低Gazebo渲染质量
export GAZEBO_GPU_RAY=0
export GAZEBO_PLUGIN_PATH=/usr/lib/x86_64-linux-gnu/gazebo-11/plugins

# 2. 减少仿真更新频率
rosparam set /use_sim_time true
rosparam set /gazebo/physics/real_time_update_rate 500

# 3. 使用简单模型
# 在world文件中使用简化模型
```

#### Cartographer参数调整
```lua
-- 在cartographer_imu.lua中调整
TRAJECTORY_BUILDER_2D.num_accumulated_range_data = 1
POSE_GRAPH.optimize_every_n_nodes = 10
```

#### 代价地图优化
```yaml
# 在local_costmap_params.yaml中
update_frequency: 10.0  # 降低更新频率
publish_frequency: 2.0   # 降低发布频率
width: 3.0               # 减小地图尺寸
height: 3.0
```

#### TEB规划器优化
```yaml
# 在teb_local_planner_params.yaml中
no_inner_iterations: 3    # 减少内层迭代
no_outer_iterations: 2    # 减少外层迭代
enable_homotopy_class_planning: false  # 禁用多路径规划
```

---

## 第9章：扩展与定制

### 9.1 添加新传感器

#### 步骤1：配置传感器驱动
```bash
# 1. 安装传感器ROS驱动
sudo apt-get install ros-noetic-<sensor>-driver

# 2. 在launch文件中添加传感器节点
# 编辑drl_navigator_movebase.launch
```

#### 步骤2：配置代价地图
```yaml
# 在costmap_common_params.yaml中添加
obstacle_layer:
  observation_sources: scan velodyne_points new_camera
  new_camera:
    data_type: PointCloud2
    topic: /camera/depth/points
    marking: true
    clearing: true
    expected_update_rate: 1.0
    observation_persistence: 0.0
```

#### 步骤3：验证传感器数据
```bash
# 1. 启动传感器
roslaunch <sensor>_driver <sensor>.launch

# 2. 检查数据
rostopic echo /camera/depth/points -n 1

# 3. 可视化数据
rosrun rviz rviz
```

### 9.2 集成新规划器

#### 切换为DWA规划器
```bash
# 1. 安装DWA规划器（如果未安装）
sudo apt-get install ros-noetic-dwa-local-planner

# 2. 修改启动文件
# 注释TEB配置，启用DWA配置

# 3. 调整DWA参数
# 编辑dwa_local_planner_params.yaml
```

#### 配置文件示例
```xml
<!-- 在drl_navigator_movebase.launch中 -->
<node pkg="move_base" type="move_base" name="move_base" output="screen">
    <!-- ... 其他参数 ... -->
    
    <!-- 切换为DWA规划器 -->
    <param name="base_local_planner" value="dwa_local_planner/DWAPlannerROS" />
    <rosparam file="$(find nav_global_planner)/nav_lidar/dwa_local_planner_params.yaml" command="load" />
</node>
```

### 9.3 自定义机器人模型

#### 修改URDF模型
```xml
<!-- 编辑my_robot.urdf.xacro -->
<robot name="my_robot">
  <!-- 修改基座尺寸 -->
  <link name="base_link">
    <visual>
      <geometry>
        <box size="0.4 0.3 0.2"/>  <!-- 长宽高 -->
      </geometry>
    </visual>
  </link>
  
  <!-- 修改轮子配置 -->
  <joint name="left_wheel_joint" type="continuous">
    <origin xyz="0.0 0.15 0.0"/>
  </joint>
</robot>
```

#### 更新机器人轮廓
```yaml
# 在costmap_common_params.yaml中更新footprint
footprint: [[0.20, 0.15], [0.20, -0.15], [-0.20, -0.15], [-0.20, 0.15]]
```

### 9.4 创建新仿真环境

#### 步骤1：创建Gazebo world文件
```xml
<!-- 创建新的world文件，如my_environment.world -->
<?xml version="1.0" ?>
<sdf version="1.6">
  <world name="my_environment">
    <!-- 添加地面 -->
    <include>
      <uri>model://ground_plane</uri>
    </include>
    
    <!-- 添加墙壁 -->
    <model name="wall1">
      <pose>2.0 0.0 0.5 0 0 0</pose>
      <link name="link">
        <collision name="collision">
          <geometry>
            <box>
              <size>4.0 0.1 1.0</size>
            </box>
          </geometry>
        </collision>
      </link>
    </model>
  </world>
</sdf>
```

#### 步骤2：配置启动文件
```xml
<!-- 在drl_navigator_movebase.launch中修改world文件 -->
<include file="$(find gazebo_ros)/launch/empty_world.launch">
  <arg name="world_name" value="$(find nav_global_planner)/worlds/my_environment.world"/>
  <arg name="paused" value="false"/>
  <arg name="use_sim_time" value="true"/>
  <arg name="gui" value="true"/>
  <arg name="headless" value="false"/>
  <arg name="debug" value="false"/>
</include>
```

### 9.5 启用DRL规划器

#### 步骤1：取消注释相关配置
```xml
<!-- 在drl_navigator_movebase.launch中 -->
<!-- 启动DRL服务 -->
<node pkg="drl_navigator" type="move_srv.py" name="drl_service" output="screen" respawn="true">
    <env name="PYTHONPATH" value="$(env PYTHONPATH):$(find drl_navigator)/scripts" />
</node>

<!-- 设置DRL为局部规划器 -->
<rosparam file="$(find nav_global_planner)/nav_lidar/drl_navigator_movebase.yaml" command="load" ns="drl_navigator" />
<param name="base_local_planner" value="drl_navigator/DrlNavigator" />

<!-- 注释TEB配置 -->
<!-- <rosparam file="$(find nav_global_planner)/nav_lidar/teb_local_planner_params.yaml" command="load" /> -->
<!-- <param name="base_local_planner" value="teb_local_planner/TebLocalPlannerROS" /> -->
```

#### 步骤2：重新编译和启动
```bash
# 重新编译DRL包
catkin_make --pkg drl_navigator

# 启动系统
roslaunch nav_global_planner drl_navigator_movebase.launch
```

---

## 第10章：附录

### 10.1 配置文件路径索引

#### 导航配置文件
```
/home/su/robot_ws/src/nav_global_planner/nav_lidar/
├── move_base_params.yaml          # move_base核心参数
├── costmap_common_params.yaml     # 代价地图公共参数
├── global_costmap_params.yaml     # 全局代价地图参数
├── local_costmap_params.yaml      # 局部代价地图参数
├── global_planner.yaml            # 全局规划器参数
├── teb_local_planner_params.yaml  # TEB局部规划器参数
├── drl_navigator_movebase.yaml    # DRL规划器参数(move_base模式)
└── drl_navigator_params.yaml      # DRL规划器参数(独立模式)
```

#### 启动文件
```
/home/su/robot_ws/src/nav_global_planner/launch/
├── drl_navigator_movebase.launch      # 主启动文件（当前使用）
├── drl_navigator_standalone.launch    # DRL独立启动文件
├── robot.launch                       # 基础机器人启动文件
└── amcl.launch.xml                    # AMCL定位启动文件
```

#### SLAM配置文件
```
/home/su/robot_ws/src/nav_global_planner/config/cartographer/
├── cartographer.lua               # 基础配置
├── cartographer_imu.lua           # IMU增强配置（当前使用）
└── cartographer_odom.lua          # 里程计配置
```

#### DRL相关文件
```
/home/su/robot_ws/src/drl_navigator/
├── scripts/
│   ├── move_srv.py                # DRL服务实现
│   └── car_srvenv.py              # DRL环境接口
├── src/
│   └── navigation_controller.cpp  # 导航控制器
├── srv/
│   └── srvmsgs.srv                # DRL服务定义
└── include/
    └── navigation_controller.h    # 导航控制器头文件
```

#### 地图文件
```
/home/su/robot_ws/src/nav_global_planner/maps/
├── workshop/                      # 车间地图
├── warehouse/                     # 仓库地图
├── museum/                        # 博物馆地图
└── willow_garage_map/             # Willow车库地图
```

#### 仿真环境
```
/home/su/robot_ws/src/nav_global_planner/worlds/
├── workshop.world                 # 车间仿真环境
├── warehouse.world                # 仓库仿真环境
├── museum.world                   # 博物馆仿真环境
└── changku.world                  # 仓库环境
```

### 10.2 关键参数参考表

| 参数类别 | 参数名 | 当前值 | 建议范围 | 说明 |
|----------|--------|--------|----------|------|
| **速度参数** | `max_vel_x` | 0.4 | 0.1-0.8 | 最大线速度（m/s） |
| **速度参数** | `max_vel_theta` | 0.8 | 0.3-1.5 | 最大角速度（rad/s） |
| **安全参数** | `inflation_radius` | 0.4 | 0.3-0.6 | 膨胀半径（m） |
| **安全参数** | `cost_scaling_factor` | 12.0 | 5.0-20.0 | 代价缩放因子 |
| **响应参数** | `controller_frequency` | 20.0 | 10.0-30.0 | 控制器频率（Hz） |
| **响应参数** | `update_frequency` | 15.0 | 5.0-20.0 | 局部地图更新频率（Hz） |
| **精度参数** | `xy_goal_tolerance` | 0.2 | 0.1-0.5 | 位置容差（m） |
| **精度参数** | `yaw_goal_tolerance` | 0.15 | 0.05-0.3 | 朝向容差（rad） |

### 10.3 相关文档链接

#### ROS官方文档
- [ROS Wiki](http://wiki.ros.org/)
- [move_base文档](http://wiki.ros.org/move_base)
- [TEB规划器文档](http://wiki.ros.org/teb_local_planner)
- [Cartographer文档](https://google-cartographer-ros.readthedocs.io/)

#### 项目相关文档
- [优化历史记录](tasks/todo.md) - 详细记录所有优化步骤
- [经验教训](tasks/lessons.md) - 开发过程中的经验总结
- [CLAUDE.md](CLAUDE.md) - 项目工作流程说明

#### 学习资源
- [ROS Tutorials](http://wiki.ros.org/ROS/Tutorials)
- [Gazebo Tutorials](http://gazebosim.org/tutorials)
- [机器人导航入门](https://www.theconstructsim.com/category/ros-courses-list/robot-navigation-courses/)

### 10.4 团队联系方式

| 角色 | 联系方式 | 负责领域 |
|------|----------|----------|
| **系统架构师** | 邮箱：architect@example.com | 系统设计、架构规划 |
| **前端开发** | 邮箱：frontend@example.com | 用户界面、交互逻辑 |
| **后端开发** | 邮箱：backend@example.com | 导航算法、参数优化 |
| **测试工程师** | 邮箱：qa@example.com | 测试验证、性能评估 |

### 10.5 版本历史

| 版本 | 日期 | 说明 |
|------|------|------|
| v1.0 | 2026-04-15 | 初始版本，基于当前系统状态 |
| v0.9 | 2026-04-14 | 优化参数配置说明 |
| v0.8 | 2026-04-14 | 添加接口说明和开发指南 |
| v0.7 | 2026-04-14 | 创建基础文档结构 |

### 10.6 更新说明

1. **2026-04-15 v1.0**
   - 创建完整文档结构
   - 添加详细的参数配置说明
   - 完善开发对接指南
   - 添加故障排除章节
   - 更新所有文件路径和参数值

2. **后续更新计划**
   - 根据系统变更实时更新文档
   - 添加更多实际使用案例
   - 优化文档结构和可读性
   - 添加多语言支持（如需要）

---

## 文档维护说明

### 更新频率
- **重大变更**：系统架构或关键技术变更时立即更新
- **定期更新**：每月检查一次文档准确性
- **参数更新**：每次参数优化后更新相关章节

### 贡献指南
1. 发现文档错误或过时信息时，请及时通知维护人员
2. 添加新功能时，请同时更新相关文档章节
3. 修改参数配置时，请更新第4章参数配置说明

### 反馈渠道
- 文档问题：通过团队邮箱反馈
- 技术问题：创建GitHub Issue
- 改进建议：团队会议讨论

---

## 第11章：前端/后端任务执行模式

### 11.1 功能概述
系统新增前端/后端任务执行模式分离功能，允许用户选择任务执行方式：
- **前端模式**：保持现有逻辑，前端逐个发送巡逻点到ROS话题 `/move_base_simple/goal`
- **后端模式**：一次性将整个任务发送到新的ROS话题 `/task_command`，由任务执行器节点统一调度执行

### 11.2 新增ROS包

#### 11.2.1 task_msgs 消息包
- **位置**: `ros/task_msgs/`
- **消息类型**:
  - `TaskPoint.msg`：任务点定义（坐标、朝向、顺序、名称）
  - `TaskCommand.msg`：任务命令（巡检/运输任务参数）
  - `TaskStatus.msg`：任务状态反馈
- **编译**: `catkin_make --pkg task_msgs`

#### 11.2.2 task_executor 任务执行器包
- **位置**: `ros/task_executor/`
- **节点**: `task_executor_node.py`
- **功能**:
  - 订阅 `/task_command` 话题接收任务
  - 解析任务并发送目标点到导航栈
  - 发布 `/task_status` 话题反馈执行状态
  - 支持任务队列和优先级调度
- **启动**: `roslaunch task_executor task_executor.launch`

### 11.3 前端界面更新
1. **执行模式选择器**：在任务发布面板中添加"前端模式"/"后端模式"选择
2. **任务发送逻辑**：
   - 前端模式：调用现有 `sendPatrolGoal()` 或 `addTask()` API
   - 后端模式：发布任务到 `/task_command` 话题
3. **状态订阅**：订阅 `/task_status` 话题接收后端任务状态

### 11.4 使用指南

#### 11.4.1 部署步骤
1. 将 `ros/task_msgs/` 和 `ros/task_executor/` 复制到ROS工作空间的 `src/` 目录
2. 编译ROS包：
   ```bash
   cd ~/catkin_ws
   catkin_make --pkg task_msgs task_executor
   ```
3. 启动任务执行器：
   ```bash
   roslaunch task_executor task_executor.launch
   ```
4. 启动前端Web界面，连接ROS bridge

#### 11.4.2 测试流程
1. **前端模式测试**：
   - 选择"前端模式"，创建巡检任务
   - 验证目标点逐个发送到 `/move_base_simple/goal`
   
2. **后端模式测试**：
   - 选择"后端模式"，创建巡检任务
   - 验证任务命令发送到 `/task_command`
   - 观察任务执行器节点日志
   - 验证状态反馈到 `/task_status`

#### 11.4.3 故障排除
- **消息格式错误**：检查 `task_msgs` 消息定义与前端发送的数据结构是否匹配
- **任务不执行**：确认任务执行器节点已启动并订阅正确话题
- **状态不更新**：检查前端是否订阅 `/task_status` 话题

### 11.5 更新说明
- **2026-04-15**：新增前端/后端任务执行模式分离功能

---

**文档结束**

> 提示：本文档基于当前系统状态编写，实际使用时请根据具体环境调整参数和配置。