/**
 * 调度器
 */
import { TaskQueue } from "./taskQueue";
import { AgvManager } from "./agvManager";
import { WebSocketManager } from "./webSocketManager";
import {Task, AGV, TaskPriority, TaskConfig, AGVConfig, TaskStatus} from "./dispatch";

export class AgvScheduler {
  private readonly taskQueue: TaskQueue;
  private readonly agvManager: AgvManager;
  private isRunning = false;
  private loopInterval = 500;
  private wsManager: WebSocketManager;
  private readonly maxRetryCount: number = 3;

  constructor(wsPort = 8080) {
    this.taskQueue = new TaskQueue();
    this.agvManager = new AgvManager();
    this.wsManager = new WebSocketManager(wsPort);
    // 注册WebSocket事件
    this.setupWebSocketEvents();
  }

  // 设置WebSocket事件监听
  private setupWebSocketEvents(): void {
    // 监听状态变化事件
    this.wsManager.on("get_system_status", () => this.getStatus());
  }

  // 推送任务状态变更
  private broadcastTaskUpdate(task: Task): void {
    this.wsManager.broadcast("task_updated", {
      taskId: task.id,
      name: task.name,
      type: task.type,
      status: task.status,
      destinations: task.destinations,
      assignedAGV: task.assignedAGV,
      payload: task.payload,
      retryCount: task.retryCount,
      startTime: task.startTime,
      endTime: task.endTime,
    });
  }

  // 推送AGV状态变更
  private broadcastAGVUpdate(agv: AGV): void {
    this.wsManager.broadcast("agv_status_changed", {
      agvId: agv.id,
      type: agv.type,
      status: agv.status,
      battery: agv.battery,
      location: agv.location,
      currentTask: agv.currentTask,
      lastActive: agv.lastActive,
    });
  }

  // 启动调度
  public start(): void {
    if (this.isRunning) return;
    this.isRunning = true;
    this.scheduleLoop();
    console.log("AGV调度器已启动");
  }

  // 停止调度
  public stop(): void {
    this.isRunning = false;
    console.log("AGV调度器已停止");
  }

  // 调度循环
  private scheduleLoop(): void {
    if (!this.isRunning) return;

    try {
      this.assignTasks();
    } catch (error) {
      console.error("调度错误:", error);
    }

    setTimeout(() => this.scheduleLoop(), this.loopInterval);
  }

  /**
   * 任务分配（支持多种策略）
   * @private
   */
  private assignTasks(): void {
    const idleAGVs = this.agvManager.getIdleAGVs();
    console.log("可用agv:", idleAGVs.length);
    if (idleAGVs.length === 0) return;

    idleAGVs.forEach((agv) => {
      const task = this.taskQueue.getNext();
      if (task) {
        let vehicle = agv;
        if (task.intendedVehicle) {
          const intendedVehicle = idleAGVs.find((v) => v.id === task.intendedVehicle);
          if (intendedVehicle) {
            vehicle = intendedVehicle;
          }
        }
        console.log("agvId:", vehicle.id);
        const success = this.agvManager.assignTask(vehicle.id, task);
        if (success) {
          this.taskQueue.assign(task.id, vehicle.id);

          // 推送状态变更
          this.broadcastTaskUpdate(task);
          this.broadcastAGVUpdate(vehicle);
        }
      }
    });
  }

  // 最近距离分配策略
  private assignByNearest(
    agvs: AGV[],
    targetLocation: { x: number; y: number }
  ): AGV | null {
    if (agvs.length === 0) return null;

    return agvs.reduce((nearest, agv) => {
      const dist = this.calculateDistance(agv.location, targetLocation);
      const nearestDist = this.calculateDistance(
        nearest.location,
        targetLocation
      );
      return dist < nearestDist ? agv : nearest;
    });
  }

  // 距离计算
  private calculateDistance(
    p1: { x: number; y: number },
    p2: { x: number; y: number }
  ): number {
    return Math.sqrt(Math.pow(p2.x - p1.x, 2) + Math.pow(p2.y - p1.y, 2));
  }

  // 模拟API调用
  private async sendToAGV(endpoint: string, task: Task): Promise<void> {
    // 实际项目中替换为真实API调用
    // await fetch(`${endpoint}/task`, { method: 'POST', body: JSON.stringify(task) });

    console.log(
      `调用AGV API: ${endpoint}/task, 数据:`,
      JSON.stringify(task.payload)
    );
    return Promise.resolve();
  }

  // 延时工具
  private delay(ms: number): Promise<void> {
    return new Promise((resolve) => setTimeout(resolve, ms));
  }

  /**
   * 注册新的Agv
   * @param agv
   */
  public registerAgv(agv: AGVConfig): void {
    this.agvManager.register(agv);
    const newAgv = this.agvManager.get(agv.id);
    this.broadcastAGVUpdate(newAgv!);
  }

  /**
   * 移除已经注册的agv
   * @param agv
   */
  public removeAgv(agvId: string): void {
    const oldAgv = this.agvManager.get(agvId);
    this.agvManager.removeById(agvId);
    this.broadcastAGVUpdate(oldAgv!);
  }

  /**
   * 添加任务API（外部调用）
   * @param task
   * @param priority
   */
  public addTask(task: TaskConfig, priority: TaskPriority = "normal"): string {
    const taskId = this.taskQueue.add(task, priority);
    console.log(`新任务添加: ${taskId}`);

    // 推送新任务
    const createdTask = this.taskQueue.find(taskId);
    console.log("推送新任务：", createdTask);
    if (createdTask) {
      this.broadcastTaskUpdate(createdTask);
    }

    return taskId;
  }

  /**
   * 异步执行任务
   * @param agv
   * @param task
   * @private
   */
  private async executeTask(agv: AGV, task: Task): Promise<void> {
    try {
      console.log(`AGV-${agv.id} 开始任务: ${task.id}`);

      // 推送AGV状态变化
      this.broadcastAGVUpdate(agv);
    } catch (error) {
      this.handleTaskFailure(task, agv, error);
    }
  }

  /**
   * 完成任务
   * @param agvId
   * @param taskId
   */
  public async completeTask(agvId: string, taskId: string): Promise<void> {
    const task = this.taskQueue.find(taskId);
    const agv = this.agvManager.get(agvId);
    if (!task || !agv) {
      console.log("找不到agv: ${agv},或者任务:${task}");
      return;
    };

    this.taskQueue.complete(taskId);
    this.agvManager.release(agvId);
    const updatedTask = { ...task, status: "completed" as TaskStatus };
    this.broadcastTaskUpdate(updatedTask!);
    this.broadcastAGVUpdate(agv);
    console.log(
      `[${new Date().toISOString()}] AGV-${agvId} 完成任务: ${taskId}`
    );
  }

  /**
   * 处理任务失败
   * @param task
   * @param agv
   * @param error
   * @private
   */
  private handleTaskFailure(task: Task, agv: AGV, error: any): void {
    const retryCount = task.retryCount || 0;

    if (retryCount < this.maxRetryCount) {
      task.status = "pending";
      task.assignedAGV = null;
      (task.retryCount as number)++;

      console.log(`任务 ${task.id} 失败，${retryCount + 1} 秒后重试`);

      // 推送任务状态更新
      this.broadcastTaskUpdate(task);
    } else {
      this.taskQueue.fail(task.id);
      console.error(`任务 ${task.id} 失败，已达最大重试次数`);
    }

    this.agvManager.release(agv.id);

    // 推送AGV状态恢复
    this.broadcastAGVUpdate(this.agvManager.get(agv.id)!);
  }

  // 获取系统状态
  public getStatus() {
    return {
      isRunning: this.isRunning,
      pendingTasks: this.taskQueue.size,
      idleAGVs: this.agvManager.getIdleAGVs().length,
      allAGVs: this.agvManager.getAll().length,
    };
  }

  // 获取任务队列实例（用于扩展）
  public getTaskQueue(): TaskQueue {
    return this.taskQueue;
  }

  // 获取AGV管理器实例（用于扩展）
  public getAGVManager(): AgvManager {
    return this.agvManager;
  }
}
