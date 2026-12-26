<template>
  <section class="preview">
    <header>
      <h1>模型预览</h1>
      <nav aria-label="选择模型">
        <button
          v-for="item in models"
          :key="item.file"
          :aria-pressed="current === item.file"
          @click="show(item.file)"
        >
          {{ item.name }}
        </button>
      </nav>
    </header>
    <div ref="stage" class="stage">
      <p v-if="message" role="status">{{ message }}</p>
    </div>
    <footer>
      <a :href="'/model/' + current" download>{{ current }} ↓</a>
      <span>拖动旋转 · 滚轮缩放 · 右键平移</span>
      <button @click="resetView">重置视角</button>
    </footer>
  </section>
</template>

<script setup lang="ts">
import { onMounted, onBeforeUnmount, ref } from "vue";
import * as THREE from "three";
import { GLTFLoader } from "three/examples/jsm/loaders/GLTFLoader.js";
import { OrbitControls } from "three/examples/jsm/controls/OrbitControls.js";

import { isolateWall } from "@/sdk/three/utils/MeshUtils";

const models = [
  { name: "ZB50 背负车", file: "agv.gltf" },
  { name: "ZPC20 叉车", file: "agv2.gltf" },
  { name: "托盘", file: "pallet.gltf" },
  { name: "货架", file: "shelf.glb" },
  { name: "墙体", file: "wall.gltf" },
];
const current = ref(models[0].file);
const stage = ref<HTMLDivElement>();
const message = ref("");
const scene = new THREE.Scene();
const camera = new THREE.PerspectiveCamera(35, 1, 0.01, 100);
const loader = new GLTFLoader();
let renderer: THREE.WebGLRenderer | undefined;
let controls: OrbitControls;
let observer: ResizeObserver;
let model: THREE.Group | undefined;
let request = 0;

function render() {
  renderer?.render(scene, camera);
}

function resetView() {
  if (!renderer) return;
  controls.target.set(0, 0, 0);
  camera.position.set(1, 0.65, 1.35).setLength(4 / Math.min(1, camera.aspect));
  controls.update();
  render();
}

function release(group: THREE.Group) {
  group.removeFromParent();
  group.traverse((node) => {
    if (!(node instanceof THREE.Mesh)) return;
    node.geometry.dispose();
    const materials = Array.isArray(node.material)
      ? node.material
      : [node.material];
    for (const mat of materials) {
      for (const value of Object.values(mat)) {
        if (value instanceof THREE.Texture) value.dispose();
      }
      mat.dispose();
    }
  });
}

async function show(file: string) {
  if (!renderer) return;
  const id = ++request;
  current.value = file;
  message.value = "正在加载…";
  if (model) release(model);
  model = undefined;
  render();
  try {
    const { scene: group } = await loader.loadAsync("/model/" + file);
    if (id !== request) return release(group);
    if (file === "wall.gltf") isolateWall(group);
    const sphere = new THREE.Box3()
      .setFromObject(group)
      .getBoundingSphere(new THREE.Sphere());
    const pivot = new THREE.Group();
    pivot.add(group);
    group.position.sub(sphere.center);
    pivot.scale.setScalar(1 / sphere.radius);
    model = pivot;
    scene.add(pivot);
    resetView();
    message.value = "";
  } catch {
    if (id === request)
      message.value = "无法加载 " + file + "，请检查模型文件后重试。";
  }
}

onMounted(() => {
  const el = stage.value!;
  try {
    renderer = new THREE.WebGLRenderer({ antialias: true, alpha: true });
  } catch {
    message.value = "当前浏览器无法启用 WebGL 2，请检查硬件加速设置。";
    return;
  }
  renderer.setPixelRatio(Math.min(window.devicePixelRatio, 2));
  el.appendChild(renderer.domElement);
  scene.add(new THREE.HemisphereLight(0xffffff, 0xd6dfed, 2.1));
  const key = new THREE.DirectionalLight(0xffffff, 2.4);
  key.position.set(3, 5, 2);
  scene.add(key);
  controls = new OrbitControls(camera, renderer.domElement);
  controls.addEventListener("change", render);
  observer = new ResizeObserver(() => {
    if (!el.clientWidth || !el.clientHeight) return;
    camera.aspect = el.clientWidth / el.clientHeight;
    camera.updateProjectionMatrix();
    renderer?.setSize(el.clientWidth, el.clientHeight);
    render();
  });
  observer.observe(el);
  show(current.value);
});

onBeforeUnmount(() => {
  ++request;
  observer?.disconnect();
  controls?.dispose();
  if (model) release(model);
  renderer?.dispose();
});
</script>

<style scoped>
.preview {
  display: flex;
  flex-direction: column;
  height: 100%;
  color: #23354c;
}
header,
footer,
nav {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 8px;
}
header,
footer {
  justify-content: space-between;
  padding: 16px 24px;
}
h1 {
  font-size: 19px;
  margin: 0;
}
button {
  padding: 8px 14px;
  color: inherit;
  background: white;
  border: 1px solid #d8e0eb;
  border-radius: 6px;
  cursor: pointer;
}
button:hover,
button[aria-pressed="true"] {
  background: #155ac6;
  color: white;
  border-color: #155ac6;
}
.stage {
  flex: 1;
  min-height: 0;
  overflow: hidden;
  position: relative;
  background: radial-gradient(#f9fbfd, #dce5ef);
}
p {
  position: absolute;
  top: 45%;
  width: 100%;
  text-align: center;
}
footer {
  color: #53657a;
  font-size: 13px;
}
a {
  color: #155ac6;
}
</style>
