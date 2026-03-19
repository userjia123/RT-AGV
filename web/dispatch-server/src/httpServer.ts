// httpServer.ts
import express, { Request, Response, NextFunction, Application } from "express";
import cors from "cors";
import { AgvScheduler } from "./agvScheduler";
import {AGVConfig, TaskConfig, TaskPriority} from "./dispatch";

export class HttpServer {
    private app: Application;
    private server: any;
    private port: number;

    constructor(
        private readonly scheduler: AgvScheduler,
        port = 3000
    ) {
        this.port = port;
        this.app = express();
        this.setupMiddleware();
        this.setupRoutes();
        this.setupErrorHandler();
    }

    private setupMiddleware(): void {
        this.app.use(cors());
        this.app.use(express.json({ limit: "10mb" }));

        // 请求日志
        this.app.use((req: Request, res: Response, next: NextFunction) => {
            const start = Date.now();
            res.on("finish", () => {
                const duration = Date.now() - start;
                console.log(`[HTTP] ${req.method} ${req.path} ${res.statusCode} ${duration}ms`);
            });
            next();
        });
    }

    private setupRoutes(): void {
        // 健康检查（无需认证）
        this.app.get("/health", (req: Request, res: Response) => {
            res.json({ status: "ok", timestamp: new Date().toISOString() });
        });

        // API 路由组
        const apiRouter = express.Router();

        // 认证中间件
        apiRouter.use((req: Request, res: Response, next: NextFunction) => {
            const apiKey = req.header("x-api-key");
            if (apiKey !== process.env.AGV_API_KEY) {
                return res.status(401).json({ success: false, error: "无效的API Key" });
            }
            next();
        });

        apiRouter.post("/tasks", this.handleAddTask.bind(this));
        apiRouter.post("/completeTask", this.handleCompleteTask.bind(this));
        apiRouter.get("/tasks/:id", this.handleGetTask.bind(this));
        apiRouter.get("/status", this.handleGetStatus.bind(this));
        apiRouter.post("/agvs", this.handleAddAgv.bind(this));
        apiRouter.get("/agvs", this.handleGetAgvs.bind(this));

        this.app.use("/api", apiRouter);
    }

    private setupErrorHandler(): void {
        this.app.use((err: any, req: Request, res: Response, next: NextFunction) => {
            console.error("[HTTP] 未处理错误:", err);
            res.status(500).json({
                success: false,
                error: process.env.NODE_ENV === "production" ? "内部错误" : err.message,
            });
        });

        // 404 处理
        this.app.use((req: Request, res: Response) => {
            res.status(404).json({ success: false, error: `未找到接口: ${req.path}` });
        });
    }

    // 路由处理器
    private async handleAddTask(req: Request, res: Response): Promise<void> {
        try {
            const { taskConfig, priority = "normal" } = req.body;

            // 验证输入
            if (!this.isValidTaskConfig(taskConfig)) {
                res.status(400).json({
                    success: false,
                    error: "任务配置无效：需要 type 和 destinations 字段",
                });
                return;
            }

            const taskId = this.scheduler.addTask(taskConfig as TaskConfig, priority as TaskPriority);

            res.status(201).json({
                success: true,
                data: { taskId, status: "created" },
            });
        } catch (error) {
            console.error("[HTTP] 创建任务失败:", error);
            res.status(500).json({
                success: false,
                error: "创建任务失败",
            });
        }
    }

    //完成任务
    private handleCompleteTask(req: Request, res: Response): void {
        try {
            const { agvId, taskId } = req.body;

            // 验证输入
            if (!agvId || !taskId) {
                res.status(400).json({
                    success: false,
                    error: "参数agvId、taskId不能为空",
                });
                return;
            }

            this.scheduler
                .completeTask(agvId as string, taskId as string)
                .then(() => {
                    res.status(201).json({
                        success: true,
                        data: { agvId, taskId },
                    });
                });
        } catch (error) {
            console.error("[HTTP] 创建任务失败:", error);
            res.status(500).json({
                success: false,
                error: "创建任务失败",
            });
        }
    }

    private handleGetTask(req: Request, res: Response): void {
        const taskId = req.params.id;
        const task = this.scheduler.getTaskQueue().find(taskId);

        if (!task) {
            res.status(404).json({ success: false, error: "任务不存在" });
            return;
        }

        res.json({ success: true, data: task });
    }

    private handleGetStatus(req: Request, res: Response): void {
        const status = this.scheduler.getStatus();
        res.json({ success: true, data: status });
    }

    private handleAddAgv(req: Request, res: Response): void {
        try {

            // 验证输入
            if (!this.isValidAgvConfig(req.body)) {
                res.status(400).json({
                    success: false,
                    error: "AGV无效：需要 id、type、location字段",
                });
                return;
            }

            this.scheduler.registerAgv(req.body as AGVConfig);

            res.status(201).json({
                success: true,
                data: null,
            });
        } catch (error) {
            console.error("[HTTP] 创建AGV失败:", error);
            res.status(500).json({
                success: false,
                error: "创建AGV失败",
            });
        }
    }

    private handleGetAgvs(req: Request, res: Response): void {
        const agvs = this.scheduler.getAGVManager().getAll();
        res.json({
            success: true,
            data: agvs.map(({ id, status, battery, location, currentTask }) => ({
                id, status, battery, location, currentTask,
            })),
        });
    }

    // 输入验证
    private isValidAgvConfig(config: any): config is AGVConfig {
        return config && typeof config.id === "string"
            && typeof config.type === "string"
            && typeof config.location === "object";
    }

    // 输入验证
    private isValidTaskConfig(config: any): config is TaskConfig {
        return config && typeof config.type === "string" && Array.isArray(config.destinations);
    }

    // 生命周期方法
    public start(): void {
        this.server = this.app.listen(this.port, () => {
            console.log(`✅ HTTP API 服务启动: http://localhost:${this.port}`);
        });
    }

    public stop(): void {
        if (this.server) {
            this.server.close();
            console.log("⏹️  HTTP API 服务已停止");
        }
    }
}