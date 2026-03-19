<template>
  <div class="box">
    <!-- 左侧工具栏 -->
    <div class="box-left">
      <div class="controls">
        <input type="file" accept=".pgm" @change="selectFile" />
        <el-button size="small" @click="exportPGM">导出 PGM</el-button>
      </div>
      <div class="panel operation">
        <el-button size="small" @click="undo"
          >撤销(最多20步) (<u>Ctrl+Z</u>)</el-button
        >
        <!-- 模式切换 -->
        <div class="operation-model">
          <el-button
            size="small"
            :class="{ active: toolMode === 'brush' }"
            @click="toolMode = 'brush'"
          >
            笔刷模式
          </el-button>
          <el-button
            size="small"
            :class="{ active: toolMode === 'rect' }"
            @click="toolMode = 'rect'"
          >
            矩形模式
          </el-button>
        </div>
        <div class="model-props">
          <div class="brush" v-if="toolMode === 'brush'">
            <label>笔刷大小 {{ brushRadius }}</label>
            <input type="range" v-model.number="brushRadius" min="1" max="50" />
          </div>
          <div class="rect" v-if="toolMode === 'rect'">
            <el-button
              size="small"
              @click="applyRect"
              :disabled="toolMode !== 'rect' || !awaitConfirm"
            >
              应用矩形
            </el-button>
          </div>
        </div>
      </div>
      <div class="panel">
        <label>绘制类型</label>
        <select v-model.number="brushType">
          <option :value="0">自由区域 (255)</option>
          <option :value="1">禁行区域 (0)</option>
          <option :value="2">其他区域 (128)</option>
        </select>

        <div class="tips">{{ tips }}</div>
      </div>
    </div>

    <!-- Three.js 画布 -->
    <div
      ref="canvasBox"
      class="canvas-box"
      v-loading="mapLoading"
      element-loading-text="拼命加载中..."
      :element-loading-spinner="svg"
      element-loading-svg-view-box="-10, -10, 50, 50"
    ></div>
  </div>
</template>

<script setup>
import { ref, onMounted, onBeforeUnmount } from "vue";
import * as THREE from "three";
import { OrbitControls } from "three/examples/jsm/controls/OrbitControls.js";
import { ElMessage } from "element-plus";
import { parsePGM } from "@/sdk/map-utils/pgmUtils";

/* =====数据========= */
const canvasBox = ref();
const brushType = ref(0); // 0 255, 1 0, 2 128
const brushRadius = ref(6);
const tips = ref("请选择 PGM 文件");
const toolMode = ref("brush"); // brush | rect

/* =================Three============= */
let scene, camera, renderer, controls;
let mapW = 0,
  mapH = 0,
  scale = 0.05;
let mapTexture, mapImageData;
let groundMesh;

const raycaster = new THREE.Raycaster();
const mouse = new THREE.Vector2();
let drawStart = false,
  erase = false;

/* =========================================================
 *  笔刷提示圆
 * ========================================================= */
let brushHint;

/* =========================================================
 *  矩形工具
 * ========================================================= */
let rectPreview = null; // LineLoop
let rectStart = null; // 起点 {x,y} 像素坐标
let rectEnd = null; // 终点 {x,y} 像素坐标
const awaitConfirm = ref(false); // true：旧框已固定，等待单击确认

/* =========================================================
 *  撤销系统
 * ========================================================= */
const MAX_HIST = 20;
const history = [];
let histPtr = -1;
let ignoreHist = false;

const BRUSH_COLORS = [
  [255, 255, 255, 255],
  [0, 0, 0, 255],
  [128, 128, 128, 255],
];

function initThree() {
  const asp = canvasBox.value.clientWidth / canvasBox.value.clientHeight;
  camera = new THREE.PerspectiveCamera(45, asp, 0.1, 1000);
  camera.position.set(0, 50, 0);

  renderer = new THREE.WebGLRenderer({ antialias: true });
  renderer.setSize(canvasBox.value.clientWidth, canvasBox.value.clientHeight);
  canvasBox.value.appendChild(renderer.domElement);

  controls = new OrbitControls(camera, renderer.domElement);
  controls.enableRotate = false;
  controls.enableDamping = true;

  scene = new THREE.Scene();
  scene.background = new THREE.Color(0xf0f0f0);
  scene.add(new THREE.HemisphereLight(0xffffff, 0xffffff, 1.5));

  animate();
}
function animate() {
  requestAnimationFrame(animate);
  controls?.update();
  renderer?.render(scene, camera);
}

/* =========================================================
 *  笔刷提示圆
 * ========================================================= */
function makeBrushSprite() {
  const diam = 256;
  const canvas = document.createElement("canvas");
  canvas.width = canvas.height = diam;
  const ctx = canvas.getContext("2d");
  ctx.beginPath();
  ctx.arc(diam / 2, diam / 2, diam / 2 - 2, 0, Math.PI * 2);
  ctx.strokeStyle = "#009966";
  ctx.lineWidth = 3;
  ctx.stroke();
  const tex = new THREE.CanvasTexture(canvas);
  const mat = new THREE.SpriteMaterial({
    map: tex,
    depthTest: false,
    transparent: true,
  });
  brushHint = new THREE.Sprite(mat);
  brushHint.visible = false;
  scene.add(brushHint);
}

/* =========================================================
 *  建地面 + 纹理
 * ========================================================= */
async function buildGround(pgm) {
  return new Promise((resolve) => {
    try {
      const old = scene.getObjectByName("ground");
      if (old) scene.remove(old);
      history.length = 0;
      histPtr = -1;

      mapW = pgm.width;
      mapH = pgm.height;

      const canvas = document.createElement("canvas");
      canvas.width = mapW;
      canvas.height = mapH;
      const ctx = canvas.getContext("2d");
      mapImageData = ctx.createImageData(mapW, mapH);
      for (let i = 0; i < pgm.data.length; i++) {
        const v = Math.round(pgm.data[i] * 255);
        const off = i * 4;
        mapImageData.data[off] =
          mapImageData.data[off + 1] =
          mapImageData.data[off + 2] =
            v;
        mapImageData.data[off + 3] = 255;
      }
      ctx.putImageData(mapImageData, 0, 0);
      mapTexture = new THREE.CanvasTexture(canvas);
      mapTexture.wrapS = mapTexture.wrapT = THREE.ClampToEdgeWrapping;

      const groundMat = new THREE.MeshBasicMaterial({
        map: mapTexture,
        side: THREE.DoubleSide,
      });
      const groundGeo = new THREE.PlaneGeometry(mapW * scale, mapH * scale);
      groundGeo.rotateX(-Math.PI / 2);
      groundMesh = new THREE.Mesh(groundGeo, groundMat);
      groundMesh.name = "ground";
      scene.add(groundMesh);

      const asp = canvasBox.value.clientWidth / canvasBox.value.clientHeight;
      const fovRad = (camera.fov * Math.PI) / 180;
      const targetH = Math.max((mapW * scale) / asp, mapH * scale);
      const dist = targetH / (2 * Math.tan(fovRad / 2));
      camera.position.set(0, dist, 0);
      camera.lookAt(0, 0, 0);
      camera.updateProjectionMatrix();

      pushHistory();
      tips.value = `地图尺寸： ${mapW}×${mapH} `;
    } catch (e) {
      ElMessage.error(e);
    } finally {
      resolve();
    }
  });
}

/* =========================================================
 *  历史系统
 * ========================================================= */
function pushHistory() {
  if (ignoreHist || !mapImageData) return;
  history.splice(histPtr + 1);
  history.push(new Uint8ClampedArray(mapImageData.data));
  if (history.length > MAX_HIST) history.shift();
  else histPtr++;
}
function undo() {
  if (histPtr <= 0) return;
  ignoreHist = true;
  histPtr--;
  const prev = history[histPtr];
  mapImageData.data.set(prev);
  const canvas = mapTexture.image;
  const ctx = canvas.getContext("2d");
  ctx.putImageData(mapImageData, 0, 0);
  mapTexture.needsUpdate = true;
  ignoreHist = false;
}
function onKey(e) {
  if (e.ctrlKey && e.key === "z") {
    e.preventDefault();
    undo();
  }
}

/* =========================================================
 *  笔刷绘制
 * ========================================================= */
function editAtCursor(evt) {
  if (!mapImageData) return;
  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((evt.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((evt.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);
  const hit = raycaster.intersectObject(groundMesh);
  if (!hit.length) return;

  const p = hit[0].point;
  const u = p.x / (mapW * scale) + 0.5;
  const v = p.z / (mapH * scale) + 0.5;
  const px = Math.floor(u * mapW);
  const py = Math.floor(v * mapH);
  const r = brushRadius.value;
  const color = erase ? BRUSH_COLORS[0] : BRUSH_COLORS[brushType.value];

  for (let dy = -r; dy <= r; dy++) {
    for (let dx = -r; dx <= r; dx++) {
      if (dx * dx + dy * dy > r * r) continue;
      const nx = px + dx;
      const ny = py + dy;
      if (nx < 0 || nx >= mapW || ny < 0 || ny >= mapH) continue;
      mapImageData.data.set(color, (ny * mapW + nx) * 4);
    }
  }
  updateBrushHint(px, py, r);
  const canvas = mapTexture.image;
  const ctx = canvas.getContext("2d");
  ctx.putImageData(mapImageData, 0, 0);
  mapTexture.needsUpdate = true;
}

function updateBrushHint(px, py, r) {
  if (!brushHint) return;
  const u = px / mapW;
  const v = py / mapH;
  const worldX = (u - 0.5) * mapW * scale;
  const worldZ = (v - 0.5) * mapH * scale;
  const worldR = r * 2 * scale;
  brushHint.scale.set(worldR, worldR, 1);
  brushHint.position.set(worldX, 0.02, worldZ);
  brushHint.visible = true;
}
function hideBrushHint() {
  if (brushHint) brushHint.visible = false;
}

/* =========================================================
 *  鼠标事件（笔刷）
 * ========================================================= */
function bindEvents() {
  console.log("bind");
  const dom = renderer.domElement;
  dom.addEventListener("pointerdown", (e) => {
    if (!mapImageData || toolMode.value !== "brush") return;
    drawStart = true;
    erase = e.button === 2;
    editAtCursor(e);
  });
  dom.addEventListener("pointermove", (e) => {
    if (!mapImageData) return;
    if (toolMode.value === "brush") {
      if (drawStart) editAtCursor(e);
      else {
        const pt = pixelUnderMouse(e);
        if (pt) updateBrushHint(pt.x, pt.y, brushRadius.value);
        else hideBrushHint();
      }
    }
  });
  dom.addEventListener("pointerup", () => {
    if (toolMode.value !== "brush") return;
    drawStart = false;
    hideBrushHint();
    pushHistory();
  });
  dom.addEventListener("pointerleave", () => {
    if (toolMode.value !== "brush") return;
    drawStart = false;
    hideBrushHint();
  });
  dom.addEventListener("contextmenu", (e) => e.preventDefault());
}

/* =========================================================
 *  矩形工具函数
 * ========================================================= */
function pixelUnderMouse(e) {
  if (!mapImageData) return null;
  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);
  const hit = raycaster.intersectObject(groundMesh);
  if (!hit.length) return null;
  const p = hit[0].point;
  const u = p.x / (mapW * scale) + 0.5;
  const v = p.z / (mapH * scale) + 0.5;
  return { x: Math.floor(u * mapW), y: Math.floor(v * mapH) };
}

function updateRectPreview() {
  if (!rectEnd || toolMode.value !== "rect") {
    if (rectPreview) rectPreview.visible = false;
    return;
  }
  if (!rectPreview) {
    const geo = new THREE.BufferGeometry();
    const mat = new THREE.LineBasicMaterial({
      color: 0x009966,
      depthTest: false,
    });
    rectPreview = new THREE.LineLoop(geo, mat);
    scene.add(rectPreview);
  }
  const [x1, y1] = [rectStart.x, rectStart.y];
  const [x2, y2] = [rectEnd.x, rectEnd.y];
  const minX = Math.min(x1, x2);
  const maxX = Math.max(x1, x2);
  const minY = Math.min(y1, y2);
  const maxY = Math.max(y1, y2);
  const pts = [
    [minX, 0, minY],
    [maxX, 0, minY],
    [maxX, 0, maxY],
    [minX, 0, maxY],
  ].map(
    ([x, , z]) =>
      new THREE.Vector3(
        (x / mapW - 0.5) * mapW * scale,
        0.02,
        (z / mapH - 0.5) * mapH * scale
      )
  );
  rectPreview.geometry.setFromPoints(pts);
  rectPreview.visible = true;
}

function bindRectEvents() {
  const dom = renderer.domElement;
  dom.addEventListener("pointerdown", (e) => {
    if (toolMode.value !== "rect" || e.button !== 0) return;
    const pt = pixelUnderMouse(e);
    if (!pt) return;

    // 如果已有旧框在等待确认，先应用它
    if (awaitConfirm.value) {
      applyRect();
    }

    // 开始新框
    rectStart = pt;
    rectEnd = null;
    awaitConfirm.value = false;
    hideBrushHint();
  });

  dom.addEventListener("pointermove", (e) => {
    if (toolMode.value !== "rect") return;
    if (!rectStart || awaitConfirm.value) return;
    const pt = pixelUnderMouse(e);
    if (!pt) return;
    rectEnd = pt;
    updateRectPreview();
  });

  dom.addEventListener("pointerup", (e) => {
    if (toolMode.value !== "rect" || e.button !== 0) return;
    if (!rectEnd) return;
    awaitConfirm.value = true; // 仅标记“等待确认”
  });
}

function applyRect() {
  if (!rectEnd || !rectStart) return;
  const [x1, y1] = [rectStart.x, rectStart.y];
  const [x2, y2] = [rectEnd.x, rectEnd.y];
  const minX = Math.min(x1, x2);
  const maxX = Math.max(x1, x2);
  const minY = Math.min(y1, y2);
  const maxY = Math.max(y1, y2);
  const color = BRUSH_COLORS[brushType.value];
  for (let y = minY; y <= maxY; y++) {
    for (let x = minX; x <= maxX; x++) {
      if (x < 0 || x >= mapW || y < 0 || y >= mapH) continue;
      mapImageData.data.set(color, (y * mapW + x) * 4);
    }
  }
  const canvas = mapTexture.image;
  const ctx = canvas.getContext("2d");
  ctx.putImageData(mapImageData, 0, 0);
  mapTexture.needsUpdate = true;

  // 清空状态
  rectStart = rectEnd = null;
  awaitConfirm.value = false;
  if (rectPreview) rectPreview.visible = false;
  pushHistory();
}

/* =========================================================
 *  导出
 * ========================================================= */
function exportPGM() {
  if (!mapImageData) return;
  const buf = new Uint8Array(mapW * mapH);
  for (let i = 0; i < buf.length; i++) buf[i] = mapImageData.data[i * 4];
  const header = `P5\n${mapW} ${mapH}\n255\n`;
  const blob = new Blob([header, buf], { type: "application/octet-stream" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = "edited_map.pgm";
  a.click();
  URL.revokeObjectURL(url);
}

/* =========================================================
 *  文件选择
 * ========================================================= */
async function selectFile(e) {
  const file = e.target.files[0];
  if (!file) return;
  mapLoading.value = true;
  const buffer = await file.arrayBuffer();
  const pgm = await parsePGM(buffer);
  await buildGround(pgm);
  mapLoading.value = false;
}

const mapLoading = ref(false);

onMounted(async () => {
  initThree();

  ro = new ResizeObserver(handleResize);
  ro.observe(canvasBox.value);
  makeBrushSprite();
  bindEvents();
  bindRectEvents();
  window.addEventListener("keydown", onKey);
});
onBeforeUnmount(() => {
  window.removeEventListener("keydown", onKey);
  ro?.disconnect();
  if (rafId) cancelAnimationFrame(rafId);
});

let ro = null;
let rafId = null;

function handleResize() {
  // 取消上一帧未执行的任务
  if (rafId) cancelAnimationFrame(rafId);

  rafId = requestAnimationFrame(() => {
    const box = canvasBox.value;
    if (!box) return;
    const w = box.clientWidth;
    const h = box.clientHeight;
    if (camera.aspect === w / h) return; // 没变直接跳过

    camera.aspect = w / h;
    camera.updateProjectionMatrix();
    renderer.setSize(w, h);
    renderer.setPixelRatio(Math.min(devicePixelRatio, 2));
  });
}
</script>

<style scoped lang="less">
.box {
  width: 100%;
  min-width: 0;
  height: 100%;
  display: flex;
  flex-direction: row;
  .box-left {
    width: 12rem;
    display: flex;
    flex-direction: column;
    padding: 0.5rem;
    background: #f5f5f5;
    .controls {
      display: flex;
      flex-direction: column;
      gap: 10px;
    }
    .panel {
      margin-top: 0.5rem;
      padding: 0.5rem;
      background: #fff;
      border-radius: 4px;
      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);
      display: flex;
      flex-direction: column;
      gap: 10px;
      &.project {
        .content-item {
          display: flex;
          flex-direction: column;
          gap: 4px;
          .item-value {
            font-size: 0.8rem;
            font-weight: lighter;
          }
        }
      }
      &.operation {
        .operation-model {
          display: flex;
          flex-direction: row;
          gap: 4px;
        }
        .model-props {
          .brush {
            display: flex;
            flex-direction: column;
            gap: 10px;
          }
        }
      }
    }
  }
  .canvas-box {
    flex: 1;
    min-width: 0;
    height: 100%;
    position: relative;
  }
}

.tips {
  font-size: 12px;
  color: #666;
}
label {
  font-size: 14px;
  margin-top: 4px;
}
button,
select,
input[type="range"] {
  width: 100%;
}
button.active {
  background: #009966;
  color: #fff;
}
</style>
