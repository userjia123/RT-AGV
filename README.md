# RT-AGV

**[中文使用指南](docs/guide-zh.md)** · [Try the demo](#try-the-demo) · [Task flow](#task-flow) · [Chassis](#chassis) · [Repository guide](#repository-guide)

[![RT-Thread 4.1.1](https://img.shields.io/badge/RT--Thread-4.1.1-c43530)](Chassis_drive/my_car/rt-thread/include/rtdef.h)
[![STM32F407VGT6](https://img.shields.io/badge/STM32-F407VGT6-1267a5)](Chassis_drive/my_car/cubemx/cubemx.ioc)
[![ROS Noetic](https://img.shields.io/badge/ROS-Noetic-22314e)](web/agv-web-visible/ros)
[![Vue 3](https://img.shields.io/badge/Vue-3-24835b)](web/agv-web-visible/package.json)
[![GPL v3](https://img.shields.io/badge/license-GPL--3.0-555555)](LICENSE)

RT-AGV is a four-wheel transport and inspection robot built for moving goji berries between workstations. An operator can mark stops on a map, send a delivery destination, and review snapshots from a patrol. ROS handles task messages and navigation goals. An STM32 running RT-Thread closes the motor speed loops.

| Plan a patrol | Review a run |
| --- | --- |
| [![Map with four numbered patrol stops](img/XJ_1.png)](img/XJ_1.png) | [![Patrol records with date filters and image counts](img/log104b0cec72e50bac402f720bbcc7de71c.png)](img/log104b0cec72e50bac402f720bbcc7de71c.png) |

## Preview the models

With Node.js and Yarn Classic 1.22, you can explore the five [glTF assets](web/agv-web-visible/public/model) without a login, ROS, or a backend. From the repository root, run

```sh
cd web/agv-web-visible
yarn install --frozen-lockfile
yarn serve --host 127.0.0.1
```

Open [the model viewer](http://localhost:8080/models) in a WebGL 2 browser. Select the carrier, forklift, pallet, shelf, or wall. Drag to orbit, scroll to zoom, or click the filename to download the original asset. The web models are scene props. For the mechanical design, open [the assembly](CAD/part/智能体装配体.SLDASM) in SOLIDWORKS with the entire [CAD directory](CAD) in place.

## Try the demo

**Start with the recorded patrols.** You only need Node.js and npm to read the sample data. The browser dashboard also uses Yarn Classic 1.22. Keep the services on a trusted development network. The demo login runs in the browser and the Express API accepts unauthenticated writes.

```sh
git clone --config core.autocrlf=false --recurse-submodules https://github.com/userjia123/RT-AGV.git
cd RT-AGV/web/server
npm ci
npm start
```

Open [the available dates](http://localhost:3001/api/patrol-dates) or [the records for April 15](http://localhost:3001/api/patrol-logs?date=2026-04-15). The sample archive contains **34 log files across four dates**, including 11 on April 15, 2026. Counts refer to files, not completed routes.

In a second terminal, start the dashboard from the repository root.

```sh
cd web/agv-web-visible
yarn install --frozen-lockfile
yarn serve --host 127.0.0.1
```

Open [the login page](http://localhost:8080/login). Use a demo account defined in [Login.vue](web/agv-web-visible/src/views/Login.vue), then choose **ROS控制 → 运行日志**. Select **2026-04-15** and open **查看详情** to inspect a stop and its image. This path works independently of ROS and the vehicle.

The Vue app uses Yarn Classic. The Express service uses npm. On Windows, use LF line endings for the frontend sources to satisfy Prettier.

## Task flow

The dashboard has two execution modes. In **frontend mode**, the browser sends one patrol goal at a time. In **backend mode**, it sends a task to a ROS executor, which advances through the stops as navigation results arrive.

```mermaid
flowchart LR
    UI[Vue dashboard] <-->|HTTP| Logs[Express · maps and logs]
    UI <-->|WebSocket| Bridge[rosbridge]
    Bridge <-->|Task and status| Exec[ROS task executor]
    Bridge -->|Direct goal| Nav[move_base]
    Exec -->|Next goal| Nav
    Nav -->|Result| Exec
    Nav -->|Velocity| Serial[rosserial]
    Serial <-->|UART| MCU[STM32 · RT-Thread]
```

The [ROS packages](web/agv-web-visible/ros) define the task messages and provide Python and C++ executors. Bring your own configured `move_base`, localization, odometry and sensor drivers for live navigation. For a first ROS check, the [Chinese guide](docs/guide-zh.md#ros-map) shows how to display the supplied map without commanding motion.

| Endpoint | Role |
| --- | --- |
| `8080` | Vue development server. Open `/rosmap` for navigation or `/patrol-logs` for history. |
| `3001` | [Express service](web/server/mapServer.js) for map PNGs, patrol JSON and camera images. |
| `9090` | ROS WebSocket endpoint. Enter the actual rosbridge URL in **ROS地址**. |
| `3000` and `8090` | Separate vehicle and dispatch interfaces referenced by the UI. Their servers are outside this checkout. |

## Chassis

The [rosserial thread](Chassis_drive/my_car/applications/mymain.cpp) receives `geometry_msgs/Twist` on `cmd_vel` and passes velocity commands to the [PID controller](Chassis_drive/my_car/my_app/pid.c). The board reports wheel speeds on `vel_M1` through `vel_M4` and publishes `sensor_msgs/Imu` on `imu`.

The checked-in project selects **UART1 at 57,600 baud** for rosserial and UART4 for the RT-Thread console. Import [Chassis_drive/my_car](Chassis_drive/my_car) into RT-Thread Studio after initializing the submodules. Check the [pin assignments and serial settings](docs/guide-zh.md#chassis) against your board before enabling the motors.

## Repository guide

| Area | Start here |
| --- | --- |
| Firmware | [RT-Thread project](Chassis_drive/my_car) · [Encoders and motor control](Chassis_drive/my_car/my_app) |
| Web | [Live map and patrol UI](web/agv-web-visible/src/views/RosMapView.vue) · [Log viewer](web/agv-web-visible/src/views/PatrolLogView.vue) · [Sample data](web/public/log) |
| ROS 1 | [Message definitions](web/agv-web-visible/ros/task_msgs/msg) · [Task executors](web/agv-web-visible/ros/task_executor) |
| Simulation | [URDF and Gazebo world](ros/robot_ws/src/my_robot_gazebo) · [Occupancy map](ros/robot_ws/src/msps/my_map.yaml) |
| Earlier prototypes | [Keil](keil测试) · [RT-Thread Studio](rt-threadstudio测试) · [STM32F407](stm32f407vgt6测试) · [URDF exports](keil测试/urdf) |
| Mechanical design | [SOLIDWORKS assembly and parts](CAD/part) · [Standard parts](CAD/标准件) · [STL](CAD/stl) |

The [navigation](ros/robot_ws/src/drl_navigator/README.md) and [TD3](ros/robot_ws/src/TD3/TD3_README.md) folders contain design notes. For controller source, training scripts and a TEB baseline, see the companion [TD3 Hybrid Navigation](https://github.com/userjia123/td3-hybrid-navigation) repository.

## Contributing and license

When reporting a problem, include the component, reproduction steps and relevant topic or API output. Remove private images, addresses and credentials from logs before sharing.

RT-AGV uses the [GNU GPL v3](LICENSE). The [AGV web visualization project](https://gitee.com/medicalprogrammer/agv-web-visible) is credited under its [MIT license](web/agv-web-visible/LICENSE). RT-Thread, the ROS packages and other third-party components retain their own notices.
