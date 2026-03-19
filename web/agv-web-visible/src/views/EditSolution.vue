<template>
  <div class="edit-solution">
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
            <input
              ref="sceneElementsInput"
              type="file"
              accept=".json"
              style="display: none"
              @change="loadSceneElements"
            />
            <el-button @click="importSceneElements">加载场景元素</el-button>
          </div>
          <div class="line">
            <el-button @click="downloadJSON">导出Json</el-button>
          </div>
        </div>
        <div class="panel vehicle-list">
          <h3>车辆列表</h3>
          <div
            v-for="(vehicle, index) in vehicleList"
            :key="index"
            class="data-item"
            @click="selectVehicle(vehicle)"
            :class="{ selected: vehicle.name === currentVehicle.name }"
          >
            <div class="line">{{ vehicle.name }}</div>
            <div
              class="line"
              style="font-size: 0.8rem"
              v-if="vehicle.currentTask"
            >
              {{ vehicle.currentTask.name }}
            </div>
            <div class="line">
              <div class="prop position">
                {{ vehicle.settingPosition || "未知" }}
              </div>
              <div
                class="prop status"
                :style="{ color: getStatus(vehicle.state).color }"
              >
                {{ getStatus(vehicle.state)?.text }}
              </div>
            </div>
          </div>
          <div class="data-item add" @click="addNewVehicle">+</div>
        </div>
        <!-- 任务列表部分 -->
        <div class="panel task-list">
          <h3>任务列表</h3>
          <div
            v-for="(task, index) in taskList"
            :key="index"
            class="data-item"
            :class="{ selected: task.name === currentTask.name }"
          >
            <div class="task-header">
              <span class="task-name">{{ task.name }}</span>
              <!-- 小圆点按钮 -->
              <div class="check-dot" />
            </div>

            <div class="task-details">
              <div>路径点数: {{ task.nodeList.length }} 个点</div>
              <div>预定车辆: {{ task.intendedVehicle }}</div>
              <div>执行车辆: {{ task.processVehicle }}</div>
              <div>状态: {{ task.state }}</div>
            </div>
            <div class="task-operation">
              <div class="task-edit" @click="publishTask(index)">发布</div>
              <div class="task-edit" @click="editTask(index)">编辑</div>
              <div class="task-remove" @click="removeTaskById(index)">删除</div>
            </div>
          </div>
          <div class="data-item add" @click="addNewTask">+</div>
        </div>
      </div>
    </div>
    <div class="box-center">
      <div ref="sceneContainer" class="canvas-box">
        <div class="fullscreen-btn" @click="toggleFullscreen">
          <el-icon size="20">
            <!-- 用两个图标来回切换，用户体验更好 -->
            <FullScreen v-if="!isFullscreen" />
            <CloseBold v-else />
          </el-icon>
        </div>
      </div>
    </div>
    <el-drawer
      v-model="taskVisible"
      :close-on-click-modal="false"
      :before-close="resetTask"
      size="25%"
    >
      <template #header>
        <h4>编辑任务</h4>
      </template>
      <template #default>
        <div class="task-drawer">
          <div class="info">
            <el-form
              ref="formRef"
              :model="currentTask"
              :rules="rules"
              label-width="80px"
            >
              <el-form-item
                label="名称"
                prop="name"
                style="margin-bottom: 5px; text-align: left"
              >
                <el-input
                  v-model="currentTask.name"
                  placeholder="请输入任务名称"
                />
              </el-form-item>

              <el-form-item
                label="工作量(次)"
                prop="workload"
                style="margin-bottom: 5px"
              >
                <el-input-number
                  v-model="currentTask.workload"
                  controls-position="right"
                  :min="0"
                  :step="1"
                  :precision="0"
                  placeholder="请输入工作量"
                  style="width: 100%"
                />
              </el-form-item>

              <el-form-item
                label="时长(秒)"
                prop="workTime"
                style="margin-bottom: 5px"
              >
                <el-input-number
                  v-model="currentTask.workTime"
                  controls-position="right"
                  :min="0"
                  :step="1"
                  :precision="0"
                  placeholder="请输入工作时长"
                  style="width: 100%"
                />
              </el-form-item>

              <el-form-item
                v-if="currentTask.startTime"
                label="开始时间"
                prop="startTime"
                style="margin-bottom: 5px"
              >
                <el-input
                  disabled
                  :value="currentTask.startTime"
                  style="width: 100%"
                />
              </el-form-item>

              <el-form-item
                v-if="currentTask.endTime"
                label="完成时间"
                prop="endTime"
                style="margin-bottom: 5px"
              >
                <el-input
                  disabled
                  :value="currentTask.endTime"
                  style="width: 100%"
                />
              </el-form-item>

              <el-form-item
                label="预定车辆"
                prop="currentPosition"
                style="margin-bottom: 5px"
              >
                <el-select
                  v-model="currentTask.intendedVehicle"
                  clearable
                  placeholder="选择"
                >
                  <el-option
                    v-for="vehicle in vehicleList"
                    :key="vehicle.name"
                    :label="vehicle.name"
                    :value="vehicle.name"
                  />
                </el-select>
              </el-form-item>

              <el-form-item
                v-if="currentTask.processVehicle"
                label="执行车辆"
                prop="processVehicle"
                style="margin-bottom: 5px"
              >
                <el-input
                  disabled
                  :value="currentTask.processVehicle"
                  style="width: 100%"
                />
              </el-form-item>

              <el-form-item
                label="路径颜色"
                prop="pathColor"
                style="margin-bottom: 5px"
              >
                <el-color-picker
                  v-model="currentTask.pathColor"
                  show-alpha
                  :predefine="predefineColors"
                  placeholder="请输入路径颜色"
                  style="width: 100%"
                />
              </el-form-item>
            </el-form>
          </div>
          <div class="info">
            <div class="info-title">
              <div class="title-left">航点顺序</div>
              <div class="title-right">
                数量:{{ currentTask.nodeList.length }}
              </div>
            </div>
            <div class="info-content point">
              <div
                class="info-item"
                v-for="(item, index) in currentTask.nodeList"
                :key="index"
              >
                <div class="list-header">
                  <div class="name">{{ index + 1 }}、{{ item.name }}</div>
                  <div class="type">
                    {{
                      index === 0
                        ? "起点"
                        : index === currentTask.nodeList.length - 1
                        ? "终点"
                        : "途径点"
                    }}
                  </div>
                  <div class="point-controls">
                    <el-icon><Rank /></el-icon><el-icon><Delete /></el-icon>
                  </div>
                </div>
                <div class="list-details">
                  <div class="list-item">停留时长：{{ item.stay }}秒</div>
                  <div class="list-item location">
                    ({{ item.x }},&nbsp;{{ item.z }})
                  </div>
                </div>
              </div>
              <div class="info-item add" @click="handlePointAdd">
                <div>+</div>
              </div>
            </div>
          </div>
        </div>
      </template>
      <template #footer>
        <div style="flex: auto">
          <el-button @click="resetTask">取消</el-button>
          <el-button type="primary" @click="handleTaskSubmit">确定</el-button>
        </div>
      </template>
    </el-drawer>
    <el-drawer
      v-model="pointListVisible"
      header-class="header-drawer"
      direction="rtl"
      size="25%"
    >
      <template #header>
        <h4>新增航点</h4>
      </template>
      <template #default>
        <div class="drawer-content">
          <div class="other-info">
            <div class="info-name">停留时长(秒):</div>
            <div class="info-value">
              <el-input-number
                v-model="stay"
                controls-position="right"
                :min="0"
                :step="1"
                :precision="0"
                style="width: 100%"
              />
            </div>
          </div>
          <div class="data-list">
            <div
              class="agv-type"
              v-for="(point, index) in points"
              :key="index"
              :class="{ selected: index === selectedPointIndex }"
              @click="selectPoint(index)"
            >
              <div class="image" style="width: 100px">
                <img src="/images/element/LOCATION.png" style="width: 50px" />
              </div>
              <div class="agv-props">
                <div class="top-props">
                  <div class="prop-item name">
                    <div class="name">点位名称:</div>
                    <div class="value">{{ point.name }}</div>
                  </div>
                </div>
                <div class="bottom-props">
                  <div class="bottom-left-props">
                    <div class="prop-item">
                      <div class="name">坐标(m):</div>
                      <div class="value">
                        ({{ point.x }},&nbsp;{{ point.z }})
                      </div>
                    </div>
                  </div>
                </div>
              </div>
            </div>
          </div>
        </div>
      </template>
      <template #footer>
        <div style="flex: auto">
          <el-button @click="resetPoint">取消</el-button>
          <el-button type="primary" @click="handlePointSubmit">确定</el-button>
        </div>
      </template>
    </el-drawer>
    <el-drawer
      v-model="vehicleVisible"
      header-class="header-drawer"
      direction="rtl"
      size="30%"
    >
      <template #header>
        <h4>新增车辆</h4>
      </template>
      <template #default>
        <div class="drawer-content">
          <div class="other-info">
            <el-form
              ref="formRef"
              :model="currentVehicle"
              label-width="80px"
              style="width: 100%"
            >
              <el-form-item
                label="初始位置"
                prop="settingPosition"
                style="margin-bottom: 5px"
              >
                <el-select
                  v-model="currentVehicle.settingPosition"
                  placeholder="选择"
                  style="width: 100%"
                >
                  <el-option
                    v-for="item in waitingAreas"
                    :key="item.name"
                    :label="item.name"
                    :value="item.name"
                  />
                </el-select>
              </el-form-item>
            </el-form>
          </div>
          <div class="data-list">
            <div
              class="agv-type"
              v-for="(agvType, index) in projectAgvTypeList"
              :key="index"
              :class="{
                selected: agvType.name === currentVehicle.type?.name,
              }"
              @click="selectAgvType(agvType)"
            >
              <div class="image">
                <img
                  :src="agvType.image"
                  style="width: 100%; max-height: 100%"
                />
              </div>
              <div class="agv-props">
                <div class="top-props">
                  <div class="prop-item name">
                    <div class="value">{{ agvType.name }}</div>
                  </div>
                </div>
                <div class="top-props">
                  <div class="prop-item price">
                    <div class="name">市场价:</div>
                    <div class="value">{{ agvType.price }}</div>
                  </div>
                </div>
                <div class="bottom-props">
                  <div class="bottom-left-props">
                    <div class="prop-item">
                      <div class="name">型号:</div>
                      <div class="value">{{ agvType.model }}</div>
                    </div>
                    <div class="prop-item">
                      <div class="name">额定载荷:</div>
                      <div class="value">
                        {{ agvType.loadMin }}-{{ agvType.loadMax }}吨
                      </div>
                    </div>
                    <div class="prop-item">
                      <div class="name">尺寸:</div>
                      <div class="value">200*500*200mm</div>
                    </div>
                  </div>
                  <div class="bottom-right-props">
                    <div class="prop-item">
                      <div class="name">系列:</div>
                      <div class="value">{{ agvType.model }}</div>
                    </div>
                    <div class="prop-item">
                      <div class="name">载荷中心距:</div>
                      <div class="value">200-500mm</div>
                    </div>
                    <div class="prop-item">
                      <div class="name">最大速度:</div>
                      <div class="value">{{ agvType.maxSpeed }}m/s</div>
                    </div>
                  </div>
                </div>
              </div>
            </div>
          </div>
        </div>
      </template>
      <template #footer>
        <div style="flex: auto">
          <el-button @click="resetVehicle">取消</el-button>
          <el-button type="primary" @click="handleVehicleSubmit"
            >确定</el-button
          >
        </div>
      </template>
    </el-drawer>
  </div>
</template>

<script setup>
import { onMounted, onUnmounted, ref } from "vue";
import { SceneSolution } from "@/sdk/three/SceneSolution";
import { vehicleTypeList } from "@/sdk/data/SimulatedData";
import { FullScreen, CloseBold } from "@element-plus/icons-vue";
import { ElMessage } from "element-plus";
import { WebSocketClient } from "@/sdk/web-socket/WebSocketClient";
import { addTask, addVehicle, completeTask } from "@/api/solutions";
import { Rank, Delete } from "@element-plus/icons-vue";

//加载地图
const pgmMapInput = ref(null);
const mapLoaded = ref(false);
const selectFile = async (e) => {
  const file = e.target.files[0];
  if (!file) return;
  const buffer = await file.arrayBuffer();
  sceneSolution.loadMap(buffer, {
    groundMaterialType: 0,
    groundColor: "#f9f9f9",
    wallMaterialType: 1,
    wallTexture: "/images/wall.png",
  });
  mapLoaded.value = true;
};

const importPgmMap = () => {
  pgmMapInput.value.click();
};

const waitingAreas = ref([]);
//加载场景元素
const sceneElementsInput = ref(null);
const elementsLoaded = ref(false);
const importSceneElements = () => {
  sceneElementsInput.value.click();
};
const loadSceneElements = async (e) => {
  const file = e.target.files?.[0];
  if (!file) return;
  const cfg = await readJSONFile(file);
  await loadMesh(cfg);
  e.target.value = "";
  elementsLoaded.value = true;
};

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

const loadMesh = async (jsonData) => {
  await sceneSolution.loadStaticElements("label", jsonData.labels);
  await sceneSolution.loadStaticElements("point", jsonData.points);
  await sceneSolution.loadStaticElements("shelf", jsonData.shelves);
  await sceneSolution.loadStaticElements("waiting", jsonData.waitingAreas);
  points.value = jsonData.points;
  waitingAreas.value = jsonData.waitingAreas;
};

/** -----------------task----------------- **/
const taskList = ref([]);
const getNextTaskName = () => {
  const prefix = "任务_";
  let maxIndex = 0;
  taskList.value?.forEach((task) => {
    if (task.name.startsWith(prefix)) {
      const index = parseInt(task.name.split("_")[1]);
      if (!isNaN(index) && index > maxIndex) {
        maxIndex = index;
      }
    }
  });
  return `${prefix}${maxIndex + 1}`;
};

const predefineColors = ref([
  "#ff4500",
  "#ff8c00",
  "#ffd700",
  "#90ee90",
  "#00ced1",
  "#1e90ff",
  "#c71585",
]);

const currentTask = ref(null);
const taskVisible = ref(false);
//添加新任务
const addNewTask = () => {
  if (!mapLoaded.value) {
    ElMessage.warning("请先加载地图");
    return;
  }
  if (!elementsLoaded.value) {
    ElMessage.warning("请先加载场景元素");
    return;
  }
  currentTask.value = {
    taskId: null,
    name: getNextTaskName(),
    workload: 0, //工作量
    workTime: 0, //工作时长
    intendedVehicle: null, //预定的agv
    processVehicle: null, //执行的agv
    pathColor: "#FF00FF",
    nodeList: [], //航点
    state: "pending", //待处理
  };
  taskVisible.value = true;
};

const editTask = (index) => {
  currentTask.value = taskList.value[index];
  taskVisible.value = true;
};

const publishTask = async (index) => {
  const task = taskList.value[index];
  const { success, data } = await addTask({
    taskConfig: {
      name: task.name,
      type: "transport",
      destinations: task.nodeList,
      intendedVehicle: task.intendedVehicle,
      payload: {
        goods: "黄金",
        weight: 50,
      },
    },
  });
  if (success) {
    task.taskId = data?.taskId;
    console.log("发布成功");
  }
};

const rules = {
  name: [{ required: true, message: "方案名称不能为空" }],
  workload: [
    { required: false, type: "number", min: 1, message: "工作量必须>0" },
  ],
  workTime: [
    { required: false, type: "number", min: 1, message: "工作时长必须>0" },
  ],
};

const handleTaskSubmit = () => {
  taskList.value.push(currentTask.value);
  resetTask();
};

const resetTask = () => {
  taskVisible.value = false;
};

/** -------------------点位------------- **/
const points = ref([]);
const pointListVisible = ref(false);
const stay = ref(0);
const handlePointAdd = () => {
  pointListVisible.value = true;
};
const selectedPointIndex = ref(null);
const selectPoint = (index) => {
  selectedPointIndex.value = index;
};
const handlePointSubmit = () => {
  const point = points.value[selectedPointIndex.value];
  currentTask.value.nodeList.push({
    ...point,
    stay: stay.value,
  });
  resetPoint();
};

function resetPoint() {
  selectedPointIndex.value = null;
  stay.value = 0;
  pointListVisible.value = false;
}

/** --------------AGV--------------- **/
const VEHICLE_STATUS = {
  idle: {
    text: "空闲",
    color: "#67c23a",
  },
  busy: {
    text: "任务中",
    color: "#2e73ff",
  },
  offline: {
    text: "离线",
    color: "#ff44ff",
  },
  maintenance: {
    text: "维护中",
    color: "#bb8800",
  },
};
const getStatus = (name) => {
  return (
    VEHICLE_STATUS[name] || {
      text: "未知状态",
      color: "#67c23a",
    }
  );
};
const projectAgvTypeList = ref({});
const getProjectAgvTypeList = () => {
  projectAgvTypeList.value = vehicleTypeList;
};
const vehicleList = ref([]);
const vehicleVisible = ref(false);
const getNextVehicleName = (prefix) => {
  let maxIndex = 0;
  vehicleList.value.forEach((vehicle) => {
    if (vehicle.name.startsWith(prefix + "_")) {
      const index = parseInt(vehicle.name.split("_")[1]);
      if (!isNaN(index) && index > maxIndex) {
        maxIndex = index;
      }
    }
  });
  return `${prefix}_${maxIndex + 1}`;
};
const addNewVehicle = () => {
  if (!mapLoaded.value) {
    ElMessage.warning("请先加载地图");
    return;
  }
  if (!elementsLoaded.value) {
    ElMessage.warning("请先加载场景元素");
    return;
  }
  getProjectAgvTypeList();
  currentVehicle.value = {
    settingPosition: null,
    name: null,
    type: null,
    currentTask: null,
  };
  vehicleVisible.value = true;
};

const currentVehicle = ref(null);
const selectAgvType = (agvType) => {
  currentVehicle.value.type = agvType;
  currentVehicle.value.name = getNextVehicleName(agvType.name);
};

const handleVehicleSubmit = async () => {
  const { name, type, settingPosition } = currentVehicle.value;
  const initPose = waitingAreas.value.find(
    (waiting) => waiting.name === settingPosition
  );
  const result = await addVehicle({
    id: name,
    type: "virtual",
    battery: 80,
    location: initPose,
  });
  if (result.success) {
    console.log("添加成功");
    //初始化小车
    await sceneSolution.addOrUpdateVehicle({
      name: name,
      initPose: initPose,
      modelUrl: type.modelUrl,
      linearSpeed: type.maxSpeed,
    });
    vehicleList.value.push({
      ...currentVehicle.value,
      state: "idle",
    });
  } else {
    console.log("添加失败:", result);
  }
  resetVehicle();
};

const resetVehicle = () => {
  vehicleVisible.value = false;
};

/** --------------连接调度服务------------- **/
let wsClient = null;
const startWsClient = () => {
  wsClient = new WebSocketClient();
  wsClient.connect();
  wsClient.on("task_updated", (data) => {
    console.log(data);
    const { taskId, status, startTime, endTime, assignedAGV } = data;
    const task = taskList.value.find((task) => task.taskId === taskId);
    if (task) {
      task.state = status;
      task.processVehicle = assignedAGV;
      task.startTime = timestampToString(startTime);
      task.endTime = timestampToString(endTime);
      //task.nodeList = destinations;
      //task.payload = payload;
    }
  });
  wsClient.on("agv_status_changed", (data) => {
    console.log(data);
    const { agvId, battery, currentTask, status } = data;
    const vehicle = vehicleList.value.find((vehicle) => vehicle.name === agvId);
    if (vehicle) {
      vehicle.battery = battery;
      vehicle.state = status;
      vehicle.currentTask = currentTask;
      if (status === "busy") {
        console.log("新任务");
        sceneSolution
          .planPathAndMove(vehicle.name, currentTask.destinations, 1)
          .then(() => {
            ElMessage.success(`任务:${currentTask.name}已完成`);
            completeTask({
              agvId: vehicle.name,
              taskId: currentTask.id,
            });
          })
          .catch((error) => {
            ElMessage.error(`路径规划失败：${error.message | error.msg}`);
          });
      }
    }
  });
};

const timestampToString = (ms) => {
  if (!ms) return null;
  const date = new Date(ms);

  // 获取各时间部分
  const year = date.getFullYear();
  const month = String(date.getMonth() + 1).padStart(2, "0");
  const day = String(date.getDate()).padStart(2, "0");
  const hours = String(date.getHours()).padStart(2, "0");
  const minutes = String(date.getMinutes()).padStart(2, "0");
  const seconds = String(date.getSeconds()).padStart(2, "0");

  return `${year}-${month}-${day} ${hours}:${minutes}:${seconds}`;
};

//---------------方案生成-----------

const downloadJSON = () => {
  const data = taskList.value;
  const str = JSON.stringify(data, null, 2); // 格式化 JSON
  const blob = new Blob([str], { type: "application/json" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = "solution.json";
  a.click();
  URL.revokeObjectURL(url);
};

const isFullscreen = ref(false);
const toggleFullscreen = () => {
  isFullscreen.value = !isFullscreen.value;
  const el = sceneContainer.value;
  if (!el) return;

  if (isFullscreen.value) {
    el.style.position = "fixed";
    el.style.top = "0";
    el.style.left = "0";
    el.style.zIndex = "9999";
    el.style.width = "100%";
    el.style.height = "100%";
    el.requestFullscreen();
  } else {
    el.style.position = "absolute";
    el.style.zIndex = "999";
    el.style.width = "100%";
    el.style.height = "100%";
    document.exitFullscreen();
  }
  sceneSolution?.onWindowResize();
};

let resizeObserver = null;
let sceneSolution = null;
const sceneContainer = ref();
onMounted(() => {
  if (sceneContainer.value) {
    sceneSolution = new SceneSolution({
      container: sceneContainer.value,
      axesHelper: true,
    });
    startWsClient();
  }
  // 使用 ResizeObserver 监听容器大小变化
  resizeObserver = new ResizeObserver(() => {
    sceneSolution?.onWindowResize();
  });
  resizeObserver.observe(sceneContainer.value);
});

onUnmounted(() => {
  resizeObserver?.disconnect();
});
</script>
<style scoped lang="less">
.edit-solution {
  box-sizing: border-box;
  width: 100%;
  height: 100%;
  display: flex;
  flex-direction: row;
  padding: 0.5rem;
  gap: 0.5rem;
  background: #f1f1f1;
  .box-left {
    width: 16rem;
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
            gap: 6px;
            .el-button {
              margin: 0;
            }
          }
        }

        &.vehicle-list {
          .data-item {
            cursor: pointer;
            .line {
              display: flex;
              flex-direction: row;
              .prop {
                flex: 1;
                font-size: 0.9rem;
                &.position {
                  color: #2e73ff;
                }
                &.status {
                  text-align: right;
                }
              }
            }
          }
        }

        &.task-list {
          flex: 1;
          .data-item {
            .task-header {
              display: flex;
              justify-content: space-between;
              align-items: center;
              margin-bottom: 0.25rem;

              .task-name {
                font-weight: bold;
                color: #333;
              }

              /* 小圆点 */
              .check-dot {
                width: 14px;
                height: 14px;
                border-radius: 50%;
                border: 2px solid #ccc;
                transition: background 0.2s;
              }
            }

            &.selected .check-dot {
              background: #1890ff;
              border-color: #1890ff;
            }

            .task-details {
              font-size: 0.85rem;
              color: #666;
            }

            .task-operation {
              display: flex;
              flex-direction: row;
              justify-content: flex-end;
              gap: 4px;
              .task-edit {
                color: #1d9bf0;
                cursor: pointer;
                &:hover {
                  color: #9e01ff;
                }
              }
              .task-remove {
                color: #f44336;
                text-align: right;
                cursor: pointer;
                &:hover {
                  color: #9e01ff;
                }
              }
            }
          }
        }
      }
    }
  }
  .box-center {
    flex: 1;
    height: 100%;
    overflow: hidden;
    //padding: 0.5rem;
    box-sizing: border-box;
    overflow: hidden;
    position: relative;
    .canvas-box {
      width: 100%;
      height: 100%;
      position: absolute;
      .project {
        position: absolute;
        top: 1rem;
        left: 10%;
        width: 80%;
        //background: #fff;
        border-radius: 6px;
        box-shadow: 0 8px 10px -5px rgba(0, 0, 0, 0.1);
        //border: 0.5px solid #dddddd;
        display: flex;
        flex-direction: row;
        justify-content: space-around;
        align-items: center;
        height: 36px;
        .item {
          display: flex;
          flex-direction: row;
          align-items: center;
          .name {
            min-width: 4rem;
            font-weight: lighter;
          }
          .value {
            font-weight: normal;
            padding-left: 0.5rem;
            //max-width: 12rem;
          }
          &.left {
            justify-content: flex-start;
          }
        }
      }
      .fullscreen-btn {
        position: absolute;
        top: 1rem;
        right: 1rem;
        width: 36px;
        height: 36px;
        display: flex;
        align-items: center;
        justify-content: center;
        background: #fff;
        border: 1px solid #ddd;
        border-radius: 4px;
        cursor: pointer;
        box-shadow: 0 2px 6px rgba(0, 0, 0, 0.15);
        z-index: 10;
        &:hover {
          background: #f5f5f5;
        }
      }
      .controls {
        position: absolute;
        bottom: 1rem;
        left: 10%;
        width: 80%;
        //background: #fff;
        border-radius: 6px;
        box-shadow: 0 8px 10px -5px rgba(0, 0, 0, 0.1);
        //border: 0.5px solid #dddddd;
        display: flex;
        flex-direction: row;
        justify-content: center;
        align-items: center;
        padding: 5px 10px;
        height: 38px;
        gap: 5px;
      }
    }
  }
  .task-drawer {
    .info {
      margin: 0.5rem 0.5rem 0rem 0.5rem;
      padding: 0.5rem;
      border-radius: 4px;
      box-shadow: 0 0px 4px rgba(0, 0, 0, 0.1);
      display: flex;
      flex-direction: column;
      .info-title {
        display: flex;
        flex-direction: row;
        .title-left {
          flex: 1;
          text-align: left;
        }
        .title-right {
          flex: 1;
          text-align: right;
          font-size: 0.85rem;
          color: #666;
        }
      }
      .info-content {
        flex: 1;
        margin-top: 0.5rem;
        display: flex;
        flex-direction: column;
        gap: 5px;
        .info-item {
          padding: 0.5rem;
          border-radius: 3px;

          &.add {
            height: 2rem;
            display: flex;
            justify-content: center;
            align-items: center;
            font-size: 2rem;
            &:hover {
              color: #42b983;
              cursor: pointer;
            }
          }
        }
        &.result {
          .info-item {
            width: 100%;
            display: flex;
            flex-direction: row;
            .name {
              width: 5rem;
              text-align: right;
            }
          }
        }
        &.point {
          .info-item {
            display: flex;
            flex-direction: column;
            border-radius: 4px;
            border: 1px solid #e6e8ee;
            gap: 10px;
            .list-header {
              display: flex;
              flex-direction: row;
              font-size: 0.9rem;
              .name {
                text-align: left;
              }
              .type {
                margin-left: 0.5rem;
                font-size: 0.7rem;
                border: 1px solid #0159b9;
                padding: 0 0.2rem;
                text-align: center;
                display: flex;
                justify-content: center;
                align-items: center;
              }
              .point-controls {
                width: 100%;
                flex: 1;
                display: flex;
                flex-direction: row;
                justify-content: flex-end;
                .location {
                  flex: 1;
                }
              }
            }
            .list-details {
              display: flex;
              flex-direction: row;
              font-size: 0.7rem;
              display: flex;
              flex-direction: row;
              .list-item {
                &.location {
                  flex: 1;
                  text-align: right;
                }
              }
            }
          }
        }
        &.agvType {
          .info-item {
            display: flex;
            flex-direction: column;
            border: 1px solid #e6e8ee;
            border-radius: 4px;
            .list-details {
              display: flex;
              flex-direction: column;
              gap: 4px;
              .details-item {
                margin-top: 4px;
                &.last {
                  width: 100%;
                  display: flex;
                  flex-direction: row;
                  align-items: center;
                  justify-items: right;
                  .price {
                    flex: 1;
                    color: #f44336;
                  }
                  .count {
                    width: 90px;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  .drawer-content {
    display: flex;
    flex-direction: column;
    gap: 10px;
    height: 100%;
    .other-info {
      display: flex;
      flex-direction: row;
      gap: 10px;
      align-items: center;
      width: 100%;
    }
    .data-list {
      display: flex;
      flex-direction: column;
      gap: 10px;
      .agv-type {
        width: 100%;
        display: flex;
        flex-direction: row;
        border: 1px solid #e6e8ee;
        border-radius: 6px;
        padding: 0.5rem;
        box-sizing: border-box;
        .image {
          border-right: 2px dashed #ffffff;
          display: flex;
          justify-content: center;
          align-items: center;
          width: 7rem;
          max-height: 8rem;
        }
        .agv-props {
          flex: 1;
          display: flex;
          flex-direction: column;
          justify-content: space-around;
          gap: 5px;
          padding: 0.5rem;
          .top-props {
            display: flex;
            flex-direction: row;
            height: 1.2rem;
            font-size: 0.9rem;
            .prop-item {
              display: flex;
              flex-direction: row;
              gap: 10px;
              align-items: center;
              &.name {
                flex: 3;
                text-align: left;
              }
              &.price {
                flex: 2;
                text-align: right;
                color: #ff404c;
              }
            }
          }
          .bottom-props {
            display: flex;
            flex-direction: row;
            font-size: 0.7rem;
            gap: 10px;
            .bottom-left-props,
            .bottom-right-props {
              display: flex;
              flex-direction: column;
              gap: 10px;
              .prop-item {
                display: flex;
                flex-direction: row;
                .name {
                  color: #868c9a;
                }
                .value {
                  padding-left: 0.5rem;
                  color: #071228;
                  flex: 1;
                }
              }
            }
          }
        }
        &:hover {
          cursor: pointer;
        }
        &.selected {
          border-color: #1890ff;
        }
      }
      .title {
        height: 2rem;
        display: flex;
        flex-direction: row;
        align-items: center;
        gap: 4px;
      }
      &.un-commend-agvs {
        margin-top: 0.5rem;
        .search {
          height: 3rem;
          width: 100%;
        }
      }
    }
  }
}
</style>
