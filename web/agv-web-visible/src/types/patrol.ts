// 巡检任务类型定义

// 巡检点
export interface PatrolPoint {
  x: number;
  y: number;
  yawDeg: number;
  order: number;
  name?: string;
}

// 巡检配置
export interface PatrolConfig {
  totalRounds: number;
  intervalSec: number;
  autoStart?: boolean;
  saveSnapshots?: boolean;
}

// 巡检任务
export interface PatrolTask {
  id: string; // 唯一任务ID
  name: string; // 任务名称
  description?: string; // 任务描述
  points: PatrolPoint[]; // 巡检点数组
  config: PatrolConfig; // 巡检配置
  createdAt: string; // 创建时间 ISO格式
  updatedAt: string; // 更新时间 ISO格式
  lastExecutedAt?: string; // 最后执行时间
  executionCount: number; // 执行次数
}

// 任务执行记录
export interface PatrolExecution {
  id: string; // 执行ID
  taskId: string; // 关联任务ID
  startTime: string; // 开始时间
  endTime?: string; // 结束时间
  status: "running" | "completed" | "failed" | "cancelled";
  logs?: any[]; // 执行日志
}

// 巡检状态（用于临时存储）
export interface PatrolState {
  running: boolean;
  waiting: boolean;
  done: boolean;
  currentRound: number;
  currentIdx: number;
  countdownSec: number;
}
