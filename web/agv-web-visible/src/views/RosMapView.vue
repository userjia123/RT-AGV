<template>
  <div class="ros-wrapper">
    <!-- 顶部连接栏 -->
    <div class="top-bar">
      <a-space wrap>
        <span>ROS地址：</span>
        <a-input
          v-model="rosUrl"
          placeholder="ws://172.25.49.32:9090"
          style="width: 220px"
          :disabled="connected"
        />
        <a-button
          :type="connected ? 'outline' : 'primary'"
          :status="connected ? 'danger' : 'normal'"
          @click="toggleConnect"
        >
          {{ connected ? "断开" : "连接ROS" }}
        </a-button>
        <a-tag :color="connected ? 'green' : 'red'">
          {{ statusText }}
        </a-tag>
        <a-divider direction="vertical" />
        <span>操作模式：</span>
        <a-radio-group v-model="navMode" type="button">
          <a-radio value="view">查看</a-radio>
          <a-radio value="goal">设置目标点</a-radio>
          <a-radio value="pose">设置初始位置</a-radio>
          <a-radio value="patrol">添加巡检点</a-radio>
        </a-radio-group>
        <a-divider direction="vertical" />
        <span>显示模式：</span>
        <a-switch
          v-model="fillMode"
          checked-text="铺满"
          unchecked-text="自由缩放"
          @change="onFillModeChange"
        />

        <a-divider direction="vertical" />
        <a-button
          type="outline"
          @click="showSaveDialog = true"
          :disabled="!mapReceived"
        >
          💾 保存地图
        </a-button>

        <!-- 保存对话框 -->
        <a-modal
          v-model:visible="showSaveDialog"
          title="保存地图"
          @ok="confirmSave"
          @cancel="showSaveDialog = false"
          ok-text="保存"
        >
          <a-space direction="vertical" style="width: 100%">
            <span>地图名称（留空则使用时间戳）：</span>
            <a-input
              v-model="saveMapName"
              placeholder="例如：warehouse_map"
              allow-clear
            />
            <a-typography-text type="secondary">
              将保存为：{{ previewFilename }}
            </a-typography-text>
          </a-space>
        </a-modal>
      </a-space>
    </div>

    <div class="main-area">
      <!-- 地图区域 -->
      <div class="map-area" ref="mapArea">
        <canvas
          ref="mapCanvas"
          class="map-canvas"
          @click="handleCanvasClick"
          @mousemove="handleMouseMove"
          @wheel.prevent="handleWheel"
          @mousedown="handleMouseDown"
          @mouseup="handleMouseUp"
          @mouseleave="handleMouseUp"
          :style="{ cursor: cursorStyle }"
        />
        <div v-if="!mapReceived" class="map-placeholder">
          {{ connected ? "等待地图数据 (/map)..." : "请先连接ROS" }}
        </div>
        <div class="coord-bar">
          <span>鼠标：({{ mouse.x }}, {{ mouse.y }})</span>
          <span style="margin-left: 16px">
            机器人：({{ robot.x }}, {{ robot.y }}) 朝向：{{ robot.yaw }}°
          </span>
          <span style="margin-left: 16px"
            >缩放：{{ Math.round(zoom * 100) }}%</span
          >
        </div>
      </div>

      <!-- 右侧控制面板 -->
      <div class="side-panel">
        <!-- 地图信息 -->
        <div class="panel-card">
          <div class="panel-title">地图信息</div>
          <div class="panel-row">
            <span>尺寸</span>
            <span>{{ mapMeta.width }} × {{ mapMeta.height }} px</span>
          </div>
          <div class="panel-row">
            <span>分辨率</span><span>{{ mapMeta.resolution }} m/px</span>
          </div>
          <div class="panel-row">
            <span>原点</span>
            <span>({{ mapMeta.originX }}, {{ mapMeta.originY }})</span>
          </div>
        </div>

        <!-- 导航目标 -->
        <div class="panel-card" v-show="navMode === 'goal'">
          <div class="panel-title">导航目标点</div>
          <div class="panel-row">
            <span>X</span>
            <a-input-number
              v-model="goal.x"
              :precision="2"
              style="width: 120px"
            />
          </div>
          <div class="panel-row" style="margin-top: 8px">
            <span>Y</span>
            <a-input-number
              v-model="goal.y"
              :precision="2"
              style="width: 120px"
            />
          </div>
          <div class="panel-row" style="margin-top: 8px">
            <span>朝向(°)</span>
            <a-input-number
              v-model="goal.yawDeg"
              :min="-180"
              :max="180"
              :precision="1"
              style="width: 120px"
            />
          </div>
          <a-button
            type="primary"
            long
            style="margin-top: 12px"
            :disabled="!connected || !mapReceived"
            @click="sendNavGoal"
          >
            发送导航目标
          </a-button>
        </div>

        <!-- 手动控制 -->
        <div class="panel-card" v-show="navMode === 'view'">
          <div class="panel-title">手动控制</div>
          <div class="dpad">
            <div class="dpad-row">
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(1, 0)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
                >↑</a-button
              >
            </div>
            <div class="dpad-row">
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(0, 1)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
                >←</a-button
              >
              <a-button class="dpad-btn stop-btn" @click="sendCmdVel(0, 0)"
                >■</a-button
              >
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(0, -1)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
                >→</a-button
              >
            </div>
            <div class="dpad-row">
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(-1, 0)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
                >↓</a-button
              >
            </div>
          </div>
          <div class="panel-row" style="margin-top: 8px">
            <span>线速度</span>
            <a-input-number
              v-model="speed.linear"
              :min="0.1"
              :max="1.0"
              :step="0.1"
              :precision="1"
              style="width: 100px"
            />
            <span>m/s</span>
          </div>
          <div class="panel-row" style="margin-top: 4px">
            <span>角速度</span>
            <a-input-number
              v-model="speed.angular"
              :min="0.1"
              :max="1.5"
              :step="0.1"
              :precision="1"
              style="width: 100px"
            />
            <span>r/s</span>
          </div>
        </div>

        <!-- 巡检任务 -->
        <div class="panel-card" v-show="navMode === 'patrol'">
          <div class="panel-title">🔍 巡检任务</div>

          <!-- 添加任务点 -->
          <div class="panel-row" style="margin-bottom: 6px">
            <span style="font-size: 12px; color: #999">
              {{
                navMode === "patrol"
                  ? "点击地图添加任务点"
                  : "切换到巡检模式添加点"
              }}
            </span>
          </div>
          <a-button
            :type="navMode === 'patrol' ? 'primary' : 'outline'"
            long
            size="small"
            @click="navMode = navMode === 'patrol' ? 'view' : 'patrol'"
            style="margin-bottom: 8px"
          >
            {{
              navMode === "patrol"
                ? " 点击地图中添加..."
                : " 进入添加任务点模式"
            }}
          </a-button>

          <!-- 任务点列表 -->
          <div class="patrol-list" v-if="patrolPoints.length > 0">
            <div
              v-for="(pt, idx) in patrolPoints"
              :key="idx"
              class="patrol-item"
              :class="{
                active: patrolState.currentIdx === idx && patrolState.running,
              }"
            >
              <span class="patrol-index">{{ idx + 1 }}</span>
              <span class="patrol-coord">
                ({{ pt.x.toFixed(2) }}, {{ pt.y.toFixed(2) }}) 朝向{{
                  pt.yawDeg
                }}°
              </span>
              <a-button
                size="mini"
                status="danger"
                @click="removePatrolPoint(idx)"
                :disabled="patrolState.running"
                >✕</a-button
              >
            </div>
          </div>
          <div
            v-else
            style="
              color: #bbb;
              font-size: 12px;
              text-align: center;
              padding: 8px 0;
            "
          >
            暂无任务点
          </div>

          <a-divider style="margin: 8px 0" />

          <!-- 巡检参数 -->
          <div class="panel-row" style="margin-bottom: 6px">
            <span>巡检次数</span>
            <a-input-number
              v-model="patrolConfig.totalRounds"
              :min="1"
              :max="99"
              style="width: 80px"
              :disabled="patrolState.running"
            />
            <span>次</span>
          </div>
          <div class="panel-row" style="margin-bottom: 6px">
            <span>间隔时间</span>
            <a-input-number
              v-model="patrolConfig.intervalSec"
              :min="0"
              :max="3600"
              style="width: 80px"
              :disabled="patrolState.running"
            />
            <span>秒</span>
          </div>

          <!-- 巡检状态 -->
          <div
            class="patrol-status"
            v-if="patrolState.running || patrolState.waiting"
          >
            <a-tag v-if="patrolState.running" color="blue">
              第 {{ patrolState.currentRound }}/{{
                patrolConfig.totalRounds
              }}
              轮， 前往第 {{ patrolState.currentIdx + 1 }}/{{
                patrolPoints.length
              }}
              点
            </a-tag>
            <a-tag v-if="patrolState.waiting" color="orange">
              等待下一轮：{{ patrolState.countdownSec }}s
            </a-tag>
          </div>
          <div
            v-if="patrolState.done"
            style="color: green; font-size: 12px; text-align: center"
          >
            ✅ 巡检任务完成！
          </div>

          <!-- 控制按钮 -->
          <div style="display: flex; gap: 6px; margin-top: 8px">
            <a-button
              type="primary"
              style="flex: 1"
              :disabled="
                !connected || // 未连接时禁用
                !mapReceived || // 地图未加载时禁用
                patrolPoints.length === 0 || //没有添加任何巡检点时禁用
                patrolState.running || //正在巡检时禁用
                patrolState.waiting //正在等待间隔时禁用
              "
              @click="startPatrol"
            >
              开始巡检
            </a-button>
            <a-button
              status="danger"
              style="flex: 1"
              :disabled="!patrolState.running && !patrolState.waiting"
              @click="stopPatrol"
            >
              停止
            </a-button>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref, computed, onUnmounted, nextTick } from "vue";
import * as ROSLIB from "roslib";

export default defineComponent({
  name: "RosMapView",
  setup() {
    // ── 连接 ──────────────────────────────────
    const rosUrl = ref("ws://172.25.49.32:9090");
    const connected = ref(false);
    const statusText = ref("未连接");
    const navMode = ref("view");

    // ── 地图 ──────────────────────────────────
    const mapCanvas = ref<HTMLCanvasElement>();
    const mapArea = ref<HTMLDivElement>();
    const mapReceived = ref(false);
    const mapMeta = ref({
      width: 0,
      height: 0,
      resolution: 0.05,
      originX: 0,
      originY: 0,
    });

    // 离屏canvas：保存原始地图像素，不受视口影响
    let offscreen: HTMLCanvasElement | null = null;

    let mapInitialized = false;
    // ── 视口状态 ──────────────────────────────
    const zoom = ref(1);
    const pan = ref({ x: 0, y: 0 }); // 画面平移偏移（屏幕像素）
    const fillMode = ref(false); // false=自由缩放，true=铺满
    let isDragging = false;
    let dragStart = { x: 0, y: 0 };
    let panStart = { x: 0, y: 0 };
    let followRobot = true; // 收到小车位置后自动居中

    // ── 坐标 ──────────────────────────────────
    const mouse = ref({ x: "0.00", y: "0.00" });
    const robot = ref({ x: "0.00", y: "0.00", yaw: "0.0" });
    const goal = ref({ x: 0, y: 0, yawDeg: 0 });

    // ── 速度控制 ──────────────────────────────
    const speed = ref({ linear: 0.3, angular: 0.5 });
    let cmdTimer: ReturnType<typeof setInterval> | null = null;

    // ── ROS ───────────────────────────────────
    let ros: ROSLIB.Ros | null = null;
    let mapSub: ROSLIB.Topic | null = null;
    let amclSub: ROSLIB.Topic | null = null;
    let cmdVelTopic: ROSLIB.Topic | null = null;

    const cursorStyle = computed(() => {
      if (isDragging) return "grabbing";
      if (navMode.value !== "view") return "crosshair";
      return "grab";
    });
    // ── 地图后端服务 ───────────────────────────────────
    const showSaveDialog = ref(false);
    const saveMapName = ref("");
    const saving = ref(false);

    const previewFilename = computed(() => {
      const name = saveMapName.value.trim() || getTimestamp();
      return `${name}.png`;
    });

    const getTimestamp = () => {
      const now = new Date();
      return `map_${now.getFullYear()}${String(now.getMonth() + 1).padStart(
        2,
        "0"
      )}${String(now.getDate()).padStart(2, "0")}_${String(
        now.getHours()
      ).padStart(2, "0")}${String(now.getMinutes()).padStart(2, "0")}${String(
        now.getSeconds()
      ).padStart(2, "0")}`;
    };

    const confirmSave = async () => {
      if (!offscreen) return;
      saving.value = true;

      // 把离屏canvas（纯地图，无机器人标记）转成PNG base64
      const imageData = offscreen.toDataURL("image/png");
      const name = saveMapName.value.trim() || getTimestamp();

      try {
        const res = await fetch("http://localhost:3001/api/save-map", {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ name, imageData }),
        });
        const result = await res.json();
        if (result.success) {
          // 用 arco 的 Message 提示
          (window as any).$message?.success(`已保存：${result.filename}`);
          showSaveDialog.value = false;
          saveMapName.value = "";
        } else {
          (window as any).$message?.error("保存失败：" + result.message);
        }
      } catch {
        (window as any).$message?.error(
          "无法连接保存服务，请确认 yarn map-server 已启动"
        );
      }
      saving.value = false;
    };

    // ── 巡检 ──────────────────────────────────
    const patrolPoints = ref<{ x: number; y: number; yawDeg: number }[]>([]);
    const patrolConfig = ref({ totalRounds: 1, intervalSec: 10 });
    const patrolState = ref({
      running: false,
      waiting: false,
      done: false,
      currentRound: 1,
      currentIdx: 0,
      countdownSec: 0,
    });
    let patrolResultSub: ROSLIB.Topic | null = null;
    let patrolCountdownTimer: ReturnType<typeof setInterval> | null = null;
    let patrolWaitTimer: ReturnType<typeof setTimeout> | null = null;

    // ═══════════════════════════════════════════
    // 连接
    // ═══════════════════════════════════════════
    const toggleConnect = () => {
      if (connected.value) {
        disconnect();
        return;
      }
      statusText.value = "连接中...";
      ros = new ROSLIB.Ros({ url: rosUrl.value });
      ros.on("connection", () => {
        connected.value = true;
        statusText.value = "已连接";
        initTopics();
      });
      ros.on("error", () => {
        statusText.value = "连接失败";
        connected.value = false;
      });
      ros.on("close", () => {
        statusText.value = "已断开";
        connected.value = false;
      });
    };

    const disconnect = () => {
      mapSub?.unsubscribe();
      amclSub?.unsubscribe();
      ros?.close();
      connected.value = false;
      statusText.value = "未连接";
    };

    // ═══════════════════════════════════════════
    // 话题
    // ═══════════════════════════════════════════
    const initTopics = () => {
      if (!ros) return;

      mapSub = new ROSLIB.Topic({
        ros,
        name: "/map",
        messageType: "nav_msgs/OccupancyGrid",
        throttle_rate: 2000,
      });
      mapSub.subscribe((msg: any) => {
        const info = msg.info;
        mapMeta.value = {
          width: info.width,
          height: info.height,
          resolution: info.resolution,
          originX: parseFloat(info.origin.position.x.toFixed(2)),
          originY: parseFloat(info.origin.position.y.toFixed(2)),
        };
        buildOffscreen(info, msg.data);
      });

      // 优先用 amcl_pose，没有则用 odom
      const poseHandler = (msg: any) => {
        const p = msg.pose.pose || msg.pose; // amcl_pose 和 odom 结构略有不同
        if (!p) return;
        const yaw = quaternionToYaw(p.orientation);
        robot.value = {
          x: p.position.x.toFixed(2),
          y: p.position.y.toFixed(2),
          yaw: ((yaw * 180) / Math.PI).toFixed(1),
        };
        redraw();
      };

      amclSub = new ROSLIB.Topic({
        ros,
        name: "/amcl_pose",
        messageType: "geometry_msgs/PoseWithCovarianceStamped",
        throttle_rate: 200,
      });
      amclSub.subscribe(poseHandler);

      // 同时订阅 odom 作为备用
      const odomSub = new ROSLIB.Topic({
        ros,
        name: "/odom",
        messageType: "nav_msgs/Odometry",
        throttle_rate: 200,
      });
      odomSub.subscribe(poseHandler);
      amclSub.subscribe((msg: any) => {
        const p = msg.pose.pose;
        const yaw = quaternionToYaw(p.orientation);
        robot.value = {
          x: p.position.x.toFixed(2),
          y: p.position.y.toFixed(2),
          yaw: ((yaw * 180) / Math.PI).toFixed(1),
        };
        // if (followRobot) centerOnRobot();
        redraw();
      });

      cmdVelTopic = new ROSLIB.Topic({
        ros,
        name: "/cmd_vel",
        messageType: "geometry_msgs/Twist",
      });

      // 订阅 move_base 导航结果
      patrolResultSub = new ROSLIB.Topic({
        ros,
        name: "/move_base/result",
        messageType: "move_base_msgs/MoveBaseActionResult",
      });
      patrolResultSub.subscribe((msg: any) => {
        // status: 3 = SUCCEEDED
        if (msg.status?.status === 3 && patrolState.value.running) {
          onPatrolPointReached();
        }
      });
    };

    // ═══════════════════════════════════════════
    // 地图：构建离屏canvas
    // ═══════════════════════════════════════════
    const buildOffscreen = (info: any, data: number[]) => {
      offscreen = document.createElement("canvas");
      offscreen.width = info.width;
      offscreen.height = info.height;
      const ctx = offscreen.getContext("2d")!;
      const imgData = ctx.createImageData(info.width, info.height);

      for (let i = 0; i < data.length; i++) {
        const val = data[i];
        let c = 180;
        if (val === 0) c = 255;
        else if (val > 0) c = 0;

        const row = info.height - 1 - Math.floor(i / info.width);
        const col = i % info.width;
        const idx = (row * info.width + col) * 4;
        imgData.data[idx] = c;
        imgData.data[idx + 1] = c;
        imgData.data[idx + 2] = c;
        imgData.data[idx + 3] = 255;
      }
      ctx.putImageData(imgData, 0, 0);
      mapReceived.value = true;

      ctx.putImageData(imgData, 0, 0);
      mapReceived.value = true;

      // 只有第一次收到地图时才初始化视口，之后更新地图不重置缩放
      if (!mapInitialized) {
        mapInitialized = true;
        nextTick(() => {
          const area = mapArea.value;
          if (!area || !offscreen) return;
          zoom.value = 1;
          pan.value = {
            x: (area.clientWidth - offscreen.width) / 2,
            y: (area.clientHeight - offscreen.height) / 2,
          };
          redraw();
        });
      } else {
        redraw(); // 地图更新时只重绘，不重置视口
      }
    };

    // 自动计算zoom让地图铺满容器
    const fitMapToContainer = () => {
      const area = mapArea.value;
      if (!area || !offscreen) return;
      // 完全拉伸铺满，不保留边距
      zoom.value = Math.min(
        area.clientWidth / offscreen.width,
        area.clientHeight / offscreen.height
      );
      pan.value = {
        x: (area.clientWidth - offscreen.width * zoom.value) / 2,
        y: (area.clientHeight - offscreen.height * zoom.value) / 2,
      };
      redraw();
    };

    // ═══════════════════════════════════════════
    // 渲染：把离屏canvas按zoom/pan绘制到显示canvas
    // ═══════════════════════════════════════════
    const redraw = () => {
      const canvas = mapCanvas.value;
      const area = mapArea.value;
      if (!canvas || !area || !offscreen) return;

      // 显示canvas始终与容器同尺寸
      canvas.width = area.clientWidth;
      canvas.height = area.clientHeight;

      const ctx = canvas.getContext("2d")!;
      ctx.clearRect(0, 0, canvas.width, canvas.height);

      // 绘制地图
      ctx.save();
      ctx.translate(pan.value.x, pan.value.y);
      ctx.scale(zoom.value, zoom.value);
      ctx.imageSmoothingEnabled = false;
      ctx.drawImage(offscreen, 0, 0);

      // 绘制机器人
      drawRobot(ctx);

      // 绘制目标点
      drawGoalMarker(ctx);

      // 绘制巡检点
      drawPatrolPoints(ctx);

      ctx.restore();
    };

    const drawRobot = (ctx: CanvasRenderingContext2D) => {
      const { resolution, originX, originY } = mapMeta.value;
      if (!offscreen) return;

      // 如果从未收到位置数据，不绘制
      if (robot.value.x === "0.00" && robot.value.y === "0.00") return;

      const rx = (parseFloat(robot.value.x) - originX) / resolution;
      const ry =
        offscreen.height - (parseFloat(robot.value.y) - originY) / resolution;
      const yawRad = (parseFloat(robot.value.yaw) * Math.PI) / 180;
      const r = 8 / zoom.value;

      ctx.save();
      ctx.translate(rx, ry);
      ctx.rotate(-yawRad);
      ctx.beginPath();
      ctx.arc(0, 0, r, 0, Math.PI * 2);
      ctx.fillStyle = "rgba(30,120,255,0.9)";
      ctx.fill();
      ctx.strokeStyle = "white";
      ctx.lineWidth = 2 / zoom.value;
      ctx.stroke();
      ctx.beginPath();
      ctx.moveTo(0, 0);
      ctx.lineTo(r * 2, 0);
      ctx.strokeStyle = "#ff4400";
      ctx.lineWidth = 3 / zoom.value;
      ctx.stroke();
      ctx.restore();
    };

    const drawGoalMarker = (ctx: CanvasRenderingContext2D) => {
      if (goal.value.x === 0 && goal.value.y === 0) return;
      if (!offscreen) return;
      const { resolution, originX, originY } = mapMeta.value;
      const gx = (goal.value.x - originX) / resolution;
      const gy = offscreen.height - (goal.value.y - originY) / resolution;
      const r = 6 / zoom.value;

      ctx.save();
      ctx.translate(gx, gy);
      ctx.beginPath();
      ctx.arc(0, 0, r, 0, Math.PI * 2);
      ctx.fillStyle = "rgba(255,60,60,0.9)";
      ctx.fill();
      ctx.strokeStyle = "red";
      ctx.lineWidth = 2 / zoom.value;
      ctx.beginPath();
      ctx.moveTo(-r * 2, 0);
      ctx.lineTo(r * 2, 0);
      ctx.moveTo(0, -r * 2);
      ctx.lineTo(0, r * 2);
      ctx.stroke();
      ctx.restore();
    };

    // 绘制巡检点函数
    const drawPatrolPoints = (ctx: CanvasRenderingContext2D) => {
      if (!offscreen || patrolPoints.value.length === 0) return;
      const { resolution, originX, originY } = mapMeta.value;

      patrolPoints.value.forEach((pt, idx) => {
        const px = (pt.x - originX) / resolution;
        const py = offscreen!.height - (pt.y - originY) / resolution;
        const isActive =
          patrolState.value.running && patrolState.value.currentIdx === idx;
        const r = 7 / zoom.value;

        ctx.save();
        ctx.translate(px, py);

        // 圆圈：当前目标点高亮
        ctx.beginPath();
        ctx.arc(0, 0, r, 0, Math.PI * 2);
        ctx.fillStyle = isActive
          ? "rgba(255,200,0,0.9)"
          : "rgba(0,200,100,0.85)";
        ctx.fill();
        ctx.strokeStyle = "white";
        ctx.lineWidth = 2 / zoom.value;
        ctx.stroke();

        // 编号
        ctx.fillStyle = "#000";
        ctx.font = `${12 / zoom.value}px Arial`;
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText(String(idx + 1), 0, 0);

        ctx.restore();
      });
    };

    // ═══════════════════════════════════════════
    // 小车居中
    // ═══════════════════════════════════════════
    const centerOnRobot = () => {
      const area = mapArea.value;
      if (!area || !offscreen) return;
      const { resolution, originX, originY } = mapMeta.value;
      const rx = (parseFloat(robot.value.x) - originX) / resolution;
      const ry =
        offscreen.height - (parseFloat(robot.value.y) - originY) / resolution;
      // 让机器人在屏幕中心
      pan.value = {
        x: area.clientWidth / 2 - rx * zoom.value,
        y: area.clientHeight / 2 - ry * zoom.value,
      };
    };

    // 原始1:1像素居中
    const resetToOriginal = () => {
      const area = mapArea.value;
      if (!area || !offscreen) return;
      followRobot = false;
      zoom.value = 1;
      pan.value = {
        x: (area.clientWidth - offscreen.width) / 2,
        y: (area.clientHeight - offscreen.height) / 2,
      };
      redraw();
    };
    const resetView = () => {
      followRobot = false;
      fitMapToContainer();
      redraw();
    };

    // ═══════════════════════════════════════════
    // 鼠标交互
    // ═══════════════════════════════════════════

    // 屏幕坐标 → 世界坐标
    const screenToWorld = (sx: number, sy: number) => {
      if (!offscreen) return { x: 0, y: 0 };
      const { resolution, originX, originY } = mapMeta.value;
      const mapX = (sx - pan.value.x) / zoom.value;
      const mapY = (sy - pan.value.y) / zoom.value;
      return {
        x: mapX * resolution + originX,
        y: (offscreen.height - mapY) * resolution + originY,
      };
    };

    const getCanvasXY = (e: MouseEvent) => {
      const canvas = mapCanvas.value!;
      const rect = canvas.getBoundingClientRect();
      return { sx: e.clientX - rect.left, sy: e.clientY - rect.top };
    };

    const handleMouseMove = (e: MouseEvent) => {
      const { sx, sy } = getCanvasXY(e);
      const w = screenToWorld(sx, sy);
      mouse.value = { x: w.x.toFixed(2), y: w.y.toFixed(2) };

      if (isDragging) {
        followRobot = false; // 手动拖拽时取消自动跟随
        pan.value = {
          x: panStart.x + (e.clientX - dragStart.x),
          y: panStart.y + (e.clientY - dragStart.y),
        };
        redraw();
      }
    };

    const handleMouseDown = (e: MouseEvent) => {
      if (navMode.value !== "view") return;
      if (fillMode.value) return; // 铺满模式下不允许拖拽
      isDragging = true;
      dragStart = { x: e.clientX, y: e.clientY };
      panStart = { x: pan.value.x, y: pan.value.y };
    };

    const handleMouseUp = () => {
      isDragging = false;
    };

    const handleCanvasClick = (e: MouseEvent) => {
      if (navMode.value === "view" || isDragging) return;
      const { sx, sy } = getCanvasXY(e);
      const w = screenToWorld(sx, sy);

      if (navMode.value === "goal") {
        goal.value.x = parseFloat(w.x.toFixed(2));
        goal.value.y = parseFloat(w.y.toFixed(2));
        redraw();
      } else if (navMode.value === "pose") {
        robot.value.x = w.x.toFixed(2);
        robot.value.y = w.y.toFixed(2);
        sendInitialPose(w.x, w.y);
        redraw();
      } else if (navMode.value === "patrol") {
        // 添加巡检任务点
        patrolPoints.value.push({
          x: parseFloat(w.x.toFixed(2)),
          y: parseFloat(w.y.toFixed(2)),
          yawDeg: 0,
        });
        redraw();
      }
    };

    const handleWheel = (e: WheelEvent) => {
      if (fillMode.value) return; // 铺满模式下不允许缩放
      followRobot = false;
      const { sx, sy } = getCanvasXY(e);
      const factor = e.deltaY < 0 ? 1.1 : 0.9;
      const newZoom = Math.min(8, Math.max(0.1, zoom.value * factor));
      pan.value = {
        x: sx - (sx - pan.value.x) * (newZoom / zoom.value),
        y: sy - (sy - pan.value.y) * (newZoom / zoom.value),
      };
      zoom.value = newZoom;
      redraw();
    };

    // ═══════════════════════════════════════════
    // 切换视窗模式
    // ═══════════════════════════════════════════
    const onFillModeChange = (val: boolean) => {
      if (val) {
        fitMapToContainer();
      } else {
        resetToOriginal();
      }
    };

    // ═══════════════════════════════════════════
    // 发布话题
    // ═══════════════════════════════════════════
    const sendNavGoal = () => {
      if (!ros) return;
      const yaw = (goal.value.yawDeg * Math.PI) / 180;
      const topic = new ROSLIB.Topic({
        ros,
        name: "/move_base_simple/goal",
        messageType: "geometry_msgs/PoseStamped",
      });
      topic.publish({
        header: { frame_id: "map", stamp: { secs: 0, nsecs: 0 } },
        pose: {
          position: { x: goal.value.x, y: goal.value.y, z: 0 },
          orientation: {
            x: 0,
            y: 0,
            z: Math.sin(yaw / 2),
            w: Math.cos(yaw / 2),
          },
        },
      });
    };

    // 发送巡检目标点
    const sendPatrolGoal = (pt: { x: number; y: number; yawDeg: number }) => {
      if (!ros) return;
      const yaw = (pt.yawDeg * Math.PI) / 180;
      const topic = new ROSLIB.Topic({
        ros,
        name: "/move_base_simple/goal",
        messageType: "geometry_msgs/PoseStamped",
      });
      topic.publish({
        header: { frame_id: "map", stamp: { secs: 0, nsecs: 0 } },
        pose: {
          position: { x: pt.x, y: pt.y, z: 0 },
          orientation: {
            x: 0,
            y: 0,
            z: Math.sin(yaw / 2),
            w: Math.cos(yaw / 2),
          },
        },
      });
    };

    // 开始巡检
    const startPatrol = () => {
      if (patrolPoints.value.length === 0) return;
      patrolState.value = {
        running: true,
        waiting: false,
        done: false,
        currentRound: 1,
        currentIdx: 0,
        countdownSec: 0,
      };
      sendPatrolGoal(patrolPoints.value[0]);
      redraw();
    };

    // 到达一个任务点后的处理
    const onPatrolPointReached = () => {
      const state = patrolState.value;
      const nextIdx = state.currentIdx + 1;

      if (nextIdx < patrolPoints.value.length) {
        // 本轮还有下一个点
        state.currentIdx = nextIdx;
        sendPatrolGoal(patrolPoints.value[nextIdx]);
        redraw();
      } else {
        // 本轮结束
        if (state.currentRound >= patrolConfig.value.totalRounds) {
          // 全部轮次完成
          state.running = false;
          state.done = true;
          redraw();
        } else {
          // 还有下一轮，等待间隔
          state.running = false;
          state.waiting = true;
          state.countdownSec = patrolConfig.value.intervalSec;

          patrolCountdownTimer = setInterval(() => {
            patrolState.value.countdownSec -= 1;
            if (patrolState.value.countdownSec <= 0) {
              clearInterval(patrolCountdownTimer!);
              patrolCountdownTimer = null;
            }
          }, 1000);

          patrolWaitTimer = setTimeout(() => {
            state.waiting = false;
            state.running = true;
            state.currentRound += 1;
            state.currentIdx = 0;
            sendPatrolGoal(patrolPoints.value[0]);
            redraw();
          }, patrolConfig.value.intervalSec * 1000);
        }
      }
    };

    // 停止巡检
    const stopPatrol = () => {
      if (patrolCountdownTimer) {
        clearInterval(patrolCountdownTimer);
        patrolCountdownTimer = null;
      }
      if (patrolWaitTimer) {
        clearTimeout(patrolWaitTimer);
        patrolWaitTimer = null;
      }
      patrolState.value.running = false;
      patrolState.value.waiting = false;
      // 发送当前位置停止移动
      sendCmdVel(0, 0);
      redraw();
    };

    // 删除任务点
    const removePatrolPoint = (idx: number) => {
      patrolPoints.value.splice(idx, 1);
      redraw();
    };

    const sendInitialPose = (x: number, y: number) => {
      if (!ros) return;
      const topic = new ROSLIB.Topic({
        ros,
        name: "/initialpose",
        messageType: "geometry_msgs/PoseWithCovarianceStamped",
      });
      topic.publish({
        header: { frame_id: "map", stamp: { secs: 0, nsecs: 0 } },
        pose: {
          pose: {
            position: { x, y, z: 0 },
            orientation: { x: 0, y: 0, z: 0, w: 1 },
          },
          covariance: new Array(36).fill(0),
        },
      });
    };

    const sendCmdVel = (linear: number, angular: number) => {
      if (!ros || !cmdVelTopic) return;
      cmdVelTopic.publish({
        linear: { x: linear, y: 0, z: 0 },
        angular: { x: 0, y: 0, z: angular },
      });
    };

    const startCmd = (linearFactor: number, angularFactor: number) => {
      if (cmdTimer) return;
      cmdTimer = setInterval(() => {
        sendCmdVel(
          linearFactor * speed.value.linear,
          angularFactor * speed.value.angular
        );
      }, 100);
    };

    const stopCmd = () => {
      if (cmdTimer) {
        clearInterval(cmdTimer);
        cmdTimer = null;
      }
      sendCmdVel(0, 0);
    };

    const quaternionToYaw = (q: any) =>
      Math.atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z));

    onUnmounted(() => {
      stopCmd();
      stopPatrol(); // ← 加这行
      mapSub?.unsubscribe();
      amclSub?.unsubscribe();
      patrolResultSub?.unsubscribe(); // ← 加这行
      ros?.close();
    });

    return {
      rosUrl,
      connected,
      statusText,
      navMode,
      zoom,
      mapCanvas,
      mapArea,
      mapReceived,
      mapMeta,
      mouse,
      robot,
      goal,
      speed,
      cursorStyle,
      toggleConnect,
      handleCanvasClick,
      handleMouseMove,
      handleMouseDown,
      handleMouseUp,
      handleWheel,
      sendNavGoal,
      startCmd,
      stopCmd,
      sendCmdVel,
      resetView,
      resetToOriginal,
      fillMode,
      onFillModeChange,
      fitMapToContainer,

      showSaveDialog,
      saveMapName,
      saving,
      previewFilename,
      confirmSave,

      patrolPoints,
      patrolConfig,
      patrolState,
      startPatrol,
      stopPatrol,
      removePatrolPoint,
    };
  },
});
</script>

<style scoped lang="less">
.ros-wrapper {
  width: 100%;
  height: 100vh;
  display: flex;
  flex-direction: column;
  background: #f0f2f5;
  padding: 10px;
  box-sizing: border-box;
}

.top-bar {
  background: #fff;
  border-radius: 8px;
  padding: 10px 16px;
  margin-bottom: 10px;
  box-shadow: 0 1px 4px rgba(0, 0, 0, 0.08);
  flex-shrink: 0;
}

.main-area {
  flex: 1;
  display: flex;
  gap: 10px;
  min-height: 0;
}

.map-area {
  flex: 1;
  background: #1a1a2e;
  border-radius: 8px;
  position: relative;
  overflow: hidden;

  .map-canvas {
    width: 100%;
    height: 100%;
    display: block;
  }

  .map-placeholder {
    position: absolute;
    top: 50%;
    left: 50%;
    transform: translate(-50%, -50%);
    color: #888;
    font-size: 16px;
    pointer-events: none;
  }

  .coord-bar {
    position: absolute;
    bottom: 8px;
    left: 8px;
    background: rgba(0, 0, 0, 0.6);
    color: #fff;
    padding: 4px 12px;
    border-radius: 4px;
    font-size: 12px;
    pointer-events: none;
  }
}

.side-panel {
  width: 260px;
  display: flex;
  flex-direction: column;
  gap: 10px;
  overflow-y: auto;
}

.panel-card {
  background: #fff;
  border-radius: 8px;
  padding: 12px 16px;
  box-shadow: 0 1px 4px rgba(0, 0, 0, 0.08);
}

.panel-title {
  font-weight: 600;
  margin-bottom: 10px;
  color: #333;
}

.panel-row {
  display: flex;
  justify-content: space-between;
  align-items: center;
  font-size: 13px;
  color: #555;
}

.dpad {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 4px;

  .dpad-row {
    display: flex;
    gap: 4px;
  }

  .dpad-btn {
    width: 48px;
    height: 48px;
    font-size: 18px;
  }

  .stop-btn {
    background: #ff4d4f;
    color: white;
    border-color: #ff4d4f;
  }
}

//巡检相关样式
.patrol-list {
  max-height: 160px;
  overflow-y: auto;
  margin-bottom: 4px;
}

.patrol-item {
  display: flex;
  align-items: center;
  gap: 4px;
  padding: 4px 6px;
  border-radius: 4px;
  margin-bottom: 3px;
  background: #f5f5f5;
  font-size: 12px;

  &.active {
    background: #fff7e6;
    border: 1px solid #ffa940;
  }

  .patrol-index {
    width: 18px;
    height: 18px;
    background: #00c864;
    color: white;
    border-radius: 50%;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 11px;
    flex-shrink: 0;
  }

  .patrol-coord {
    flex: 1;
    color: #555;
    font-size: 11px;
  }
}

.patrol-status {
  margin: 6px 0;
  text-align: center;
}
</style>
