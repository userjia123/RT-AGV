/**
 * 任务队列
 */
import {Task, TaskConfig, TaskPriority} from "./dispatch";

export class TaskQueue {
  private history: Task[] = [];
  private highPriority: Task[] = [];
  private normal: Task[] = [];
  private low: Task[] = [];

  // 添加任务
  public add(task: TaskConfig, priority: TaskPriority = "normal"): string {
    const taskItem: Task = {
      id: this.generateId(),
      name: task.name,
      type: task.type,
      destinations: task.destinations,
      payload: task.payload,
      status: "pending",
      intendedVehicle: task.intendedVehicle,
      assignedAGV: null,
      createTime: Date.now(),
      priority,
      retryCount: 0,
      startTime: null,
      endTime: null,
    };
    switch (priority) {
      case "high":
        this.highPriority.push(taskItem);
        break;
      case "low":
        this.low.push(taskItem);
        break;
      default:
        this.normal.push(taskItem);
    }

    return taskItem.id;
  }

  // 获取下一个待执行任务
  public getNext(): Task | undefined {
    return (
      this.highPriority.find((t) => t.status === "pending") ||
      this.normal.find((t) => t.status === "pending") ||
      this.low.find((t) => t.status === "pending")
    );
  }

  // 根据ID查找任务
  public find(taskId: string): Task | undefined {
    return [...this.highPriority, ...this.normal, ...this.low].find(
      (t) => t.id === taskId
    );
  }

  // 标记任务已分配
  public assign(taskId: string, agvId: string): void {
    const task = this.find(taskId);
    if (task) {
      task.status = "assigned";
      task.startTime = Date.now();
      task.assignedAGV = agvId;
    }
  }

  // 标记任务完成
  public complete(taskId: string): void {
    const task = this.find(taskId);
    if (task) {
      task.status = "completed";
      task.endTime = Date.now();
      this.history.push(task);
    }
    this.remove(taskId);
  }

  // 标记任务失败
  public fail(taskId: string): void {
    const task = this.find(taskId);
    if (task) {
      task.status = "failed";
      task.retryCount = (task.retryCount || 0) + 1;
    }
  }

  // 移除任务
  public remove(taskId: string): void {
    [this.highPriority, this.normal, this.low].forEach((queue) => {
      const index = queue.findIndex((t) => t.id === taskId);
      if (index > -1) queue.splice(index, 1);
    });
  }

  // 获取队列长度
  public get size(): number {
    return this.highPriority.length + this.normal.length + this.low.length;
  }

  private generateId(): string {
    return `task_${Date.now()}_${Math.random().toString(36).slice(2, 9)}`;
  }

  public getHistory(): Array<Task> {
    return this.history;
  }
}
