/**
 * AGV管理器
 */
import {AGV, AGVConfig, AGVStatus, Task} from "./dispatch";

export class AgvManager {
  private agvs = new Map<string, AGV>();

  // 注册AGV
  public register(agv: AGVConfig): void {
    this.agvs.set(agv.id, {
      ...agv,
      status: "idle",
      currentTask: null,
      lastActive: Date.now(),
    });
  }

  /**
   * 通过id移除agv
   * @param id
   */
  public removeById(id: string) {
    this.agvs.delete(id);
  }

  // 获取空闲AGV
  public getIdleAGVs(minBattery = 20): AGV[] {
    return Array.from(this.agvs.values()).filter(
      (agv) => agv.status === "idle" && agv.battery > minBattery
    );
  }

  // 分配任务
  public assignTask(agvId: string, task: Task): boolean {
    const agv = this.agvs.get(agvId);
    if (agv && agv.status === "idle") {
      agv.status = "busy";
      agv.currentTask = task;
      agv.lastActive = Date.now();
      return true;
    }
    return false;
  }

  // 释放AGV
  public release(agvId: string): void {
    const agv = this.agvs.get(agvId);
    if (agv) {
      agv.status = "idle";
      agv.currentTask = null;
      agv.lastActive = Date.now();
    }
  }

  // 更新AGV状态
  public updateStatus(agvId: string, status: AGVStatus): void {
    const agv = this.agvs.get(agvId);
    if (agv) {
      agv.status = status;
      agv.lastActive = Date.now();
    }
  }

  // 更新电量
  public updateBattery(agvId: string, battery: number): void {
    const agv = this.agvs.get(agvId);
    if (agv) {
      agv.battery = battery;
    }
  }

  // 获取AGV
  public get(agvId: string): AGV | undefined {
    return this.agvs.get(agvId);
  }

  // 获取所有AGV
  public getAll(): AGV[] {
    return Array.from(this.agvs.values());
  }
}
