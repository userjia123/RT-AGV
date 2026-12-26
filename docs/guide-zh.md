# RT-AGV 中文使用指南

[English README](../README.md) · [查看巡检记录](#logs) · [显示 ROS 地图](#ros-map) · [执行任务](#tasks) · [底盘联调](#chassis) · [常见问题](#faq)

杞航是一套面向枸杞运输和车间巡检的四轮小车系统。操作员在网页上选点，ROS 处理导航目标，STM32 通过 RT-Thread 采集轮速、运行 PID 控制并回传 IMU 数据。

第一次使用时，可以先看一条巡检记录，再加载静态地图。前两步都不需要连接电机。只有准备验证目标执行时，才需要定位、导航和底盘。

| 想做的事 | 需要启动的组件 | 验证方法 |
| --- | --- | --- |
| 读取历史数据 | Node.js 日志服务 | 日期接口列出 4 个日期 |
| 在网页查看快照 | 日志服务、Vue 前端 | 选择 2026-04-15，列表有 11 份记录 |
| 显示静态地图 | Vue、ROS Master、map_server、rosbridge | 网页显示占用栅格，ROS 可以读到地图分辨率 |
| 运行巡检或运输任务 | 另配定位、导航、传感器和底盘，后端模式还需任务执行器 | 分别观察任务、导航结果和速度话题 |

<a id="logs"></a>
## 1. 查看巡检记录

### 获取工程

```sh
git clone --config core.autocrlf=false --recurse-submodules https://github.com/userjia123/RT-AGV.git
cd RT-AGV
git submodule status --recursive
```

输出应包含两个 `rosserial-melodic-v1.0.0` 和一个 `rt_vsnprintf_full-latest`。如果之前漏了子模块，在仓库根目录执行 `git submodule update --init --recursive`。下文每个新终端都从仓库根目录开始，ROS 命令使用 Bash。

### 终端 A · 地图与日志服务

使用 Node.js 和 npm，按 [服务端锁文件](../web/server/package-lock.json) 安装依赖。

```sh
cd web/server
npm ci
npm start
```

保持终端运行，打开 [日期列表](http://localhost:3001/api/patrol-dates)，原始样例应返回以下内容。

```json
{
  "success": true,
  "dates": ["2026-04-15", "2026-04-14", "2026-04-08", "2024-04-08"]
}
```

[日志目录](../web/public/log)里共有 34 份 JSON。每份文件可以包含多条记录，文件数不能直接换算成巡检轮数。想了解数据格式，可以沿着以下接口查看同一次记录。

| 只读请求 | 观察内容 |
| --- | --- |
| [GET /api/patrol-logs?date=2026-04-15](http://localhost:3001/api/patrol-logs?date=2026-04-15) | 列表里的 `filename`、`logsCount` 和 `imagesCount` |
| [GET /api/patrol-log/patrol_log_2026-04-15_09-59-03.json](http://localhost:3001/api/patrol-log/patrol_log_2026-04-15_09-59-03.json) | `log.logs` 中的轮次、点位、机器人位置和图片文件名 |
| `GET /api/patrol-images/{date}/{imageFilename}` | 将记录中的日期和文件名代入路径，读取对应 JPEG |
| [GET /api/map-list](http://localhost:3001/api/map-list) | 查看 [Web 端保存的地图 PNG](../web/public/map) |

### 终端 B · 浏览器界面

前端使用 Yarn Classic 1.22。请按 [yarn.lock](../web/agv-web-visible/yarn.lock) 安装。

```sh
cd web/agv-web-visible
yarn install --frozen-lockfile
yarn serve --host 127.0.0.1
```

**只看三维模型时，只需启动终端 B。** 在支持 WebGL 2 的浏览器中打开[模型预览](http://localhost:8080/models)，或点击 **场景方案生成 → 模型预览**。这个页面不需要登录、ROS、后端服务或实车。切换模型后，拖动旋转、滚轮缩放、右键平移。点击左下角的文件名可下载原始文件。

查看巡检记录时，请同时启动终端 A 和 B。

1. 访问 [登录页](http://localhost:8080/login)。演示账号见 [Login.vue 的 handleSubmit](../web/agv-web-visible/src/views/Login.vue#L46-L60)。登录成功会先进入地图编辑页。
2. 展开 **ROS控制 → 运行日志**，或进入 [巡检日志页](http://localhost:8080/patrol-logs)。
3. 点击最近日期 **2026-04-15**，再点 **查看详情**。对照上面的接口检查巡检点、时间和快照。点 **重置** 后再点 **刷新** 可重新读取全部日期。

![巡检日志列表，包含日期筛选、日志条目数和图片数](../img/log104b0cec72e50bac402f720bbcc7de71c.png)

> **部署范围**　登录判断在浏览器中完成。[Express 服务](../web/server/mapServer.js)允许跨域请求，保存接口没有登录校验。请在隔离的开发网络使用。接入实际车间前，先检查 [Vue 开发代理](../web/agv-web-visible/vue.config.js) 的外部目标和请求头日志，并为写入接口增加服务端鉴权。采集的新日志和图片会写入工作区，提交前检查 `git status`。

<a id="ros-map"></a>
## 2. 只显示 ROS 地图

本节假设 Linux 主机已配置 ROS 1 Noetic，并安装了 `map_server` 和 `rosbridge_server`。先用仓库中的静态地图检查网页通信。此时无需启动任务执行器，也不要向已连接的实车发送目标。

如果后续要运行第 3 节的后端任务，先构建自定义消息，再启动 rosbridge。**以下三组命令分别在三个终端运行。**

```bash
source /opt/ros/noetic/setup.bash
roscore
```

```bash
source /opt/ros/noetic/setup.bash
rosrun map_server map_server "$PWD/ros/robot_ws/src/msps/my_map.yaml"
```

```bash
source /opt/ros/noetic/setup.bash
# 如果已按下一节生成 task_msgs，在此加载消息工作空间
if [ -f "$HOME/rt_agv_ws/devel/setup.bash" ]; then
  source "$HOME/rt_agv_ws/devel/setup.bash"
fi
roslaunch rosbridge_server rosbridge_websocket.launch
```

打开 **ROS控制 → 地图与导航**，将 **ROS地址** 改成实际的 WebSocket 地址。同机使用 `ws://127.0.0.1:9090`，跨机则将主机名改为 ROS 主机的局域网地址。点击 **连接ROS**，选择 **查看**。

在另一个已加载 ROS 环境的终端运行 `rostopic echo -n 1 /map/info/resolution`，应看到约 `0.05` 米/像素。地图位置和分辨率来自 [my_map.yaml](../ros/robot_ws/src/msps/my_map.yaml)，请把它与同目录的 [my_map.pgm](../ros/robot_ws/src/msps/my_map.pgm) 一起使用。网页的 **保存地图** 功能单独生成 PNG。

![历史联调截图，左侧为网页栅格地图，右侧为 ROS 可视化](../img/ROS_XJ.png)

静态地图只能验证地图发布与显示。机器人位置需要 `/amcl_pose` 或 `/odom`，相机预览需要 `/camera/image_raw/compressed`，导航还需要坐标变换、定位、传感器和可用的 `move_base`。

<a id="tasks"></a>
## 3. 从网页发布任务

[地图页面](../web/agv-web-visible/src/views/RosMapView.vue)提供两种执行模式。**前端模式**下，浏览器根据导航结果继续发出下一巡检点，执行期间要保持页面打开。**后端模式**下，浏览器把整项任务交给 ROS 节点。端口 3001 的服务只负责保存和读取数据。

### 准备 ROS 消息与 Python 执行器

任务代码在 [web/agv-web-visible/ros](../web/agv-web-visible/ros)。构建目录由 Catkin 在本地生成。以下示例只编译 [task_msgs](../web/agv-web-visible/ros/task_msgs)，直接用 Python 3 运行节点。需要 ROS Noetic 的 Catkin、消息生成工具、`rospy`、`std_msgs`、`geometry_msgs` 和 `move_base_msgs`。

```bash
source /opt/ros/noetic/setup.bash
mkdir -p "$HOME/rt_agv_ws/src"
ln -s "$PWD/web/agv-web-visible/ros/task_msgs" "$HOME/rt_agv_ws/src/task_msgs"
cd "$HOME/rt_agv_ws"
catkin_make
source devel/setup.bash
rosmsg show task_msgs/TaskCommand
```

软链接只需创建一次。确认 `roscore` 已运行，并在加载了同一工作空间的终端启动或重启 rosbridge。在**仓库根目录**另开终端启动 [Python 执行器](../web/agv-web-visible/ros/task_executor/src/task_executor_node.py)。

```bash
source /opt/ros/noetic/setup.bash
source "$HOME/rt_agv_ws/devel/setup.bash"
python3 web/agv-web-visible/ros/task_executor/src/task_executor_node.py
```

若要研究 [C++ 执行器](../web/agv-web-visible/ros/task_executor/src/TaskExecutor.cpp)，需把 `task_executor` 包也加入工作空间，准备 C++17、`tf2` 和 `tf2_geometry_msgs`。[启动文件](../web/agv-web-visible/ros/task_executor/launch/task_executor.launch)默认选择 C++。两种执行器监听相同的话题，联调时只运行其中一种。

### 跟踪一次巡检

1. 先在仿真中确认 `move_base` 已就绪。进入 **地图与导航 → 发布任务**，选择 **巡检任务**、**后端模式**和一辆空闲车辆。[默认车辆列表](../web/agv-web-visible/src/utils/vehicleManager.ts)来自模拟数据，选中车辆不会自动切换 ROS 命名空间。
2. 在可通行区域添加巡检点，设置朝向、巡检次数和停留间隔。首次测试可选两个点、一轮。确认目标无误后点击 **开始巡检**。
3. 观察 `/task_command` 是否出现本次任务，再用 `rostopic echo /task_status` 按 `task_id` 跟踪进度。Python 执行器收到导航成功结果后才推进到下一点。运输模式当前只发送 `destinations[0]`。

| 话题 | 消息类型 | 用途 |
| --- | --- | --- |
| `/task_command` | [task_msgs/TaskCommand](../web/agv-web-visible/ros/task_msgs/msg/TaskCommand.msg) | 网页下发巡检点、轮次或运输目的地 |
| `/task_status` | [task_msgs/TaskStatus](../web/agv-web-visible/ros/task_msgs/msg/TaskStatus.msg) | 执行器返回状态、进度和消息 |
| `/move_base_simple/goal` | `geometry_msgs/PoseStamped` | 浏览器或执行器发布单个目标 |
| `/move_base/result` | `move_base_msgs/MoveBaseActionResult` | 导航返回结果，Python 节点处理成功和中止 |
| `/initialpose` | `geometry_msgs/PoseWithCovarianceStamped` | 网页发送初始位姿 |
| `/cmd_vel` | `geometry_msgs/Twist` | 底盘速度指令，手动控制也会使用此话题 |

![早期巡检界面中的四个有序目标点](../img/XJ_1.png)

<a id="chassis"></a>
## 4. 底盘与串口联调

使用 RT-Thread Studio 导入 [Chassis_drive/my_car](../Chassis_drive/my_car) 中的现有工程。主工程的 [CubeMX 配置](../Chassis_drive/my_car/cubemx/cubemx.ioc)选择 STM32F407VGT6，[内核版本](../Chassis_drive/my_car/rt-thread/include/rtdef.h)为 4.1.1。根目录里的多个“测试”文件夹保留了其他阶段的实验工程。

| 功能 | 工程配置 | 引脚 |
| --- | --- | --- |
| 电机 PWM | TIM1 CH1–CH4 | PE9、PE11、PE13、PE14 |
| 四组编码器 | TIM3、TIM4、TIM5、TIM8 | PA6/PB5、PD12/PD13、PA0/PA1、PC6/PC7 |
| rosserial | UART1，57600，8N1 | PA9 TX、PA10 RX |
| RT-Thread 控制台 | UART4 | PC10 TX、PC11 RX |

[rtconfig.h](../Chassis_drive/my_car/rtconfig.h)指定 `ROSSERIAL_UART_NAME` 为 `uart1`。串口速率来自 [rosserial 子模块](../Chassis_drive/my_car/packages/rosserial-melodic-v1.0.0) 的 `port/RTTHardware.h`。如使用另行编译的固件，先核对实际串口设置。

先保持电机驱动禁用，检查主机上的串口设备名。以下示例假设已安装 `rosserial_python`，设备为 `/dev/ttyUSB0`，并已有 ROS Master。

```bash
source /opt/ros/noetic/setup.bash
rosrun rosserial_python serial_node.py _port:=/dev/ttyUSB0 _baud:=57600
```

在另一个 ROS 终端运行 `rostopic hz /vel_M1` 和 `rostopic echo -n 1 /imu`，确认能收到数据。检查速度和姿态数值是否合理后再做运动测试。

- [mymain.cpp](../Chassis_drive/my_car/applications/mymain.cpp)从 `cmd_vel` 取出 `linear.x`、`linear.y` 和 `angular.z`，将速度指令写入消息队列，由 [PID 线程](../Chassis_drive/my_car/my_app/pid.c) 读取。
- [编码器代码](../Chassis_drive/my_car/my_app/my_encoder.c)设定轮径 60 mm、每转 330 线、四倍频。更换轮组后应先核对这些参数。
- 固件发布 `vel_M1` 至 `vel_M4` 和 `imu`。网页订阅的 `/odom` 需要上位机提供里程计节点。

<a id="faq"></a>
## 5. 常见问题

| 现象 | 检查方法 |
| --- | --- |
| Windows 报大量 Prettier 换行错误 | 在前端目录运行 `git ls-files --eol src/App.vue`。如果看到 `i/lf w/crlf`，可按第 1 节克隆到新目录，原工作区保留不动。 |
| 网页打开了，日志列表为空 | 从浏览器所在机器访问日期接口。[日志客户端](../web/agv-web-visible/src/api/patrolLogs.js)和地图保存逻辑默认访问 `localhost:3001`。远程打开网页时，`localhost` 指浏览器所在机器。 |
| 修改样例后出现 Git 变更 | 既有地图和巡检样例仍受版本控制。新增的地图 PNG、日志和快照默认只保存在本地。 |
| 端口 8090 或 3000 连接失败 | [WebSocket 客户端](../web/agv-web-visible/src/sdk/web-socket/WebSocketClient.ts)和[车辆接口](../web/agv-web-visible/src/api/request.js)引用了独立的调度服务。当前仓库没有对应服务端，查看历史日志不需要它们。 |
| 地图正常，发布任务后没有进度 | 分别用 `rostopic info /task_command` 和 `rostopic info /move_base/result` 检查执行器订阅、导航结果发布和 ROS 环境。确认 rosbridge 启动前已加载自定义消息。 |
| 找不到 TD3 训练脚本或启动文件 | 这里保留了 [导航说明](../ros/robot_ws/src/drl_navigator/README.md)、[训练笔记](../ros/robot_ws/src/TD3/TD3_README.md)、[模型与场景](../ros/robot_ws/src/my_robot_gazebo)。完整控制器和训练脚本见 [TD3 Hybrid Navigation](https://github.com/userjia123/td3-hybrid-navigation)。 |

## 6. 历史工程与模型

[网页模型目录](../web/agv-web-visible/public/model)中的 5 个文件随 Git 一起下载，所需贴图已嵌入模型。开发服务器和生产构建使用相同的 /model/ 路径。网页车型用于演示场景，机械尺寸请以第 7 节的装配体为准。

| 预览对象 | 模型文件 |
| --- | --- |
| ZB50 背负车 | [agv.gltf](../web/agv-web-visible/public/model/agv.gltf) |
| ZPC20 叉车 | [agv2.gltf](../web/agv-web-visible/public/model/agv2.gltf) |
| 托盘及货物 | [pallet.gltf](../web/agv-web-visible/public/model/pallet.gltf) |
| 货架 | [shelf.glb](../web/agv-web-visible/public/model/shelf.glb) |
| 墙体 | [wall.gltf](../web/agv-web-visible/public/model/wall.gltf)，网页中隐藏了导出时附带的地面 |

### 历史工程

| 目录 | 内容 |
| --- | --- |
| [Keil](../keil测试) · [RT-Thread Studio](../rt-threadstudio测试) · [STM32F407](../stm32f407vgt6测试) | 早期固件、测试源码和对应的工程配置 |
| [URDF 导出版本](../keil测试/urdf) | 保留各版描述文件、网格、配置和启动文件。使用时保持同一版本的目录结构。 |
| [Blender](../ros/blender) · [场景资源](../ros/world) | 编辑用模型、材质和贴图 |
| [Gazebo](../ros/robot_ws/src/my_robot_gazebo) | 小车描述文件和仓库场景 |

## 7. 机械资料与许可

保留整个 [CAD 目录](../CAD)，用 SOLIDWORKS 2024 打开[智能体装配体.SLDASM](../CAD/part/智能体装配体.SLDASM)。装配体引用 14 个不同的零件文件，分布在 [part](../CAD/part)、[75mm 麦轮](../CAD/part/75mm麦轮) 和 [标准件](../CAD/标准件)。直接克隆即可获得这 4 个标准件，无需安装整套零件库。

如果打开时提示找不到文件，在 SOLIDWORKS 打开对话框中选中装配体，点击“参考”，将缺失项指向上述目录中的同名文件。[TPDB-206-2020.STL](../CAD/stl/TPDB-206-2020.STL) 是单独导出的网格，装配时使用标准件目录中的原生零件。

仓库采用 [GPLv3](../LICENSE)。前端基于[医码当先的 AGV Web 可视化项目](https://gitee.com/medicalprogrammer/agv-web-visible)，保留其 [MIT 许可](../web/agv-web-visible/LICENSE)。RT-Thread、ROS 包和第三方依赖保留各自的许可声明。
