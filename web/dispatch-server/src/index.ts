// src/index.ts
import { AgvScheduler } from "./agvScheduler";
import { HttpServer } from "./httpServer";

// 1. 创建调度器实例
const scheduler = new AgvScheduler(8090);
// 2. 初始化 HTTP 服务
const httpServer = new HttpServer(
    scheduler,
    parseInt(process.env.HTTP_PORT || "3000", 10)
);

// 3. 启动服务
scheduler.start();
httpServer.start();
