## Workflow Orchestration

### 1. Plan Node Default

- Enter plan mode for ANY non-trivial task (3+ steps or architectural decisions)

- If something goes sideways, STOP and re-plan immediately - don't keep pushing

- Use plan mode for verification steps, not just building

- Write detailed specs upfront to reduce ambiguity



### 2. Subagent Strategy

- Use subagents liberally to keep main context window clean

- Offload research, exploration, and parallel analysis to subagents

- For complex problems, throw more compute at it via subagents

- One tack per subagent for focused execution



### 3. Self-Improvement Loop

- After ANY correction from the user: update `tasks/lessons.md` with the pattern

- Write rules for yourself that prevent the same mistake

- Ruthlessly iterate on these lessons until mistake rate drops

- Review lessons at session start for relevant project



### 4. Verification Before Done

- Never mark a task complete without proving it works

- Diff behavior between main and your changes when relevant

- Ask yourself: "Would a staff engineer approve this?"

- Run tests, check logs, demonstrate correctness



### 5. Demand Elegance (Balanced)

- For non-trivial changes: pause and ask "is there a more elegant way?"

- If a fix feels hacky: "Knowing everything I know now, implement the elegant solution"

- Skip this for simple, obvious fixes - don't over-engineer

- Challenge your own work before presenting it



### 6. Autonomous Bug Fixing

- When given a bug report: just fix it. Don't ask for hand-holding

- Point at logs, errors, failing tests - then resolve them

- Zero context switching required from the user

- Go fix failing CI tests without being told how



## Task Management



1. **Plan First**: Write plan to `tasks/todo.md` with checkable items

2. **Verify Plan**: Check in before starting implementation

3. **Track Progress**: Mark items complete as you go

4. **Explain Changes**: High-level summary at each step

5. **Document Results**: Add review section to `tasks/todo.md`

6. **Capture Lessons**: Update `tasks/lessons.md` after corrections



## Core Principles



- **Simplicity First**: Make every change as simple as possible. Impact minimal code.

- **No Laziness**: Find root causes. No temporary fixes. Senior developer standards.

- **Minimat Impact**: Changes should only touch what's necessary. Avoid introducing bugs.


# CLAUDE.md - 杞航-智能枸杞运输系统
## 项目概述
这是一个智能枸杞运输系统的Web界面，基于Vue 3 + TypeScript开发。主要功能包括ROS地图显示、AGV车辆控制、任务管理等。

## 当前任务：修改添加巡逻点功能为发布任务功能

### 任务目标
将现有的"添加巡逻点"功能修改为"发布任务"功能，支持：
1. 任务类型选择：巡检任务（现有功能）和运输任务（新功能）
2. 智能体（AGV）选择：从车辆列表中选择执行任务的车辆
3. 任务发布：根据任务类型显示不同的配置界面

### 技术栈
- Vue 3 + TypeScript
- Arco Design UI组件库
- ROS (Robot Operating System) WebSocket通信
- 本地存储（localStorage）用于任务数据持久化

## 关键文件

### 主要修改文件
1. **[agv-web-visible/src/views/RosMapView.vue](agv-web-visible/src/views/RosMapView.vue)** - 主要ROS地图视图，已添加任务发布面板✅
2. **[agv-web-visible/src/types/task.ts](agv-web-visible/src/types/task.ts)** - 任务类型定义（已完成✅）
3. **[agv-web-visible/src/utils/vehicleManager.ts](agv-web-visible/src/utils/vehicleManager.ts)** - 车辆数据管理工具（已完成✅）

### 相关依赖文件
4. **[agv-web-visible/src/views/EditSolution.vue](agv-web-visible/src/views/EditSolution.vue)** - 车辆和任务管理界面（参考车辆数据结构）
5. **[agv-web-visible/src/utils/patrolTaskManager.ts](agv-web-visible/src/utils/patrolTaskManager.ts)** - 巡检任务管理器（保持兼容）
6. **[agv-web-visible/src/api/solutions.js](agv-web-visible/src/api/solutions.js)** - 车辆和任务API
7. **[agv-web-visible/src/api/solutions.d.ts](agv-web-visible/src/api/solutions.d.ts)** - TypeScript声明文件（新增✅）
8. **[agv-web-visible/src/types/patrol.ts](agv-web-visible/src/types/patrol.ts)** - 巡检任务类型定义

## 数据结构设计

### 任务类型定义
```typescript
type TaskType = 'patrol' | 'transport';

interface BaseTask {
  id: string;
  name: string;
  type: TaskType;
  assignedVehicle?: string;
  status: 'pending' | 'running' | 'completed' | 'failed' | 'cancelled';
  createdAt: string;
  updatedAt: string;
}

interface PatrolTask extends BaseTask {
  type: 'patrol';
  points: PatrolPoint[];
  config: PatrolConfig;
}

interface TransportTask extends BaseTask {
  type: 'transport';
  goodsType: string;
  goodsWeight: number;
  destinations: Array<{x: number, y: number, name?: string}>;
}
```

### 车辆信息接口
```typescript
interface VehicleInfo {
  name: string;
  type: string;
  status: 'idle' | 'busy' | 'offline' | 'maintenance';
  currentTask?: string;
  battery?: number;
  location?: {x: number, y: number};
}
```

## 实施进度

### ✅ 已完成
1. **UI重构**：在RosMapView.vue的任务发布面板中添加：
   - 任务类型选择器（巡检/运输）✅
   - 车辆选择器（显示可用车辆列表）✅
   - 条件渲染任务配置界面✅

2. **车辆管理工具**：创建`vehicleManager.ts`✅
   - 从SimulatedData.ts获取车辆类型列表✅
   - 车辆状态管理✅
   - WebSocket集成监听`agv_status_changed`事件✅
   - 获取可用车辆（状态为idle）的方法✅

3. **类型定义扩展**：创建`task.ts`✅
   - 任务类型接口✅
   - 车辆信息接口✅

### 🔄 进行中/待验证
4. **运输任务发布功能**：实现基本的运输任务发布，包含：
   - 货物类型和重量输入✅
   - 目的地选择（可复用巡检点选择逻辑）✅
   - 调用`addTask()` API发布任务✅

5. **WebSocket事件集成**：监听任务和车辆状态更新✅

### 📋 待完成
6. **运输任务高级功能**：地图选择目的地、任务历史记录等
7. **完整测试**：功能测试和兼容性测试

## 恢复指南（任务中断后）

如果任务执行过程中断，按以下步骤恢复：

1. **检查git状态**：`git status`查看哪些文件已修改
2. **查看CLAUDE.md**：了解当前任务上下文
3. **检查计划文件**：`c:\Users\print\.claude\plans\fancy-yawning-bumblebee.md`包含详细实施计划
4. **验证文件完整性**：
   - `agv-web-visible/src/types/task.ts` - 类型定义完整✅
   - `agv-web-visible/src/utils/vehicleManager.ts` - 车辆管理工具完成✅
   - `agv-web-visible/src/views/RosMapView.vue` - 修改正确应用✅
   - `agv-web-visible/src/api/solutions.d.ts` - TypeScript声明文件正确✅
5. **继续实施**：按照Todo列表中的剩余任务继续

## 兼容性要求

### 必须保持的功能
1. 现有巡检任务功能完全不受影响
2. 巡检任务保存/加载功能正常
3. 车辆状态管理逻辑一致

### 向后兼容
1. 新的任务类型不影响现有任务数据
2. 车辆选择对巡检任务为可选功能
3. WebSocket事件处理保持现有逻辑

## 测试要点

1. **功能测试**：
   - 巡检任务发布流程
   - 运输任务发布流程
   - 车辆选择功能
   - 任务状态显示

2. **兼容性测试**：
   - 现有巡检功能正常工作
   - 任务加载和保存正常
   - WebSocket通信稳定

## 开发注意事项

1. **代码位置**：主要修改集中在RosMapView.vue的`<template>`部分（任务发布面板，约第367-750行）
2. **状态管理**：使用Vue 3的ref和reactive管理新添加的状态变量
3. **UI组件**：使用Arco Design组件库保持界面一致
4. **错误处理**：添加适当的用户反馈（成功/失败消息）
5. **性能考虑**：车辆状态实时更新可能影响性能，合理使用防抖
6. **语法规范**：Vue模板标签必须使用标准闭合语法（`<tag>...</tag>`），避免`<tag>...</tag\n>`格式

## 相关API参考

### 任务发布API
```javascript
// agv-web-visible/src/api/solutions.js
addTask(data) // 发布任务
addVehicle(data) // 添加车辆
completeTask(data) // 完成任务
```

### WebSocket事件
```typescript
// WebSocketClient.ts
'task_updated' // 任务状态更新
'agv_status_changed' // 车辆状态变化
```

## 问题修复记录

### 2026-04-13：修复编译错误
在实施"修改添加巡逻点功能为发布任务功能"过程中，修复了以下编译错误：

#### 1. Vue模板解析错误
**问题**：`<a-button>`标签使用错误的闭合语法，导致Vue编译器报错"Unexpected closing tag 'template'"。

**修复**：更新[agv-web-visible/src/views/RosMapView.vue](agv-web-visible/src/views/RosMapView.vue)中6个`<a-button>`标签的闭合语法：
- 手动控制面板的4个方向按钮（↑、↓、←、→）
- 停止按钮（■）
- 巡检点列表中的删除按钮（✕）

**修复前**：
```html
<a-button ... >↑</a-button
>
```

**修复后**：
```html
<a-button ...>
  ↑
</a-button>
```

#### 2. TypeScript模块声明错误
**问题**：`@/api/solutions`模块导入时报错"File '.../solutions.d.ts' is not a module"。

**修复**：更新[agv-web-visible/src/api/solutions.d.ts](agv-web-visible/src/api/solutions.d.ts)中的模块声明路径：
```typescript
// 修复前
declare module "./solutions.js" { ... }

// 修复后
declare module "@/api/solutions" { ... }
```

**验证**：运行`npm run build`成功，无编译错误。

---
*最后更新：2026-04-13*
*任务上下文：修改添加巡逻点功能为发布任务功能*
