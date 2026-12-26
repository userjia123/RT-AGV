# AGV智能枸杞运输系统 - Web控制平台

## 项目概述

这是一个基于Web的AGV（自动导引车）智能运输系统控制平台，专为枸杞运输场景设计。系统集成了3D地图可视化、ROS机器人控制、巡检任务管理和日志记录等功能。

## 主要功能

### 🌍 3D地图可视化
- 基于Three.js的交互式3D地图渲染
- PGM格式地图加载和显示
- 实时AGV位置跟踪和显示
- 地图编辑和保存功能

### 🤖 ROS集成与控制
- WebSocket连接ROS Bridge
- 实时接收机器人状态（位置、姿态、传感器数据）
- 发送导航目标点和速度控制指令
- 订阅摄像头画面实时显示

### 🚗 巡检任务管理
- 自定义巡检点添加和编辑
- 多轮次巡检配置（巡检次数、间隔时间）
- 自动导航到各个巡检点
- 实时巡检状态监控

### 📊 巡检日志系统（新增）
- **服务器端日志存储**：巡检日志保存到 `public/log/` 目录
- **按日期组织**：自动按日期创建文件夹（YYYY-MM-DD格式）
- **图片关联存储**：巡检快照图片与日志条目关联保存
- **Web界面查看**：通过"运行日志"页面查看历史记录
- **日期筛选**：按日期查看特定日期的巡检日志
- **图片查看器**：点击查看巡检快照大图
- **降级处理**：服务器不可用时自动使用localStorage

### 🗺️ 地图管理
- 地图图片保存和加载
- 场景配置编辑
- 解决方案管理

## 技术栈

### 前端
- **框架**: Vue 3.2.13 + TypeScript
- **UI组件库**: Arco Design Vue 2.57.0 + Element Plus 2.5.5
- **3D渲染**: Three.js 0.180.0 + three-pathfinding 1.3.0
- **ROS通信**: roslib 1.1.0
- **HTTP客户端**: axios 1.12.2
- **路由**: Vue Router 4.5.1
- **状态管理**: Vuex 4.1.0

### 后端
- **服务器**: Node.js + Express
- **API服务**: 地图保存、日志存储
- **文件存储**: 本地文件系统存储地图和日志

## 项目结构

```
web/
├── agv-web-visible/          # 前端Vue项目
│   ├── src/
│   │   ├── api/             # API请求封装
│   │   │   ├── request.js   # axios配置
│   │   │   ├── solutions.js # 解决方案API
│   │   │   └── patrolLogs.js # 巡检日志API（新增）
│   │   ├── assets/          # 静态资源
│   │   ├── router/          # 路由配置
│   │   ├── sdk/             # SDK工具库
│   │   ├── types/           # TypeScript类型定义
│   │   └── views/           # 页面组件
│   │       ├── EditPgmConfig.vue  # 场景编辑
│   │       ├── EditPgmMap.vue     # 地图编辑
│   │       ├── EditSolution.vue   # 方案管理
│   │       ├── Login.vue          # 登录页面
│   │       ├── RosMapView.vue     # ROS地图与导航
│   │       └── PatrolLogView.vue  # 运行日志查看（新增）
│   └── package.json
├── server/                   # 后端Node.js服务
│   ├── mapServer.js         # 地图和日志服务
│   └── package.json         # 后端依赖配置（新增）
└── public/                  # 公共资源目录
    ├── log/                 # 巡检日志存储目录（新增）
    │   ├── 2024-04-08/      # 按日期组织的日志文件夹
    │   │   ├── images/      # 快照图片目录
    │   │   └── *.json       # 日志文件
    └── map/                 # 地图文件目录
```

## 安装和运行

### 1. 前端项目

```bash
# 进入前端目录
cd agv-web-visible

# 安装依赖
yarn install --frozen-lockfile

# 启动开发服务器
yarn serve --host 127.0.0.1
```

前端将在 http://localhost:8080 启动。

### 2. 后端服务

```bash
# 进入后端目录
cd server

# 安装依赖
npm ci

# 启动服务
npm start
```

后端服务将在 http://localhost:3001 启动，提供以下API：
- 地图保存和加载
- 巡检日志存储和查询
- 图片文件服务

## 巡检日志系统使用指南

### 保存巡检日志

1. 在"地图与导航"页面配置巡检点
2. 启动巡检任务
3. 系统自动在到达每个巡检点时：
   - 保存摄像头快照到服务器
   - 记录巡检日志（时间、位置、轮次等信息）
   - 同时保存一份精简日志到localStorage（降级方案）

### 查看运行日志

1. 登录系统后，点击左侧菜单"ROS控制" → "运行日志"
2. 在运行日志页面：
   - 使用日期选择器筛选特定日期的日志
   - 查看日志列表（日期、时间、巡检点数、图片数等）
   - 点击"查看详情"查看完整日志信息
   - 点击快照图片查看大图

### 日志文件存储结构

巡检日志按日期自动组织：
```
public/log/
├── 2024-04-08/
│   ├── patrol_log_2024-04-08_10-30-00.json
│   ├── images/
│   │   ├── snapshot_round1_point1_2024-04-08_10-30-15.jpg
│   │   └── snapshot_round1_point2_2024-04-08_10-31-30.jpg
│   └── patrol_log_2024-04-08_14-20-00.json
├── 2024-04-09/
└── ...
```

### 日志文件格式

```json
{
  "id": "unique-id",
  "timestamp": "2024-04-08T10:30:00Z",
  "date": "2024-04-08",
  "patrolConfig": {
    "totalRounds": 3,
    "intervalSec": 10
  },
  "points": [
    {"x": 1.5, "y": 2.3, "yawDeg": 0}
  ],
  "logs": [
    {
      "timestamp": "2024-04-08T10:30:15Z",
      "round": 1,
      "pointIndex": 0,
      "point": {"x": 1.5, "y": 2.3, "yawDeg": 0},
      "robotPosition": {"x": "1.50", "y": "2.30", "yaw": "0.0"},
      "imageSaved": true,
      "imageFilename": "snapshot_round1_point1_2024-04-08_10-30-15.jpg"
    }
  ],
  "summary": {
    "totalPoints": 5,
    "totalRounds": 3,
    "completedRounds": 3,
    "imagesCount": 15
  }
}
```

## API文档

### 地图服务API

- `POST /api/save-map` - 保存地图图片
- `GET /api/map-list` - 获取已保存的地图列表

### 巡检日志API

- `POST /api/save-patrol-log` - 保存巡检日志（包含图片数据）
- `GET /api/patrol-logs` - 获取日志列表（支持日期筛选）
- `GET /api/patrol-log/:filename` - 获取日志详情
- `GET /api/patrol-images/:date/:filename` - 获取快照图片
- `GET /api/patrol-dates` - 获取有日志的日期列表

## 配置说明

### 前端配置
- ROS连接地址：默认 `ws://172.25.49.32:9090`
- 后端API地址：默认 `http://localhost:3001`
- 登录验证：基于localStorage的简单认证

### 后端配置
- 服务端口：3001
- 日志存储路径：`public/log/`
- 地图存储路径：`public/map/`

## 开发说明

### 前端开发
1. 主要业务逻辑在 `src/views/RosMapView.vue` 中
2. 巡检日志相关API调用封装在 `src/api/patrolLogs.js`
3. 新增的日志查看界面在 `src/views/PatrolLogView.vue`

### 后端开发
1. 所有API逻辑在 `server/mapServer.js` 中
2. 支持同时处理地图和日志请求
3. 实现了按日期自动创建文件夹的逻辑

## 故障排除

### 常见问题

1. **ROS连接失败**
   - 检查ROS Bridge服务是否运行
   - 确认网络连接和防火墙设置

2. **日志保存失败**
   - 检查后端服务是否运行（http://localhost:3001）
   - 确认 `public/log/` 目录有写入权限
   - 查看浏览器控制台错误信息

3. **图片无法显示**
   - 检查图片文件是否成功保存
   - 确认图片URL格式正确
   - 查看网络请求状态

4. **日期筛选无效**
   - 确认选择的日期有日志文件
   - 检查后端API响应数据

### 降级方案

当后端服务不可用时：
- 巡检日志会自动保存到浏览器的localStorage
- 可以导出localStorage中的日志数据
- 恢复网络连接后，建议手动同步数据

## 版本历史

### v1.0.1 (当前版本)
- 基础功能：3D地图、ROS控制、巡检任务
- 新增巡检日志系统
- 服务器端日志存储
- Web日志查看界面
- 按日期组织日志文件

### v1.0.0
- 初始版本：基础地图编辑和ROS控制功能

## 许可证

本项目仅供内部使用。

## 技术支持

如有问题，请联系项目维护团队。

---

**最后更新**: 2024年4月8日
**版本**: 1.0.1