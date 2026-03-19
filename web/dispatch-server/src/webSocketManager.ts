import { WebSocketServer, WebSocket } from "ws";
import { EventEmitter } from "events";

// 消息类型定义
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

// WebSocket消息格式
interface WsMessage {
  type: WsMessageType;
  payload: any;
  timestamp: number;
  requestId?: string; // 用于请求-响应匹配
}

// 客户端订阅信息
interface ClientSubscription {
  clientId: string;
  subscriptions: Set<string>; // 订阅的事件列表
  socket: WebSocket;
}

export class WebSocketManager extends EventEmitter {
  private wss: WebSocketServer;
  private clients = new Map<string, ClientSubscription>();
  private heartbeatInterval: NodeJS.Timeout | null = null;

  constructor(port = 8090) {
    super();
    this.wss = new WebSocketServer({ port });
    this.setupConnectionHandlers();
    this.startHeartbeat();
    console.log(`WebSocket服务器启动在 ws://localhost:${port}`);
  }

  // 设置连接处理器
  private setupConnectionHandlers(): void {
    this.wss.on("connection", (socket: WebSocket) => {
      const clientId = this.generateClientId();

      this.clients.set(clientId, {
        clientId,
        subscriptions: new Set(),
        socket,
      });

      console.log(`客户端连接: ${clientId}, 当前连接数: ${this.clients.size}`);

      // 监听消息
      socket.on("message", (data: Buffer) => {
        try {
          const message: WsMessage = JSON.parse(data.toString());
          this.handleMessage(clientId, message);
        } catch (error: any) {
          this.sendError(clientId, `消息格式错误:${error.message}`);
        }
      });

      // 断开连接
      socket.on("close", () => {
        this.clients.delete(clientId);
        console.log(`客户端断开: ${clientId}`);
      });

      // 错误处理
      socket.on("error", (error) => {
        console.error(`客户端错误 ${clientId}:`, error);
        this.clients.delete(clientId);
      });

      // 发送初始系统状态
      this.sendSystemStatus(clientId);
    });
  }

  // 处理客户端消息
  private handleMessage(clientId: string, message: WsMessage): void {
    const { type, payload } = message;

    switch (type) {
      case "subscribe":
        this.handleSubscribe(clientId, payload.events);
        break;
      case "unsubscribe":
        this.handleUnsubscribe(clientId, payload.events);
        break;
      case "pong": {
        // 心跳响应，更新活跃时间
        const client = this.clients.get(clientId);
        if (client) {
          (client.socket as any).lastPong = Date.now();
        }
        break;
      }
      default:
        this.sendError(clientId, `未知消息类型: ${type}`);
    }
  }

  // 订阅事件
  private handleSubscribe(clientId: string, events: string[]): void {
    const client = this.clients.get(clientId);
    if (!client) return;

    events.forEach((event) => client.subscriptions.add(event));
    console.log(`客户端 ${clientId} 订阅事件:`, events);

    this.send(clientId, {
      type: "subscribe_success",
      payload: { events },
    });
  }

  // 取消订阅
  private handleUnsubscribe(clientId: string, events: string[]): void {
    const client = this.clients.get(clientId);
    if (!client) return;

    events.forEach((event) => client.subscriptions.delete(event));
    console.log(`客户端 ${clientId} 取消订阅事件:`, events);
  }

  // 发送消息到指定客户端
  private send(clientId: string, message: Omit<WsMessage, "timestamp">): void {
    const client = this.clients.get(clientId);
    if (!client || client.socket.readyState !== WebSocket.OPEN) return;

    client.socket.send(
      JSON.stringify({
        ...message,
        timestamp: Date.now(),
      })
    );
  }

  // 广播消息给所有订阅的客户端
  public broadcast(event: string, payload: any): void {
    const message: WsMessage = {
      type: event as WsMessageType,
      payload,
      timestamp: Date.now(),
    };

    this.clients.forEach((client, clientId) => {
      if (client.subscriptions.has(event)) {
        this.send(clientId, message);
      }
    });
  }

  // 发送系统状态给客户端
  private sendSystemStatus(clientId: string): void {
    const status = this.emit("get_system_status"); // 通过事件获取最新状态
    this.send(clientId, {
      type: "system_status",
      payload: status,
    });
  }

  // 发送错误消息
  private sendError(clientId: string, error: string): void {
    this.send(clientId, {
      type: "error",
      payload: { message: error },
    });
  }

  // 心跳检测
  private startHeartbeat(): void {
    // 先清理旧的定时器（防止重复启动）
    if (this.heartbeatInterval !== null) {
      clearInterval(this.heartbeatInterval);
    }

    this.heartbeatInterval = setInterval(() => {
      this.clients.forEach((client, clientId) => {
        if (client.socket.readyState === WebSocket.OPEN) {
          this.send(clientId, {
            type: "ping",
            payload: {},
          });
        }
      });
    }, 30000);
  }

  // 获取连接数
  public get connectionCount(): number {
    return this.clients.size;
  }

  private generateClientId(): string {
    return `client_${Date.now()}_${Math.random().toString(36).slice(2, 6)}`;
  }

  // 关闭服务
  public close(): void {
    if (this.heartbeatInterval !== null) {
      clearInterval(this.heartbeatInterval);
      this.heartbeatInterval = null; // 清理后重置
    }

    this.wss.close();
    console.log("WebSocket服务器已关闭");
  }
}
