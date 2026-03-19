// 1. 创建调度器实例
import { AgvScheduler } from "./agvScheduler";

const scheduler = new AgvScheduler(8090);

// 2. 注册AGV（可动态添加）
await scheduler.registerAgv({
  id: "AGV-001",
  type: "virtual",
  battery: 85,
  location: { x: 10, y: 20 },
  endpoint: "http://192.168.1.101/api",
});

await scheduler.registerAgv({
  id: "AGV-002",
  type: "virtual",
  battery: 90,
  location: { x: 30, y: 40 },
  endpoint: "http://192.168.1.102/api",
});

// 3. 启动调度
scheduler.start();

// 添加普通运输任务
scheduler.addTask({
  name: "任务-1",
  type: "transport",
  destinations: [],
  payload: {
    goods: "material-123",
    weight: 50,
  },
});

// 高优先级紧急任务（插队）
scheduler.addTask(
  {
    name: "任务-2",
    type: "urgent-transport",
    destinations: [],
    payload: {
      goods: "critical-component",
      weight: 10,
    },
  },
  "high"
);

// 5. 监控状态
setInterval(() => {
  const status = scheduler.getStatus();
  console.log("系统状态:", JSON.stringify(status, null, 2));
}, 5000);

// 6. 动态添加AGV
setTimeout(() => {
  scheduler
    .registerAgv({
      id: "AGV-003",
      type: "virtual",
      battery: 75,
      location: { x: 50, y: 60 },
      endpoint: "http://192.168.1.103/api",
    });
  console.log("AGV-003 已上线");
}, 10000);
