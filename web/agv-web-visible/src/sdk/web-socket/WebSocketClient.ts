// 前端类型定义（与后端保持一致）
type WsMessageType =
  | "task_updated" // 任务状态变更（服务器->客户端）
  | "agv_status_changed" // AGV状态变更（服务器->客户端）
  | "system_status" // 系统整体状态（服务器->客户端）
  | "subscribe" // 订阅事件（客户端->服务器）
  | "unsubscribe" // 取消订阅（客户端->服务器）
  | "pong" // 心跳响应（客户端->服务器）
  | "subscribe_success" // 订阅成功（服务器->客户端）
  | "error" // 错误消息（服务器->客户端）
  | "ping"; // 心跳请求（服务器->客户端）

interface WsMessage {
  type: WsMessageType;
  payload: any;
  timestamp: number;
}

interface TaskUpdate {
  taskId: string;
  status: string;
  type: string;
  assignedAGV: string | null;
  payload: any;
}

interface AGVUpdate {
  agvId: string;
  status: string;
  battery: number;
  location: { x: number; y: number };
  currentTask: string | null;
}

export class WebSocketClient {
  private ws: WebSocket | null = null;
  private readonly url: string;
  private reconnectInterval = 5000;
  private heartbeatInterval: ReturnType<typeof setInterval> | null = null;
  private eventHandlers = new Map<string, Set<(data: any) => void>>();

  constructor(url = "ws://localhost:8090") {
    this.url = url;
  }

  // 连接
  public connect(): void {
    try {
      this.ws = new WebSocket(this.url);
      this.setupEventHandlers();
    } catch (error) {
      console.error("WebSocket连接失败:", error);
      this.scheduleReconnect();
    }
  }

  // 设置事件处理器
  private setupEventHandlers(): void {
    if (!this.ws) return;

    this.ws.onopen = () => {
      console.log("WebSocket连接成功");

      // 停止重连定时器
      if (this.reconnectTimeout) {
        clearTimeout(this.reconnectTimeout);
        this.reconnectTimeout = null;
      }

      // 启动心跳
      this.startHeartbeat();

      // 自动订阅常用事件
      this.subscribe(["task_updated", "agv_status_changed", "system_status"]);
    };

    this.ws.onmessage = (event) => {
      try {
        const message: WsMessage = JSON.parse(event.data);
        this.handleMessage(message);
      } catch (error) {
        console.error("消息解析失败:", error);
      }
    };

    this.ws.onclose = () => {
      console.warn("WebSocket连接断开");
      this.stopHeartbeat();
      this.scheduleReconnect();
    };

    this.ws.onerror = (error) => {
      console.error("WebSocket错误:", error);
    };
  }

  // 处理消息
  private handleMessage(message: WsMessage): void {
    const { type, payload } = message;

    switch (type) {
      case "task_updated":
        this.emit("task_updated", payload as TaskUpdate);
        break;
      case "agv_status_changed":
        this.emit("agv_status_changed", payload as AGVUpdate);
        break;
      case "system_status":
        this.emit("system_status", payload);
        break;
      case "ping":
        // 响应心跳
        this.send({ type: "pong", payload: {} });
        break;
      case "error":
        console.error("服务器错误:", payload.message);
        break;
    }
  }

  // 发送消息
  private send(message: Omit<WsMessage, "timestamp">): void {
    if (this.ws?.readyState === WebSocket.OPEN) {
      this.ws.send(
        JSON.stringify({
          ...message,
          timestamp: Date.now(),
        })
      );
    }
  }

  // 订阅事件
  public subscribe(events: string[]): void {
    this.send({
      type: "subscribe",
      payload: { events },
    });
  }

  // 取消订阅
  public unsubscribe(events: string[]): void {
    this.send({
      type: "unsubscribe",
      payload: { events },
    });
  }

  // 事件监听
  public on(event: string, handler: (data: any) => void): void {
    if (!this.eventHandlers.has(event)) {
      this.eventHandlers.set(event, new Set());
    }
    this.eventHandlers.get(event)!.add(handler);
  }

  // 取消监听
  public off(event: string, handler: (data: any) => void): void {
    this.eventHandlers.get(event)?.delete(handler);
  }

  // 触发事件
  private emit(event: string, data: any): void {
    this.eventHandlers.get(event)?.forEach((handler) => handler(data));
  }

  // 心跳
  private startHeartbeat(): void {
    this.heartbeatInterval = setInterval(() => {
      // 检查最后收到ping的时间，超时则重连
      // 实际项目中可添加更复杂的健康检查
    }, 30000);
  }

  private stopHeartbeat(): void {
    if (this.heartbeatInterval) {
      clearInterval(this.heartbeatInterval);
      this.heartbeatInterval = null;
    }
  }

  private reconnectTimeout: ReturnType<typeof setInterval> | null = null;
  private scheduleReconnect(): void {
    console.log(`${this.reconnectInterval / 1000}秒后尝试重连...`);
    this.reconnectTimeout = setTimeout(() => {
      this.connect();
    }, this.reconnectInterval);
  }

  // 断开连接
  public disconnect(): void {
    if (this.ws) {
      this.ws.close();
      this.ws = null;
    }
    this.stopHeartbeat();
    if (this.reconnectTimeout) {
      clearTimeout(this.reconnectTimeout);
    }
  }

  // 获取连接状态
  public get isConnected(): boolean {
    return this.ws?.readyState === WebSocket.OPEN;
  }
}
