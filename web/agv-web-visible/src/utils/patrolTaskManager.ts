// 巡检任务管理器
import type { PatrolTask } from "@/types/task";
import type {
  PatrolExecution,
  PatrolPoint,
  PatrolConfig,
} from "@/types/patrol";
import { generateTaskId, generateExecutionId } from "./idGenerator";

class PatrolTaskManager {
  private readonly STORAGE_PREFIX = "patrol_";

  /**
   * 保存巡检任务
   * @param task 巡检任务对象
   */
  async saveTask(task: PatrolTask): Promise<void> {
    const key = `${this.STORAGE_PREFIX}task_${task.id}`;
    localStorage.setItem(key, JSON.stringify(task));
    await this.updateTaskList(task);
  }

  /**
   * 获取巡检任务
   * @param taskId 任务ID
   * @returns 巡检任务对象或null
   */
  getTask(taskId: string): PatrolTask | null {
    const key = `${this.STORAGE_PREFIX}task_${taskId}`;
    const data = localStorage.getItem(key);
    if (!data) return null;
    const taskData = JSON.parse(data);
    return this.normalizeTask(taskData);
  }

  /**
   * 获取任务列表（按更新时间倒序）
   * @returns 巡检任务数组
   */
  getTaskList(): PatrolTask[] {
    const key = `${this.STORAGE_PREFIX}tasks_list`;
    const data = localStorage.getItem(key);
    const tasks: PatrolTask[] = data ? JSON.parse(data) : [];

    // 规范化每个任务
    const normalizedTasks = tasks.map((task) => this.normalizeTask(task));

    // 按更新时间倒序排序
    return normalizedTasks.sort(
      (a, b) =>
        new Date(b.updatedAt).getTime() - new Date(a.updatedAt).getTime()
    );
  }

  /**
   * 删除巡检任务
   * @param taskId 任务ID
   */
  async deleteTask(taskId: string): Promise<void> {
    // 删除任务数据
    const key = `${this.STORAGE_PREFIX}task_${taskId}`;
    localStorage.removeItem(key);

    // 更新任务列表
    const tasks = this.getTaskList().filter((t) => t.id !== taskId);
    localStorage.setItem(
      `${this.STORAGE_PREFIX}tasks_list`,
      JSON.stringify(tasks)
    );
  }

  /**
   * 记录任务执行开始
   * @param taskId 任务ID
   * @returns 执行ID
   */
  recordExecutionStart(taskId: string): string {
    const executionId = generateExecutionId(taskId);
    const execution: PatrolExecution = {
      id: executionId,
      taskId,
      startTime: new Date().toISOString(),
      status: "running",
    };

    // 保存执行记录
    const key = `${this.STORAGE_PREFIX}exec_${executionId}`;
    localStorage.setItem(key, JSON.stringify(execution));

    // 更新任务执行次数
    const task = this.getTask(taskId);
    if (task) {
      task.executionCount += 1;
      task.lastExecutedAt = new Date().toISOString();
      task.updatedAt = new Date().toISOString();
      this.saveTask(task);
    }

    return executionId;
  }

  /**
   * 更新任务执行状态
   * @param executionId 执行ID
   * @param status 执行状态
   */
  updateExecutionStatus(
    executionId: string,
    status: PatrolExecution["status"]
  ): void {
    const key = `${this.STORAGE_PREFIX}exec_${executionId}`;
    const data = localStorage.getItem(key);
    if (data) {
      const execution: PatrolExecution = JSON.parse(data);
      execution.status = status;
      execution.endTime = new Date().toISOString();
      localStorage.setItem(key, JSON.stringify(execution));
    }
  }

  /**
   * 获取任务的执行记录
   * @param taskId 任务ID
   * @returns 执行记录数组
   */
  getTaskExecutions(taskId: string): PatrolExecution[] {
    const executions: PatrolExecution[] = [];
    const prefix = `${this.STORAGE_PREFIX}exec_`;

    // 遍历localStorage查找相关执行记录
    for (let i = 0; i < localStorage.length; i++) {
      const key = localStorage.key(i);
      if (key && key.startsWith(prefix) && key.includes(taskId)) {
        const data = localStorage.getItem(key);
        if (data) {
          try {
            executions.push(JSON.parse(data));
          } catch (error) {
            console.warn(`解析执行记录失败: ${key}`, error);
          }
        }
      }
    }

    // 按开始时间倒序排序
    return executions.sort(
      (a, b) =>
        new Date(b.startTime).getTime() - new Date(a.startTime).getTime()
    );
  }

  /**
   * 清除所有任务数据（用于测试或重置）
   */
  clearAllTasks(): void {
    const prefix = this.STORAGE_PREFIX;

    // 收集所有相关key
    const keysToRemove: string[] = [];
    for (let i = 0; i < localStorage.length; i++) {
      const key = localStorage.key(i);
      if (key && key.startsWith(prefix)) {
        keysToRemove.push(key);
      }
    }

    // 删除所有相关数据
    keysToRemove.forEach((key) => localStorage.removeItem(key));
  }

  /**
   * 获取活跃任务ID
   * @returns 活跃任务ID或null
   */
  getActiveTaskId(): string | null {
    return localStorage.getItem("patrol_active_task");
  }

  /**
   * 设置活跃任务ID
   * @param taskId 任务ID
   */
  setActiveTaskId(taskId: string | null): void {
    if (taskId) {
      localStorage.setItem("patrol_active_task", taskId);
    } else {
      localStorage.removeItem("patrol_active_task");
    }
  }

  /**
   * 获取当前任务状态（用于临时存储）
   * @returns 任务状态对象或null
   */
  getCurrentTaskState(): any {
    const data = localStorage.getItem("patrol_current_state");
    return data ? JSON.parse(data) : null;
  }

  /**
   * 保存当前任务状态（用于临时存储）
   * @param state 任务状态对象
   */
  saveCurrentTaskState(state: any): void {
    localStorage.setItem(
      "patrol_current_state",
      JSON.stringify({
        ...state,
        timestamp: new Date().toISOString(),
      })
    );
  }

  /**
   * 清除当前任务状态
   */
  clearCurrentTaskState(): void {
    localStorage.removeItem("patrol_current_state");
  }

  /**
   * 规范化任务数据（确保包含所有必需字段）
   * @param taskData 从存储中读取的任务数据
   * @returns 规范化的PatrolTask对象
   */
  private normalizeTask(taskData: any): PatrolTask {
    // 确保任务类型字段存在
    if (!taskData.type) {
      taskData.type = "patrol";
    }
    // 确保任务状态字段存在
    if (!taskData.status) {
      taskData.status = "pending";
    }
    // 确保分配车辆字段存在（可选）
    if (!taskData.assignedVehicle) {
      taskData.assignedVehicle = "";
    }
    // 确保创建者字段存在（可选）
    if (!taskData.createdBy) {
      taskData.createdBy = "";
    }
    // 确保优先级字段存在（可选）
    if (!taskData.priority) {
      taskData.priority = 5;
    }
    return taskData as PatrolTask;
  }

  /**
   * 更新任务列表
   * @param task 要更新的任务
   */
  private async updateTaskList(task: PatrolTask): Promise<void> {
    const tasks = this.getTaskList();
    const existingIndex = tasks.findIndex((t) => t.id === task.id);

    if (existingIndex >= 0) {
      tasks[existingIndex] = task;
    } else {
      tasks.push(task);
    }

    localStorage.setItem(
      `${this.STORAGE_PREFIX}tasks_list`,
      JSON.stringify(tasks)
    );
  }
}

// 导出单例实例
export const patrolTaskManager = new PatrolTaskManager();
