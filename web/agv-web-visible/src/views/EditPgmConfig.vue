<template>
  <div class="box">
    <div class="box-left">
      <div class="box-left-content">
        <div class="panel controls">
          <div class="line">
            <input
              ref="pgmMapInput"
              type="file"
              accept=".pgm"
              style="display: none"
              @change="selectFile"
            />
            <el-button @click="importPgmMap">加载地图</el-button>
          </div>
          <div class="line">
            <input
              ref="jsonInput"
              type="file"
              accept=".json"
              style="display: none"
              @change="loadJSON"
            />
            <el-button @click="loadConfig">加载配置</el-button>
            <el-button @click="downloadJSON">导出配置</el-button>
          </div>
        </div>
        <!-- 左侧工具栏 -->
        <div class="panel elements">
          <h4>添加元素</h4>
          <hr style="margin: 8px 0; border: none; border-top: 1px solid #ccc" />
          <div class="elements">
            <div
              class="element-item"
              v-for="(value, key) in pointTypes"
              :key="key"
              :class="{ active: drawMode === value.type }"
              @click="setDrawMode(value.type)"
            >
              <div class="image-wrapper">
                <img
                  class="image_2"
                  referrerpolicy="no-referrer"
                  :src="value.src"
                />
              </div>
              <div class="element-text">{{ value.name }}</div>
            </div>
            <div
              class="element-item"
              v-for="(value, key) in modelTypes"
              :key="key"
              :class="{ active: drawMode === value.type }"
              @click="setDrawMode(value.type)"
            >
              <div class="image-wrapper">
                <img
                  class="image_2"
                  referrerpolicy="no-referrer"
                  :src="value.src"
                />
              </div>
              <span class="element-text">{{ value.name }}</span>
            </div>
          </div>
        </div>
      </div>
    </div>
    <div ref="canvasBox" class="canvas-box">
      <!-- 图例 HUD -->
      <div class="legend-hud">
        <!-- 区域图例 -->
        <div class="row" v-for="(item, index) in modelTypes" :key="index">
          <span
            class="box"
            :style="{ background: getColor(item.color) }"
          ></span>
          {{ item.name }}
        </div>
        <!-- 点位图例 -->
        <div
          class="row"
          v-for="(item, index) in pointTypes"
          :key="'point' + index"
        >
          <span
            class="box"
            :style="{ background: getColor(item.color) }"
          ></span>
          {{ item.name }}
        </div>
      </div>
    </div>

    <!-- 右侧属性面板 -->
    <div class="box-right">
      <div class="panel props">
        <h4 v-if="selected">{{ modelTypes[selected.type].name }}</h4>
        <h4 v-else-if="selectedPoint">
          {{ pointTypes[selectedPoint.type].name }}
        </h4>
        <h4 v-else>请点选或新建元素</h4>
        <hr style="margin: 8px 0; border: none; border-top: 1px solid #ccc" />

        <!-- 矩形属性 -->
        <div v-if="selected">
          <el-form :model="selected" label-width="50px" size="default">
            <el-form-item label="名称">
              <el-input v-model="selected.name" placeholder="请输入元素名称" />
            </el-form-item>
            <el-form-item label="X(m)">
              <el-input-number
                v-model="selected.x"
                controls-position="right"
                @change="syncMesh"
                :min="-9999"
                :max="9999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="Z(m)">
              <el-input-number
                v-model="selected.z"
                controls-position="right"
                @change="syncMesh"
                :min="-9999"
                :max="9999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="长(m)">
              <el-input-number
                v-model="selected.width"
                controls-position="right"
                @change="syncMesh"
                :min="-999"
                :max="999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="宽(m)">
              <el-input-number
                v-model="selected.height"
                controls-position="right"
                @change="syncMesh"
                :min="-999"
                :max="999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="高(m)">
              <el-input-number
                v-model="selected.depth"
                controls-position="right"
                @change="syncMesh"
                :min="-999"
                :max="999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              >
                <template #suffix>
                  <span>msdsdfdf</span>
                </template>
              </el-input-number>
            </el-form-item>
            <el-form-item label="放大">
              <el-input-number
                v-model="selected.size"
                controls-position="right"
                @change="syncMesh"
                :min="0.1"
                :max="5"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              >
                <template #suffix>
                  <span>msdsdfdf</span>
                </template>
              </el-input-number>
            </el-form-item>
          </el-form>
          <el-button type="danger" @click="delSelected">删除</el-button>
        </div>

        <!-- 点位属性 -->
        <div v-else-if="selectedPoint">
          <el-form :model="selectedPoint" label-width="50px" size="default">
            <el-form-item label="名称">
              <el-input
                v-model="selectedPoint.name"
                placeholder="请输入元素名称"
              />
            </el-form-item>
            <el-form-item label="X(m)">
              <el-input-number
                v-model="selectedPoint.x"
                controls-position="right"
                @change="syncMesh"
                :min="-9999"
                :max="9999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              />
            </el-form-item>
            <el-form-item label="Z(m)">
              <el-input-number
                v-model="selectedPoint.z"
                controls-position="right"
                @change="syncMesh"
                :min="-9999"
                :max="9999"
                :precision="2"
                :step="0.1"
                style="width: 100%"
              />
            </el-form-item>
          </el-form>
          <el-button type="danger" @click="delSelectedPoint">删除</el-button>
        </div>

        <div v-else></div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, onMounted, reactive, onBeforeUnmount } from "vue";
import * as THREE from "three";
import { OrbitControls } from "three/examples/jsm/controls/OrbitControls.js";
import { ElMessage } from "element-plus";
import { parsePGM } from "@/sdk/map-utils/pgmUtils";

/* ---------- 基础变量 ---------- */
const canvasBox = ref();
let scene, camera, renderer, controls;
let scale = 0.05;
const editObjects = reactive({
  shelf: [], //货架
  //wall: [], //墙体
  waiting: [], //停靠区
  point: [], //点位
  label: [], //标签
});
const raycaster = new THREE.Raycaster();
const mouse = new THREE.Vector2();

/* ---------- 绘制模式 ---------- */
const drawMode = ref(""); // '' | 'shelf' | 'wall' | 'waiting' | 'start' | 'end' | 'waypoint'

const modelTypes = {
  shelf: {
    name: "货架",
    type: "shelf",
    color: 0xff5555,
    layers: 1,
    src: "/images/element/shelf.png",
  },
  /*wall: {
    name: "墙",
    type: "wall",
    color: 0x5555ff,
  },*/
  waiting: {
    name: "停靠区",
    type: "waiting",
    color: 0x55ff55,
    src: "/images/element/parking.png",
  },
};

const pointTypes = {
  point: {
    name: "点位",
    type: "point",
    color: 0x00ffff,
    src: "/images/element/LOCATION.png",
  },
  label: {
    name: "标签",
    type: "label",
    color: 0xff00ff,
    src: "/images/element/TEXT.png",
  },
};

function getColor(color) {
  return "#" + color.toString(16).padStart(6, "0");
}

function setDrawMode(target) {
  drawMode.value = drawMode.value === target ? "" : target;
  selected.value = null;
  selectedPoint.value = null;
  clearHighLight();
}

/* ---------- 选中项（响应式） ---------- */
const selected = ref(null);
const selectedPoint = ref(null);

function clearHighLight() {
  editObjects.shelf.forEach((r) => (r.border.visible = false));
  //editObjects.wall.forEach((r) => (r.border.visible = false));
  editObjects.waiting.forEach((r) => (r.border.visible = false));
  editObjects.point.forEach((p) => {
    p.mesh.scale.set(1, 1, 1);
  });
  editObjects.label.forEach((p) => {
    p.mesh.scale.set(1, 1, 1);
  });
}

function highLight(r) {
  clearHighLight();
  r.border.visible = true;
  selected.value = r;
  selectedPoint.value = null;
  drawDistLinesPGM(r.x, r.z);
}

function selectPoint(p) {
  clearHighLight();
  p.mesh.scale.set(1.5, 1.5, 1.5);
  selectedPoint.value = p;
  selected.value = null;
  drawDistLinesPGM(p.x, p.z);
}

/* ---------- 初始化 Three ---------- */
function initThree() {
  scene = new THREE.Scene();
  scene.background = new THREE.Color(0xf0f0f0);
  const asp = canvasBox.value.clientWidth / canvasBox.value.clientHeight;

  camera = new THREE.PerspectiveCamera(45, asp, 0.1, 1000);
  camera.position.set(0, 50, 0);

  renderer = new THREE.WebGLRenderer({ antialias: true });
  renderer.setSize(canvasBox.value.clientWidth, canvasBox.value.clientHeight);
  canvasBox.value.appendChild(renderer.domElement);

  controls = new OrbitControls(camera, renderer.domElement);
  controls.enableRotate = false;
  controls.enableDamping = true;
  controls.minDistance = 10;
  controls.maxDistance = 300;

  scene.add(new THREE.HemisphereLight(0xffffff, 0xffffff, 1.5));
  addAxesHelper();
  scene.add(distArrows);
  animate();
}

function animate() {
  requestAnimationFrame(animate);
  controls?.update();
  renderer?.render(scene, camera);
}

function addAxesHelper() {
  let yHeight = 0.1;
  // 1. 箭头部分
  const axes = new THREE.AxesHelper(5); // 5 单位长度
  axes.position.y = yHeight;
  scene.add(axes);
  // 3. 把标签放到箭头顶端
  const labelX = makeAxisLabel("X", "#ff0000");
  const labelZ = makeAxisLabel("Z", "#0000ff");
  labelX.position.set(5.2, yHeight, 0);
  labelZ.position.set(0, yHeight, 5.2);
  scene.add(labelX, labelZ);
}

// 2. 文字标签部分
function makeAxisLabel(text, color) {
  const canvas = document.createElement("canvas");
  const ctx = canvas.getContext("2d");
  canvas.width = 64;
  canvas.height = 64;
  ctx.fillStyle = color;
  ctx.font = "bold 48px Arial";
  ctx.textAlign = "center";
  ctx.textBaseline = "middle";
  ctx.fillText(text, 32, 32);

  const texture = new THREE.CanvasTexture(canvas);
  const mat = new THREE.SpriteMaterial({ map: texture, depthTest: false });
  const sprite = new THREE.Sprite(mat);
  sprite.scale.set(1, 1, 1); // 可调大小
  return sprite;
}

/* ---------- PGM 解析 ---------- */
let pgmData = null; // 0=黑色(禁行) 1=白色(通行)
let pxW = 0,
  pxH = 0; // 像素宽高
let worldW = 0,
  worldH = 0; // 物理宽高（米）

/* 世界坐标 → 像素坐标 */
function world2px(x, z) {
  const u = Math.floor(((x + worldW / 2) / worldW) * pxW);
  const v = Math.floor(((z + worldH / 2) / worldH) * pxH); // 注意Z反向
  return {
    u: Math.max(0, Math.min(pxW - 1, u)),
    v: Math.max(0, Math.min(pxH - 1, v)),
  };
}

const distArrows = new THREE.Group();
distArrows.name = "distArrows";

function drawDistLinesPGM(x, z) {
  clearArrows();

  const origin = new THREE.Vector3(x, 0.1, z);
  const dirs = [
    { name: "top", dx: 0, dz: -1 },
    { name: "bottom", dx: 0, dz: 1 },
    { name: "left", dx: -1, dz: 0 },
    { name: "right", dx: 1, dz: 0 },
  ];

  dirs.forEach((d) => {
    const { hit, dist, hitWorld } = scanDistWorld(x, z, d.dx, d.dz);
    const dirVec = new THREE.Vector3(d.dx, 0, d.dz).normalize();
    const arrow = new THREE.ArrowHelper(
      dirVec,
      origin,
      dist,
      hit ? 0x3399ff : 0x888888,
      Math.min(dist * 0.2, 1),
      Math.min(dist * 0.15, 0.8)
    );
    arrow.name = "distArrow";
    distArrows.add(arrow);
    makeTextSprite(
      `${dist.toFixed(1)}m`,
      origin.clone().lerp(hitWorld, 0.5),
      hit ? "#ff0000" : "#000000"
    );
  });
}

/* 文字精灵 */
function makeTextSprite(txt, pos, color = "#000000") {
  const canvas = document.createElement("canvas");
  const ctx = canvas.getContext("2d");
  canvas.width = 240;
  canvas.height = 80;
  ctx.fillStyle = color;
  ctx.font = "bold 60px Arial";
  ctx.textAlign = "center";
  ctx.textBaseline = "middle";
  ctx.fillText(txt, 120, 40);
  const tex = new THREE.CanvasTexture(canvas);
  const mat = new THREE.SpriteMaterial({ map: tex, depthTest: false });
  const sp = new THREE.Sprite(mat);
  sp.position.copy(pos);
  sp.scale.set(6, 2, 1);
  distArrows.add(sp);
}

function scanDistWorld(x, z, dx, dz, maxPixels = 1024) {
  const { u: startU, v: startV } = world2px(x, z);

  // ✅ 修正：上下方向（dz）反向，匹配世界坐标系
  const stepDx = dx;
  const stepDz = dz; // ← 关键：反向 dz

  for (let i = 1; i <= maxPixels; i++) {
    const u = startU + stepDx * i;
    const v = startV + stepDz * i;

    if (u < 0 || u >= pxW || v < 0 || v >= pxH) {
      const wx = x + dx * i * scale;
      const wz = z + dz * i * scale;
      return {
        hit: false,
        dist: i * scale,
        hitWorld: new THREE.Vector3(wx, 0.1, wz),
      };
    }

    if (pgmData[v * pxW + u] === 0) {
      const safeI = Math.max(i - 1, 0);
      const wx = x + dx * safeI * scale;
      const wz = z + dz * safeI * scale;
      return {
        hit: true,
        dist: safeI * scale,
        hitWorld: new THREE.Vector3(wx, 0.1, wz),
      };
    }
  }

  return {
    hit: false,
    dist: maxPixels * scale,
    hitWorld: new THREE.Vector3(
      x + dx * maxPixels * scale,
      0.1,
      z + dz * maxPixels * scale
    ),
  };
}

function clearArrows() {
  distArrows.clear();
}

/**
 * 构建地图
 * @param width
 * @param height
 * @param data
 */
const buildGround = ({ width, height, data }) => {
  const canvas = document.createElement("canvas");
  canvas.width = width;
  canvas.height = height;
  const ctx = canvas.getContext("2d");
  const img = ctx.createImageData(width, height);
  for (let i = 0; i < data.length; i++) {
    const v = Math.round(data[i] * 255);
    img.data[i * 4] = img.data[i * 4 + 1] = img.data[i * 4 + 2] = v;
    img.data[i * 4 + 3] = 255;
  }
  ctx.putImageData(img, 0, 0);
  const url = canvas.toDataURL("image/png");

  const old = scene.getObjectByName("ground");
  if (old) scene.remove(old);
  const group = new THREE.Group();
  group.name = "ground";

  const loader = new THREE.TextureLoader();
  const tex = loader.load(url);
  tex.wrapS = tex.wrapT = THREE.ClampToEdgeWrapping;
  const groundMat = new THREE.MeshBasicMaterial({
    map: tex,
    side: THREE.DoubleSide,
  });
  const groundGeo = new THREE.PlaneGeometry(width * scale, height * scale);
  groundGeo.rotateX(-Math.PI / 2);
  const ground = new THREE.Mesh(groundGeo, groundMat);
  group.add(ground);
  scene.add(group);

  /* 2. 计算相机位置 */
  const aspect = canvasBox.value.clientWidth / canvasBox.value.clientHeight;
  const fovRad = (camera.fov * Math.PI) / 180; // 垂直视角
  const mapWR = width * scale; // 地图宽（米）
  const mapHR = height * scale; // 地图高（米）
  const targetH = Math.max(mapWR / aspect, mapHR); // 要覆盖的“视锥高度”
  const distance = targetH / (2 * Math.tan(fovRad / 2)); // 相机离地面的距离

  // 3. 把相机放到正上方，看地图中心
  camera.position.set(0, distance, 0);
  camera.lookAt(0, 0, 0);
  camera.updateProjectionMatrix();
};

/* ---------- 矩形绘制 ---------- */
let drawStart = null,
  drawing = false,
  tempRect = null;

/* ---------- 新增区域绘制 ---------- */
function makeRect(type, { id, x, z, w, h, d, s }) {
  const geo = new THREE.PlaneGeometry(w, h);
  const mat = new THREE.MeshStandardMaterial({
    color: modelTypes[type].color,
    transparent: true,
    opacity: 0.7,
    side: THREE.DoubleSide,
  });
  const mesh = new THREE.Mesh(geo, mat);
  mesh.rotation.x = -Math.PI / 2;
  mesh.position.set(x, 0.05, z);
  mesh.name = "rect";

  const edge = new THREE.EdgesGeometry(geo);
  const border = new THREE.LineSegments(
    edge,
    new THREE.LineBasicMaterial({ color: 0xffff00, linewidth: 2 })
  );
  border.rotation.x = -Math.PI / 2;
  border.position.copy(mesh.position);
  border.visible = false;

  scene.add(mesh);
  scene.add(border);
  drawDistLinesPGM(x, z);

  const rect = {
    //id: editObjects[type].length,
    id: id,
    type,
    x,
    z,
    width: w,
    height: h,
    depth: d,
    size: s,
    mesh,
    border,
    name: `${modelTypes[type].name}${
      editObjects[type].filter((r) => r.type === type).length + 1
    }`,
  };
  editObjects[type].push(rect);
  return rect;
}

/* ---------- 新增点位绘制 ---------- */
function makePoint(type, { id, x, z }) {
  const geometry = new THREE.SphereGeometry(0.3, 16, 16);
  const material = new THREE.MeshStandardMaterial({
    color: pointTypes[type].color,
    emissive: pointTypes[type].color,
    emissiveIntensity: 0.5,
  });
  const mesh = new THREE.Mesh(geometry, material);
  mesh.position.set(x, 0.3, z);
  mesh.name = "point";
  scene.add(mesh);

  drawDistLinesPGM(x, z);

  const point = {
    id: id,
    type,
    x,
    z,
    mesh,
    name: `${pointTypes[type].name}${
      editObjects[type].filter((p) => p.type === type).length + 1
    }`,
  };
  editObjects[type].push(point);
  return point;
}

/* ---------- 鼠标绘制事件 ---------- */
function onMouseDown(e) {
  if (!drawMode.value) return;

  // 检查是否为点位类型
  if (["point", "label"].includes(drawMode.value)) {
    const rect = renderer.domElement.getBoundingClientRect();
    mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
    mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
    raycaster.setFromCamera(mouse, camera);
    const intersects = raycaster.intersectObject(
      scene.getObjectByName("ground")
    );
    if (!intersects.length) return;

    const point = intersects[0].point;
    const p = makePoint(drawMode.value, point);
    selectPoint(p);
    return;
  }

  // 原有矩形绘制逻辑
  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);
  const intersects = raycaster.intersectObject(scene.getObjectByName("ground"));
  if (!intersects.length) return;
  const point = intersects[0].point;
  drawStart = point.clone();
  drawing = true;
  if (tempRect) scene.remove(tempRect);
  const geo = new THREE.PlaneGeometry(0.1, 0.1);
  const mat = new THREE.MeshStandardMaterial({
    color: modelTypes[drawMode.value].color,
    transparent: true,
    opacity: 0.5,
    side: THREE.DoubleSide,
  });
  tempRect = new THREE.Mesh(geo, mat);
  tempRect.rotation.x = -Math.PI / 2;
  tempRect.position.copy(point);
  scene.add(tempRect);
}

function onMouseMove(e) {
  if (!drawing) return;
  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);
  const intersects = raycaster.intersectObject(scene.getObjectByName("ground"));
  if (!intersects.length) return;
  const point = intersects[0].point;
  const dx = Math.abs(point.x - drawStart.x);
  const dz = Math.abs(point.z - drawStart.z);
  tempRect.geometry.dispose();
  tempRect.geometry = new THREE.PlaneGeometry(dx || 0.1, dz || 0.1);
  tempRect.position.set(
    (drawStart.x + point.x) / 2,
    0.05,
    (drawStart.z + point.z) / 2
  );
}

function onMouseUp(e) {
  if (!drawing) return;
  drawing = false;
  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);
  const intersects = raycaster.intersectObject(scene.getObjectByName("ground"));
  if (!intersects.length) return;
  const point = intersects[0].point;
  const dx = Math.abs(point.x - drawStart.x);
  const dz = Math.abs(point.z - drawStart.z);
  if (dx < 0.05 || dz < 0.05) {
    scene.remove(tempRect);
    tempRect = null;
    return;
  }
  const cx = (drawStart.x + point.x) / 2;
  const cz = (drawStart.z + point.z) / 2;
  const qy = {
    x: cx,
    z: cz,
    w: dx,
    h: dz,
    d: 0.1,
    s: 1,
  };
  const r = makeRect(drawMode.value, qy);
  scene.remove(tempRect);
  tempRect = null;
  highLight(r);
}

/* ---------- 选中/拖拽 ---------- */
let dragged = null;
const dragPlane = new THREE.Plane(new THREE.Vector3(0, 1, 0), 0);
const dragOffset = new THREE.Vector3();

function onPointerDown(e) {
  if (drawing || drawMode.value) return;

  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);

  const points = [...editObjects.point, ...editObjects.label];
  // 先检查点位
  const pointIntersects = raycaster.intersectObjects(points.map((p) => p.mesh));
  if (pointIntersects.length) {
    const mesh = pointIntersects[0].object;
    const p = points.find((x) => x.mesh === mesh);
    if (p) {
      controls.enabled = false;
      dragged = p;
      selectPoint(p);
      const point = pointIntersects[0].point;
      dragOffset.subVectors(p.mesh.position, point);
      return;
    }
  }

  const rects = [...editObjects.shelf, ...editObjects.waiting];
  // 再检查矩形
  const intersects = raycaster.intersectObjects(rects.map((r) => r.mesh));
  if (!intersects.length) return;
  const mesh = intersects[0].object;
  const r = rects.find((x) => x.mesh === mesh);
  if (!r) return;
  controls.enabled = false;
  dragged = r;
  highLight(r);
  const point = intersects[0].point;
  dragOffset.subVectors(r.mesh.position, point);
}

function onPointerMove(e) {
  if (!dragged) return;
  const rect = renderer.domElement.getBoundingClientRect();
  mouse.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  mouse.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
  raycaster.setFromCamera(mouse, camera);
  const intersects = new THREE.Vector3();
  raycaster.ray.intersectPlane(dragPlane, intersects);
  const np = intersects.add(dragOffset);

  if (dragged.type === "point" || dragged.type === "label") {
    // 点位
    dragged.x = np.x;
    dragged.z = np.z;
    dragged.mesh.position.set(np.x, dragged.mesh.position.y, np.z);
  } else {
    // 矩形
    dragged.x = np.x;
    dragged.z = np.z;
    dragged.mesh.position.set(np.x, dragged.mesh.position.y, np.z);
    dragged.border.position.copy(dragged.mesh.position);
  }
  drawDistLinesPGM(np.x, np.z);
}

function onPointerUp() {
  controls.enabled = true;
  dragged = null;
}

/* ---------- 手动修改属性 → 实时更新 ---------- */
function syncMesh() {
  if (!selected.value) return;
  const r = selected.value;
  // 位置
  r.mesh.position.x = r.x;
  r.mesh.position.z = r.z;
  r.border.position.copy(r.mesh.position);
  // 尺寸
  r.mesh.geometry.dispose();
  r.mesh.geometry = new THREE.PlaneGeometry(r.width, r.height);
  r.border.geometry.dispose();
  r.border.geometry = new THREE.EdgesGeometry(r.mesh.geometry);

  drawDistLinesPGM(r.x, r.z);
}

function delSelected() {
  if (!selected.value) return;

  clearArrows();

  const r = selected.value;
  const type = r.type; // 'shelf' | 'wall' | 'waiting'

  console.log("要删除的 mesh", r.mesh);
  console.log("场景中是否包含", scene.children.includes(r.mesh));
  const before = scene.children.filter((c) => c.name === "rect").length;
  console.log("删除前 rect 数量", before);

  // ✅ 精准找到场景里真正渲染的 mesh 和 border
  const meshInScene = scene.children.find((c) => c.uuid === r.mesh.uuid);
  const borderInScene = scene.children.find((c) => c.uuid === r.border.uuid);

  if (meshInScene) {
    scene.remove(meshInScene);
    meshInScene.geometry.dispose();
    meshInScene.material.dispose();
  }
  if (borderInScene) {
    scene.remove(borderInScene);
    borderInScene.geometry.dispose();
    borderInScene.material.dispose();
  }
  console.log(
    "剩余rect",
    scene.children.filter((c) => c.name === "rect").length
  );

  // ✅ 从响应式数组中删除
  const index = editObjects[type].findIndex(
    (x) => x.id === r.id || x.name === r.name
  );

  if (index !== -1) {
    editObjects[type].splice(index, 1);
  }

  selected.value = null;
}

function delSelectedPoint() {
  if (!selectedPoint.value) return;

  clearArrows();

  const p = selectedPoint.value;
  const type = p.type; // 'point' | 'label'

  // ✅ 精准找到场景里真正渲染的 mesh 和 border
  const meshInScene = scene.children.find((c) => c.uuid === p.mesh.uuid);

  if (meshInScene) {
    scene.remove(meshInScene);
    meshInScene.geometry.dispose();
    meshInScene.material.dispose();
  }

  // ✅ 从响应式数组中删除
  const index = editObjects[type].findIndex(
    (x) => x.id === p.id || x.name === p.name
  );

  if (index !== -1) {
    editObjects[type].splice(index, 1);
  }

  selectedPoint.value = null;
}

/* 把 JSON 文件读成对象 */
function readJSONFile(file) {
  return new Promise((resolve, reject) => {
    const reader = new FileReader();
    reader.onload = (e) => {
      try {
        resolve(JSON.parse(e.target.result));
      } catch (err) {
        reject(new Error("JSON 解析失败：" + err.message));
      }
    };
    reader.onerror = () => reject(new Error("文件读取失败"));
    reader.readAsText(file);
  });
}

/* 清空当前场景所有可编辑实体（不删地图） */
function clearScene() {
  // 1. 从场景中彻底删除所有可编辑对象
  const toRemove = [];
  scene.traverse((child) => {
    if (child.name === "rect" || child.name === "point") {
      toRemove.push(child);
    }
  });
  toRemove.forEach((obj) => {
    obj.parent?.remove(obj);
    obj.geometry?.dispose();
    obj.material?.dispose();
  });

  // 2. 清空数据数组
  ["shelf", "waiting", "point", "label"].forEach((key) => {
    editObjects[key] = [];
  });

  // 3. 清空选中
  selected.value = null;
  selectedPoint.value = null;
}

const jsonInput = ref(null);
function loadConfig() {
  jsonInput.value.click(); // 自动弹出文件选择框
}

/* 选择 .json 文件后回调 */
async function loadJSON(e) {
  const file = e.target.files?.[0];
  if (!file) return;
  const cfg = await readJSONFile(file);
  await loadSceneConfig(cfg);
  e.target.value = ""; // 允许重复加载同一文件
}

async function loadSceneConfig(cfg) {
  return new Promise((resolve) => {
    try {
      clearScene();

      // 1. 重建点位
      cfg.points?.forEach(
        (p) => (makePoint("point", p).name = p.name || `点位${p.id}`)
      );

      // 2. 重建标签
      cfg.labels?.forEach(
        (l) => (makePoint("label", l).name = l.name || `标签${l.id}`)
      );

      // 3. 重建货架（含层数）
      cfg.shelves?.forEach((s) => {
        const r = makeRect("shelf", {
          id: s.id,
          x: s.x,
          z: s.z,
          w: s.width,
          h: s.height,
          d: s.depth,
          s: s.size,
        });
        r.name = s.name || `货架${s.id}`;
        r.layers = s.size || 2;
      });

      // 4. 重建停靠区
      cfg.waitingAreas?.forEach((w) => {
        const r = makeRect("waiting", {
          id: w.id,
          x: w.x,
          z: w.z,
          w: w.width,
          h: w.height,
          d: w.depth,
          s: w.size,
        });
        r.name = w.name || `停靠区${w.id}`;
      });
    } catch (err) {
      console.log(err);
      ElMessage.error("加载失败：", err.message);
    } finally {
      resolve();
    }
  });
}

function exportJSON() {
  const toNum = (c) => (typeof c === "number" ? c : parseInt(c, 16));

  const points = [
    ...editObjects.point.map((p) => ({
      id: p.id,
      name: p.name,
      x: Number(p.x?.toFixed(2)),
      z: Number(p.z?.toFixed(2)),
      color: toNum(pointTypes.point.color),
    })),
  ];

  const labels = editObjects.label.map((p) => ({
    id: p.id,
    name: p.name,
    x: Number(p.x.toFixed(2)),
    z: Number(p.z.toFixed(2)),
  }));

  const shelves = editObjects.shelf.map((r) => ({
    id: r.id,
    type: "shelf",
    name: r.name,
    x: Number(r.x.toFixed(2)),
    z: Number(r.z.toFixed(2)),
    width: Number(r.width?.toFixed(2)),
    height: Number(r.height?.toFixed(2)),
    depth: Number(r.depth?.toFixed(2)),
    size: r.layers || 2,
  }));

  const waitingAreas = editObjects.waiting.map((r) => ({
    id: r.id,
    name: r.name,
    x: Number(r.x?.toFixed(2)),
    z: Number(r.z?.toFixed(2)),
    width: Number(r.width?.toFixed(2)),
    height: Number(r.height?.toFixed(2)),
  }));

  return { points, labels, shelves, waitingAreas };
}

/* 下载按钮直接调用的函数 */
function downloadJSON() {
  const data = exportJSON();
  const str = JSON.stringify(data, null, 2); // 格式化 JSON
  const blob = new Blob([str], { type: "application/json" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = "pgmConfig.json";
  a.click();
  URL.revokeObjectURL(url);
}

const pgmMapInput = ref(null);
const importPgmMap = () => {
  pgmMapInput.value.click();
};

/* ---------- 加载文件 ---------- */
async function selectFile(e) {
  const file = e.target.files[0];
  if (!file) return;
  const buffer = await file.arrayBuffer();
  //store.commit("setMapFile", buffer);
  await loadBuffer(buffer);
}

async function loadBuffer(buffer) {
  const pgm = await parsePGM(buffer);

  pgmData = pgm?.data;
  pxW = pgm?.width;
  pxH = pgm?.height;
  worldW = pxW * scale;
  worldH = pxH * scale;

  buildGround(pgm);

  const dom = renderer.domElement;
  dom.addEventListener("mousedown", onMouseDown);
  dom.addEventListener("mousemove", onMouseMove);
  dom.addEventListener("mouseup", onMouseUp);
  dom.addEventListener("pointerdown", onPointerDown);
  dom.addEventListener("pointermove", onPointerMove);
  dom.addEventListener("pointerup", onPointerUp);
}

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

onMounted(async () => {
  initThree();
  ro = new ResizeObserver(handleResize);
  ro.observe(canvasBox.value);
});

const disposeThreeResources = () => {
  // 1. 取消动画帧
  if (rafId) {
    cancelAnimationFrame(rafId);
    rafId = null;
  }

  // 2. 断开 ResizeObserver
  if (ro) {
    ro.disconnect();
    ro = null;
  }

  // 3. 移除事件监听器
  if (renderer?.domElement) {
    renderer.domElement.removeEventListener("mousedown", onMouseDown);
    renderer.domElement.removeEventListener("mousemove", onMouseMove);
    renderer.domElement.removeEventListener("mouseup", onMouseUp);
    renderer.domElement.removeEventListener("contextmenu", (e) =>
      e.preventDefault()
    );
  }

  // 4. 清理控制器
  if (controls) {
    controls.dispose();
    controls = null;
  }

  // 5. 清理场景中的所有对象
  if (scene) {
    // 递归清理场景中的所有子对象
    scene.traverse((object) => {
      if (object.isMesh) {
        if (object.geometry) {
          object.geometry.dispose();
        }
        if (object.material) {
          if (Array.isArray(object.material)) {
            object.material.forEach((material) => {
              if (material.map) material.map.dispose();
              if (material.lightMap) material.lightMap.dispose();
              if (material.bumpMap) material.bumpMap.dispose();
              if (material.normalMap) material.normalMap.dispose();
              if (material.specularMap) material.specularMap.dispose();
              if (material.envMap) material.envMap.dispose();
              material.dispose();
            });
          } else {
            if (object.material.map) object.material.map.dispose();
            if (object.material.lightMap) object.material.lightMap.dispose();
            if (object.material.bumpMap) object.material.bumpMap.dispose();
            if (object.material.normalMap) object.material.normalMap.dispose();
            if (object.material.specularMap)
              object.material.specularMap.dispose();
            if (object.material.envMap) object.material.envMap.dispose();
            object.material.dispose();
          }
        }
      }
    });

    // 清空场景
    scene.clear();
    scene = null;
  }

  // 7. 清理距离测量箭头组
  if (distArrows) {
    distArrows.clear();
  }

  // 8. 清理渲染器
  if (renderer) {
    // 从 DOM 中移除 canvas
    if (renderer.domElement && canvasBox.value) {
      canvasBox.value.removeChild(renderer.domElement);
    }
    renderer.dispose();
    renderer = null;
  }

  // 9. 清理相机
  camera = null;

  // 10. 清理其他 Three.js 对象
  tempRect = null;
  drawStart = null;
};

onBeforeUnmount(() => {
  disposeThreeResources();
});
</script>

<style scoped lang="less">
.box {
  box-sizing: border-box;
  width: 100%;
  height: 100%;
  display: flex;
  flex-direction: row;
  padding: 0.5rem;
  gap: 0.5rem;
  background: #f1f1f1;
  .box-left {
    width: 10.5rem;
    height: 100%;
    position: relative;
    overflow-y: auto;

    .box-left-content {
      width: 100%;
      position: absolute;
      background: #f5f5f5;
      display: flex;
      flex-direction: column;
      overflow-y: auto;
      box-sizing: border-box;
      gap: 0.5rem;

      /* —— 任务列表 —— */
      .panel {
        padding: 0.5rem;
        background: #fff;
        border-radius: 4px;
        box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);

        h3 {
          margin: 0 0 0.5rem 0;
          font-size: 1rem;
          color: #333;
        }

        .data-item {
          margin-bottom: 0.5rem;
          padding: 0.5rem;
          background: #f9f9f9;
          border-radius: 3px;
          border-left: 3px solid transparent;
          //cursor: pointer;
          transition: background 0.2s;
          display: flex;
          flex-direction: column;
          gap: 4px;
          &.selected {
            background: #e6f7ff;
            border-left-color: #1890ff;
          }
          &.add {
            height: 2.4rem;
            font-size: 2rem;
            display: flex;
            justify-content: center;
            align-items: center;
            &:hover {
              color: #42b983;
              cursor: pointer;
            }
          }
        }

        &.controls {
          background: #fff;
          padding: 0.5rem;
          border-radius: 4px;
          box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);
          display: flex;
          flex-direction: column;
          gap: 6px;
          .line {
            display: flex;
            flex-direction: row;
            gap: 0.5rem;
            .el-button {
              margin: 0;
              width: 4.5rem;
            }
          }
        }

        &.elements {
          display: flex;
          flex-direction: column;
          justify-content: center;
          align-items: center;
          .element-item {
            display: flex;
            flex-direction: column;
            align-items: center;
            &:hover {
              cursor: pointer;
            }
            .image-wrapper {
              width: 100px;
              height: 100px;
              display: flex;
              justify-content: center;
              align-items: center;
              border: 1px solid #e6e8ee;
              border-radius: 6px;
            }
            .element-text {
              height: 40px;
              display: flex;
              justify-content: center;
              align-items: center;
            }
            &.active {
              .image-wrapper {
                border: 1px solid #0159b9;
              }
            }
          }
        }
      }
    }
    /*.panel {
      flex: 1;
      padding: 0.5rem;
      background: #fff;
      border-radius: 4px;
      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);
      .elements {
        margin-top: 24px;
        display: flex;
        flex-direction: column;
        justify-content: center;
        align-items: center;
        .element-item {
          display: flex;
          flex-direction: column;
          align-items: center;
          &:hover {
            cursor: pointer;
          }
          .image-wrapper {
            width: 100px;
            height: 100px;
            display: flex;
            justify-content: center;
            align-items: center;
            border: 1px solid #e6e8ee;
            border-radius: 6px;
          }
          .element-text {
            height: 40px;
            display: flex;
            justify-content: center;
            align-items: center;
          }
          &.active {
            .image-wrapper {
              border: 1px solid #0159b9;
            }
          }
        }
      }
      &.props {
        flex: 1;
      }
      .button {
        margin-right: 0.1rem;
      }
      .list {
        margin: 0.5rem 0rem;
      }
    }*/
  }
  .canvas-box {
    flex: 1;
    min-width: 0;
    height: 100%;
    position: relative;
    .controls {
      position: absolute;
      bottom: 10px;
      left: 25%;
      width: 50%;
      background: #fff;
      border-radius: 6px;
      box-shadow: 0 8px 10px -5px rgba(0, 0, 0, 0.1);
      border: 0.5px solid #dddddd;
      display: flex;
      flex-direction: row;
      justify-content: flex-end;
      align-items: center;
      padding: 5px 10px;
      height: 38px;
      gap: 5px;
    }
    .legend-hud {
      position: absolute;
      right: 12px;
      bottom: 12px;
      padding: 6px 8px;
      font-size: 12px;
      background: rgba(255, 255, 255, 0.85);
      border-radius: 4px;
      box-shadow: 0 1px 4px rgba(0, 0, 0, 0.3);
      pointer-events: none; /* 不遮挡鼠标事件 */
      z-index: 10;
    }
    .legend-hud .row {
      display: flex;
      align-items: center;
      margin: 2px 0;
    }
    .legend-hud .box {
      width: 14px;
      height: 14px;
      margin-right: 6px;
      border: 1px solid #555;
    }
  }
  .box-right {
    width: 13rem;
    display: flex;
    flex-direction: column;
    .panel {
      min-height: 10rem;
      padding: 0.5rem;
      background: #fff;
      border-radius: 4px;
      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);
      display: flex;
      flex-direction: column;
      .list-container {
        box-sizing: border-box;
        height: 100%;
        position: relative;
        overflow-y: auto;
        .object-list {
          width: 100%;
          display: flex;
          flex-direction: column;
          position: absolute;
          .list {
            overflow-y: auto;
            font-size: 12px;
            user-select: none;
          }
        }
      }
    }
  }
}
</style>
