/**
 * 车辆管理工具
 * 提供车辆数据获取、状态管理和WebSocket集成
 */

import { vehicleTypeList } from "@/sdk/data/SimulatedData";

export interface VehicleInfo {
  name: string;
  type: string;
  status: "idle" | "busy" | "offline" | "maintenance";
  currentTask?: string;
  battery?: number;
  location?: { x: number; y: number };
}

export interface VehicleType {
  name: string;
  model: string;
  price: number;
  modelUrl: string;
  image: string;
  width: number;
  length: number;
  height: number;
  minSpeed: number;
  maxSpeed: number;
  payload: number;
}

class VehicleManager {
  private vehicles: VehicleInfo[] = [];
  private listeners: Array<(vehicles: VehicleInfo[]) => void> = [];
  private webSocketClient: any = null;

  constructor() {
    this.initializeDefaultVehicles();
  }

  /**
   * 初始化默认车辆（从模拟数据加载）
   */
  private initializeDefaultVehicles(): void {
    // 从SimulatedData.ts加载车辆类型，创建默认车辆
    this.vehicles = vehicleTypeList.map((type, index) => ({
      name: `${type.model}_${index + 1}`,
      type: type.name,
      status: "idle" as const,
      battery: 100,
      location: { x: 0, y: 0 },
    }));
  }

  /**
   * 获取所有车辆
   */
  getAllVehicles(): VehicleInfo[] {
    return [...this.vehicles];
  }

  /**
   * 获取可用车辆（状态为idle）
   */
  getAvailableVehicles(): VehicleInfo[] {
    return this.vehicles.filter((vehicle) => vehicle.status === "idle");
  }

  /**
   * 根据名称获取车辆
   */
  getVehicleByName(name: string): VehicleInfo | undefined {
    return this.vehicles.find((vehicle) => vehicle.name === name);
  }

  /**
   * 更新车辆状态
   */
  updateVehicleStatus(
    name: string,
    status: VehicleInfo["status"],
    taskId?: string
  ): void {
    const vehicleIndex = this.vehicles.findIndex((v) => v.name === name);
    if (vehicleIndex !== -1) {
      const updatedVehicle = { ...this.vehicles[vehicleIndex], status };
      if (taskId !== undefined) {
        updatedVehicle.currentTask = taskId;
      }
      this.vehicles[vehicleIndex] = updatedVehicle;
      this.notifyListeners();
    }
  }

  /**
   * 更新车辆位置
   */
  updateVehicleLocation(
    name: string,
    location: { x: number; y: number }
  ): void {
    const vehicleIndex = this.vehicles.findIndex((v) => v.name === name);
    if (vehicleIndex !== -1) {
      this.vehicles[vehicleIndex] = {
        ...this.vehicles[vehicleIndex],
        location,
      };
      this.notifyListeners();
    }
  }

  /**
   * 更新车辆电量
   */
  updateVehicleBattery(name: string, battery: number): void {
    const vehicleIndex = this.vehicles.findIndex((v) => v.name === name);
    if (vehicleIndex !== -1) {
      this.vehicles[vehicleIndex] = {
        ...this.vehicles[vehicleIndex],
        battery,
      };
      this.notifyListeners();
    }
  }

  /**
   * 添加新车
   */
  addVehicle(vehicle: Omit<VehicleInfo, "status">): void {
    const newVehicle: VehicleInfo = {
      ...vehicle,
      status: "idle",
    };
    this.vehicles.push(newVehicle);
    this.notifyListeners();
  }

  /**
   * 移除车辆
   */
  removeVehicle(name: string): void {
    this.vehicles = this.vehicles.filter((vehicle) => vehicle.name !== name);
    this.notifyListeners();
  }

  /**
   * 获取车辆状态文本
   */
  getStatusText(status: VehicleInfo["status"]): string {
    const statusMap = {
      idle: "空闲",
      busy: "任务中",
      offline: "离线",
      maintenance: "维护中",
    };
    return statusMap[status] || "未知";
  }

  /**
   * 获取车辆状态颜色
   */
  getStatusColor(status: VehicleInfo["status"]): string {
    const colorMap = {
      idle: "green",
      busy: "blue",
      offline: "purple",
      maintenance: "orange",
    };
    return colorMap[status] || "gray";
  }

  /**
   * 设置WebSocket客户端
   */
  setWebSocketClient(client: any): void {
    this.webSocketClient = client;
    if (client) {
      this.setupWebSocketListeners();
    }
  }

  /**
   * 设置WebSocket监听器
   */
  private setupWebSocketListeners(): void {
    if (!this.webSocketClient) return;

    // 监听AGV状态变更事件
    this.webSocketClient.on("agv_status_changed", (data: any) => {
      console.log("收到AGV状态更新:", JSON.stringify(data, null, 2));
      // 根据实际数据结构更新车辆状态
      // 示例数据格式：{ agvId: string, status: string, battery: number, location: { x, y }, currentTask: string }
      if (data.agvId) {
        this.updateVehicleStatus(
          data.agvId,
          data.status as VehicleInfo["status"],
          data.currentTask
        );
        if (data.battery !== undefined) {
          this.updateVehicleBattery(data.agvId, data.battery);
        }
        if (data.location) {
          this.updateVehicleLocation(data.agvId, data.location);
        }
      }
    });

    // 监听任务更新事件
    this.webSocketClient.on("task_updated", (data: any) => {
      console.log("收到任务更新:", JSON.stringify(data, null, 2));
      console.log(
        "字段名检查: assignedAGV=",
        data.assignedAGV,
        "assignedAgv=",
        data.assignedAgv
      );
      // 根据任务更新更新相关车辆状态
      // 示例数据格式：{ taskId: string, status: string, assignedAgv: string }
      // 兼容两种可能的字段名：assignedAGV（接口定义）和 assignedAgv（可能的后端实际字段）
      const assignedAgv = data.assignedAGV || data.assignedAgv;
      if (assignedAgv && data.status) {
        const idleStatuses = ["completed", "failed", "cancelled"];
        const vehicleStatus = idleStatuses.includes(data.status)
          ? "idle"
          : "busy";
        this.updateVehicleStatus(assignedAgv, vehicleStatus, data.taskId);
      } else {
        console.warn("任务更新事件缺少必要字段:", {
          assignedAgv,
          status: data.status,
          taskId: data.taskId,
        });
      }
    });
  }

  /**
   * 添加监听器
   */
  addListener(listener: (vehicles: VehicleInfo[]) => void): void {
    this.listeners.push(listener);
  }

  /**
   * 移除监听器
   */
  removeListener(listener: (vehicles: VehicleInfo[]) => void): void {
    this.listeners = this.listeners.filter((l) => l !== listener);
  }

  /**
   * 通知所有监听器
   */
  private notifyListeners(): void {
    const vehiclesCopy = [...this.vehicles];
    this.listeners.forEach((listener) => {
      try {
        listener(vehiclesCopy);
      } catch (error) {
        console.error("VehicleManager listener error:", error);
      }
    });
  }

  /**
   * 获取车辆类型列表
   */
  getVehicleTypes(): VehicleType[] {
    return vehicleTypeList.map((type) => ({
      name: type.name,
      model: type.model,
      price: type.price,
      modelUrl: type.modelUrl,
      image: type.image,
      width: type.width,
      length: type.length,
      height: type.height,
      minSpeed: type.minSpeed,
      maxSpeed: type.maxSpeed,
      payload: type.payload,
    }));
  }

  /**
   * 根据类型名称获取车辆类型
   */
  getVehicleTypeByName(name: string): VehicleType | undefined {
    return vehicleTypeList.find((type) => type.name === name);
  }
}

// 导出单例实例
export const vehicleManager = new VehicleManager();
