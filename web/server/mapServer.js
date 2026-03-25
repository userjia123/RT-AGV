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

app.listen(3001, () => {
  console.log("地图服务已启动: http://localhost:3001");
});