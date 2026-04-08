const express = require("express");
const cors = require("cors");
const fs = require("fs");
const path = require("path");

const app = express();
app.use(cors());
app.use(express.json({ limit: "50mb" }));

// 确保 public/map 目录存在
const mapDir = path.join(__dirname, "../public/map");
if (!fs.existsSync(mapDir)) {
  fs.mkdirSync(mapDir, { recursive: true });
}

// 确保 public/log 目录存在
const logDir = path.join(__dirname, "../public/log");
if (!fs.existsSync(logDir)) {
  fs.mkdirSync(logDir, { recursive: true });
}

// 保存地图接口
app.post("/api/save-map", (req, res) => {
  const { name, imageData } = req.body;

  // imageData 是 base64 的 PNG
  const base64 = imageData.replace(/^data:image\/png;base64,/, "");
  const filename = `${name}.png`;
  const filepath = path.join(mapDir, filename);

  fs.writeFile(filepath, base64, "base64", (err) => {
    if (err) {
      console.error("保存失败:", err);
      return res.status(500).json({ success: false, message: err.message });
    }
    console.log("地图已保存:", filepath);
    res.json({ success: true, filename });
  });
});

// 获取已保存的地图列表
app.get("/api/map-list", (req, res) => {
  const files = fs.readdirSync(mapDir).filter((f) => f.endsWith(".png"));
  res.json({ files });
});

// ==================== 巡检日志API ====================

// 辅助函数：获取日志文件的日期文件夹路径
function getLogDateDir(date) {
  const dateDir = path.join(logDir, date);
  if (!fs.existsSync(dateDir)) {
    fs.mkdirSync(dateDir, { recursive: true });
  }
  return dateDir;
}

// 辅助函数：获取图片存储路径
function getImageDir(date) {
  const dateDir = getLogDateDir(date);
  const imageDir = path.join(dateDir, "images");
  if (!fs.existsSync(imageDir)) {
    fs.mkdirSync(imageDir, { recursive: true });
  }
  return imageDir;
}

// 辅助函数：生成唯一文件名
function generateLogFilename(date) {
  const now = new Date();
  const timestamp = `${now.getHours().toString().padStart(2, '0')}-${now.getMinutes().toString().padStart(2, '0')}-${now.getSeconds().toString().padStart(2, '0')}`;
  return `patrol_log_${date}_${timestamp}.json`;
}

// 辅助函数：提取日期从文件名
function extractDateFromFilename(filename) {
  // patrol_log_2024-04-08_10-30-00.json -> 2024-04-08
  const match = filename.match(/patrol_log_(\d{4}-\d{2}-\d{2})_/);
  return match ? match[1] : null;
}

// POST /api/save-patrol-log - 保存巡检日志
app.post("/api/save-patrol-log", (req, res) => {
  try {
    let logData = req.body;

    // 验证必要字段
    if (!logData.timestamp) {
      return res.status(400).json({ success: false, message: "缺少必要字段：timestamp" });
    }

    // 提取日期（从timestamp或date字段）
    let date = logData.date;
    if (!date && logData.timestamp) {
      // 从ISO时间戳中提取日期部分 YYYY-MM-DD
      date = new Date(logData.timestamp).toISOString().split('T')[0];
      logData.date = date;
    }

    // 如果传入的是单个日志条目，转换为统一格式
    if (!logData.logs) {
      logData = {
        id: `log_${Date.now()}_${Math.random().toString(36).substr(2, 9)}`,
        timestamp: logData.timestamp,
        date: date,
        logs: [logData],
        summary: {
          totalPoints: 1,
          totalRounds: 1,
          completedRounds: 1,
          imagesCount: logData.imageSaved ? 1 : 0
        }
      };
    }

    const dateDir = getLogDateDir(date);
    const filename = generateLogFilename(date);
    const filepath = path.join(dateDir, filename);

    // 保存日志文件
    fs.writeFileSync(filepath, JSON.stringify(logData, null, 2), "utf8");

    console.log(`巡检日志已保存: ${filepath}`);

    // 如果有图片数据，保存图片
    if (logData.logs && logData.logs.length > 0) {
      const imageDir = getImageDir(date);
      logData.logs.forEach((logEntry, index) => {
        if (logEntry.imageData && logEntry.imageFilename) {
          // imageData是base64格式，去除前缀
          const base64Data = logEntry.imageData.replace(/^data:image\/jpeg;base64,/, "");
          const imagePath = path.join(imageDir, logEntry.imageFilename);
          fs.writeFileSync(imagePath, base64Data, "base64");
          console.log(`快照图片已保存: ${imagePath}`);
          // 移除imageData以减少响应大小
          delete logEntry.imageData;
        }
      });
    }

    res.json({
      success: true,
      filename,
      message: "巡检日志保存成功"
    });

  } catch (error) {
    console.error("保存巡检日志失败:", error);
    res.status(500).json({ success: false, message: error.message });
  }
});

// GET /api/patrol-logs - 获取日志列表
app.get("/api/patrol-logs", (req, res) => {
  try {
    const { date } = req.query;
    let logs = [];

    if (date) {
      // 获取指定日期的日志
      const dateDir = path.join(logDir, date);
      if (fs.existsSync(dateDir)) {
        const files = fs.readdirSync(dateDir)
          .filter(f => f.endsWith('.json') && f.startsWith('patrol_log_'))
          .map(filename => {
            const filepath = path.join(dateDir, filename);
            try {
              const content = fs.readFileSync(filepath, 'utf8');
              const logData = JSON.parse(content);
              return {
                filename,
                date,
                timestamp: logData.timestamp,
                summary: logData.summary || {},
                pointsCount: logData.points ? logData.points.length : 0,
                logsCount: logData.logs ? logData.logs.length : 0,
                imagesCount: (logData.logs || []).filter(l => l.imageSaved).length
              };
            } catch (e) {
              console.error(`读取日志文件失败 ${filename}:`, e);
              return null;
            }
          })
          .filter(Boolean);
        logs = files;
      }
    } else {
      // 获取所有日期的日志
      const dateFolders = fs.readdirSync(logDir)
        .filter(f => fs.statSync(path.join(logDir, f)).isDirectory() && /^\d{4}-\d{2}-\d{2}$/.test(f));

      dateFolders.forEach(dateFolder => {
        const dateDir = path.join(logDir, dateFolder);
        const files = fs.readdirSync(dateDir)
          .filter(f => f.endsWith('.json') && f.startsWith('patrol_log_'))
          .map(filename => {
            const filepath = path.join(dateDir, filename);
            try {
              const content = fs.readFileSync(filepath, 'utf8');
              const logData = JSON.parse(content);
              return {
                filename,
                date: dateFolder,
                timestamp: logData.timestamp,
                summary: logData.summary || {},
                pointsCount: logData.points ? logData.points.length : 0,
                logsCount: logData.logs ? logData.logs.length : 0,
                imagesCount: (logData.logs || []).filter(l => l.imageSaved).length
              };
            } catch (e) {
              console.error(`读取日志文件失败 ${filename}:`, e);
              return null;
            }
          })
          .filter(Boolean);
        logs.push(...files);
      });

      // 按时间戳倒序排序
      logs.sort((a, b) => new Date(b.timestamp) - new Date(a.timestamp));
    }

    res.json({ success: true, logs });

  } catch (error) {
    console.error("获取巡检日志列表失败:", error);
    res.status(500).json({ success: false, message: error.message });
  }
});

// GET /api/patrol-log/:filename - 获取日志详情
app.get("/api/patrol-log/:filename", (req, res) => {
  try {
    const { filename } = req.params;
    const date = extractDateFromFilename(filename);

    if (!date) {
      return res.status(400).json({ success: false, message: "文件名格式无效" });
    }

    const filepath = path.join(logDir, date, filename);

    if (!fs.existsSync(filepath)) {
      return res.status(404).json({ success: false, message: "日志文件不存在" });
    }

    const content = fs.readFileSync(filepath, 'utf8');
    const logData = JSON.parse(content);

    res.json({ success: true, log: logData });

  } catch (error) {
    console.error("获取巡检日志详情失败:", error);
    res.status(500).json({ success: false, message: error.message });
  }
});

// GET /api/patrol-images/:date/:filename - 获取快照图片
app.get("/api/patrol-images/:date/:filename", (req, res) => {
  try {
    const { date, filename } = req.params;
    const imagePath = path.join(logDir, date, "images", filename);

    if (!fs.existsSync(imagePath)) {
      return res.status(404).json({ success: false, message: "图片文件不存在" });
    }

    // 设置正确的Content-Type
    res.setHeader("Content-Type", "image/jpeg");
    res.sendFile(imagePath);

  } catch (error) {
    console.error("获取快照图片失败:", error);
    res.status(500).json({ success: false, message: error.message });
  }
});

// GET /api/patrol-dates - 获取有日志的日期列表
app.get("/api/patrol-dates", (req, res) => {
  try {
    const dateFolders = fs.readdirSync(logDir)
      .filter(f => fs.statSync(path.join(logDir, f)).isDirectory() && /^\d{4}-\d{2}-\d{2}$/.test(f))
      .sort((a, b) => new Date(b) - new Date(a)); // 按日期倒序

    res.json({ success: true, dates: dateFolders });

  } catch (error) {
    console.error("获取日期列表失败:", error);
    res.status(500).json({ success: false, message: error.message });
  }
});

app.listen(3001, () => {
  console.log("地图服务已启动: http://localhost:3001");
  console.log("日志API已就绪");
});