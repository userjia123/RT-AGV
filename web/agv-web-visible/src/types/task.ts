/**
 * 任务类型定义
 * 通用任务接口和类型定义
 */

import type { PatrolPoint, PatrolConfig } from "./patrol";

// 任务类型
export type TaskType = "patrol" | "transport";

// 执行模式
export type ExecutionMode = "frontend" | "backend";

// 任务状态
export type TaskStatus =
  | "pending"
  | "running"
  | "completed"
  | "failed"
  | "cancelled";

// 车辆状态（从vehicleManager导入，这里重新声明以避免循环依赖）
export type VehicleStatus = "idle" | "busy" | "offline" | "maintenance";

// 基础任务接口
export interface BaseTask {
  id: string; // 唯一任务ID
  name: string; // 任务名称
  type: TaskType; // 任务类型
  description?: string; // 任务描述
  assignedVehicle?: string; // 分配的车辆名称
  status: TaskStatus; // 任务状态
  createdAt: string; // 创建时间 ISO格式
  updatedAt: string; // 更新时间 ISO格式
  createdBy?: string; // 创建者
  priority?: number; // 任务优先级 (1-10, 1最高)
}

// 巡检任务（扩展BaseTask）
export interface PatrolTask extends BaseTask {
  type: "patrol";
  points: PatrolPoint[]; // 巡检点数组
  config: PatrolConfig; // 巡检配置
  lastExecutedAt?: string; // 最后执行时间
  executionCount: number; // 执行次数
}

// 运输任务目的地
export interface TransportDestination {
  x: number; // X坐标
  y: number; // Y坐标
  name?: string; // 目的地名称
  stayTime?: number; // 停留时间（秒）
  order?: number; // 顺序
}

// 运输任务货物信息
export interface TransportPayload {
  goods: string; // 货物类型
  weight: number; // 重量（kg）
  volume?: number; // 体积（m³）
  priority?: "normal" | "urgent" | "fragile"; // 货物优先级
}

// 运输任务（扩展BaseTask）
export interface TransportTask extends BaseTask {
  type: "transport";
  destinations: TransportDestination[]; // 目的地数组
  payload: TransportPayload; // 货物信息
  estimatedDuration?: number; // 预计持续时间（秒）
  actualDuration?: number; // 实际持续时间（秒）
  startTime?: string; // 开始时间
  endTime?: string; // 结束时间
}

// 任务执行记录
export interface TaskExecution {
  id: string; // 执行ID
  taskId: string; // 关联任务ID
  taskType: TaskType; // 任务类型
  assignedVehicle: string; // 分配的车辆
  startTime: string; // 开始时间
  endTime?: string; // 结束时间
  status: TaskStatus; // 执行状态
  logs?: any[]; // 执行日志
  errorMessage?: string; // 错误信息
}

// 任务过滤器
export interface TaskFilter {
  type?: TaskType | "all"; // 任务类型筛选
  status?: TaskStatus | "all"; // 状态筛选
  vehicle?: string; // 车辆筛选
  startDate?: string; // 开始日期
  endDate?: string; // 结束日期
}

// WebSocket任务更新消息
export interface TaskUpdateMessage {
  taskId: string; // 任务ID
  status: TaskStatus; // 新状态
  assignedAgv?: string; // 分配的AGV
  progress?: number; // 进度 (0-100)
  message?: string; // 状态消息
  timestamp: string; // 更新时间
}

// WebSocket车辆状态更新消息
export interface VehicleUpdateMessage {
  agvId: string; // 车辆ID
  status: VehicleStatus; // 车辆状态
  battery: number; // 电量 (0-100)
  location: { x: number; y: number }; // 位置
  currentTask?: string; // 当前任务ID
  speed?: number; // 当前速度
  timestamp: string; // 更新时间
}

// 任务创建请求（用于API调用）
export interface CreateTaskRequest {
  taskConfig: {
    name: string; // 任务名称
    type: TaskType; // 任务类型
    destinations?: Array<{
      // 目的地（运输任务）
      name: string;
      x: number;
      z: number; // 注意：后端使用z坐标，前端使用y坐标
      stay?: number;
    }>;
    intendedVehicle?: string; // 预定车辆
    payload?: {
      // 货物信息（运输任务）
      goods: string;
      weight: number;
    };
    // 巡检任务特定字段（如果需要）
    points?: Array<{
      // 巡检点
      x: number;
      y: number;
      yawDeg?: number;
    }>;
    config?: {
      // 巡检配置
      totalRounds?: number;
      intervalSec?: number;
    };
  };
}

// 任务响应
export interface TaskResponse {
  success: boolean; // 是否成功
  taskId?: string; // 任务ID（如果创建成功）
  message?: string; // 消息
  error?: string; // 错误信息
}

// 类型守卫函数
export function isPatrolTask(task: BaseTask): task is PatrolTask {
  return task.type === "patrol";
}

export function isTransportTask(task: BaseTask): task is TransportTask {
  return task.type === "transport";
}

// 获取任务状态文本
export function getTaskStatusText(status: TaskStatus): string {
  const statusMap: Record<TaskStatus, string> = {
    pending: "等待中",
    running: "进行中",
    completed: "已完成",
    failed: "失败",
    cancelled: "已取消",
  };
  return statusMap[status] || "未知";
}

// 获取任务状态颜色
export function getTaskStatusColor(status: TaskStatus): string {
  const colorMap: Record<TaskStatus, string> = {
    pending: "orange",
    running: "blue",
    completed: "green",
    failed: "red",
    cancelled: "gray",
  };
  return colorMap[status] || "gray";
}

// 获取任务类型文本
export function getTaskTypeText(type: TaskType): string {
  const typeMap: Record<TaskType, string> = {
    patrol: "巡检任务",
    transport: "运输任务",
  };
  return typeMap[type] || "未知";
}
