// 任务状态 待处理 | 已分配 | 已完成 | 失败
type TaskStatus = "pending" | "assigned" | "completed" | "failed";

// 任务优先级 高 | 中 | 低
type TaskPriority = "high" | "normal" | "low";

// AGV状态 空闲 | 忙碌 | 离线 | 维护
type AGVStatus = "idle" | "busy" | "offline" | "maintenance";

//AGV类型 虚拟 | 实体
type AgvType = "virtual" | "reality";

//目的地
interface Destination {
  name: string;
  x: number;
  z: number;
  type?: string | null;
  stay?: number;
}

// 任务配置接口
export interface TaskConfig {
  name: string;
  type: string;
  destinations: Array<Destination>;
  intendedVehicle?: string | null,
  payload: Record<string, any>;
}

// 任务接口
export interface Task extends TaskConfig {
  id: string;
  status: TaskStatus;
  assignedAGV: string | null;
  createTime: number;
  priority: TaskPriority;
  retryCount?: number;
  startTime: number | null;
  endTime: number | null;
}

export interface AGVConfig {
  id: string;
  type: AgvType;
  battery: number;
  location: { x: number; y: number };
  endpoint: string | null; //终端地址
}

// AGV接口
export interface AGV extends AGVConfig {
  status: AGVStatus;
  currentTask: { name: string, destinations: Array<Destination>, intendedVehicle?: string | null, payload: Record<string, any> } | null;
  lastActive: number;
}
