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
          <a-radio value="task">发布任务</a-radio>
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

        <!-- 任务保存对话框 -->
        <a-modal
          v-model:visible="showTaskDialog"
          title="保存巡检任务"
          @ok="savePatrolTask"
          @cancel="showTaskDialog = false"
          ok-text="保存"
          cancel-text="取消"
        >
          <a-space direction="vertical" style="width: 100%">
            <div>
              <span>任务名称：</span>
              <a-input
                v-model="taskName"
                placeholder="请输入任务名称"
                allow-clear
                style="width: 100%; margin-top: 4px"
              />
            </div>

            <div>
              <span>任务描述（可选）：</span>
              <a-textarea
                v-model="taskDescription"
                placeholder="请输入任务描述"
                allow-clear
                :auto-size="{ minRows: 2, maxRows: 4 }"
                style="width: 100%; margin-top: 4px"
              />
            </div>

            <div v-if="activeTaskId">
              <a-typography-text type="secondary">
                将更新现有任务
              </a-typography-text>
            </div>

            <div>
              <a-typography-text type="secondary">
                包含 {{ patrolPoints.length }} 个巡检点，{{
                  patrolConfig.totalRounds
                }}
                个轮次
              </a-typography-text>
            </div>
          </a-space>
        </a-modal>

        <!-- 任务列表对话框 -->
        <a-modal
          v-model:visible="showTaskListDialog"
          title="巡检任务列表"
          width="800px"
          :footer="false"
        >
          <a-table
            :data="patrolTasks"
            :pagination="{ pageSize: 10 }"
            row-key="id"
            style="width: 100%"
          >
            <template #columns>
              <a-table-column title="任务名称" data-index="name" :width="200">
                <template #cell="{ record }">
                  <strong>{{ record.name }}</strong>
                  <div style="font-size: 12px; color: #666">
                    {{ record.description || "无描述" }}
                  </div>
                </template>
              </a-table-column>

              <a-table-column title="巡检点" data-index="points" :width="100">
                <template #cell="{ record }">
                  {{ record.points.length }} 个
                </template>
              </a-table-column>

              <a-table-column title="配置" data-index="config" :width="120">
                <template #cell="{ record }">
                  {{ record.config.totalRounds }}轮/{{
                    record.config.intervalSec
                  }}秒
                </template>
              </a-table-column>

              <a-table-column
                title="执行次数"
                data-index="executionCount"
                :width="100"
              >
                <template #cell="{ record }">
                  {{ record.executionCount }} 次
                </template>
              </a-table-column>

              <a-table-column
                title="更新时间"
                data-index="updatedAt"
                :width="150"
              >
                <template #cell="{ record }">
                  {{ new Date(record.updatedAt).toLocaleString() }}
                </template>
              </a-table-column>

              <a-table-column title="操作" :width="180" fixed="right">
                <template #cell="{ record }">
                  <a-space>
                    <a-button
                      size="small"
                      type="outline"
                      @click="loadPatrolTask(record.id)"
                    >
                      加载
                    </a-button>

                    <a-button
                      size="small"
                      type="outline"
                      status="warning"
                      @click="renameTask(record)"
                    >
                      重命名
                    </a-button>

                    <a-button
                      size="small"
                      type="outline"
                      status="danger"
                      @click="deleteTask(record.id)"
                    >
                      删除
                    </a-button>
                  </a-space>
                </template>
              </a-table-column>
            </template>
          </a-table>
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
              >
                ↑
              </a-button>
            </div>
            <div class="dpad-row">
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(0, 1)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
              >
                ←
              </a-button>
              <a-button class="dpad-btn stop-btn" @click="sendCmdVel(0, 0)">
                ■
              </a-button>
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(0, -1)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
              >
                →
              </a-button>
            </div>
            <div class="dpad-row">
              <a-button
                class="dpad-btn"
                @mousedown="startCmd(-1, 0)"
                @mouseup="stopCmd"
                @mouseleave="stopCmd"
              >
                ↓
              </a-button>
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

        <!-- 发布任务 -->
        <div class="panel-card" v-show="navMode === 'task'">
          <div class="panel-title">🚀 发布任务</div>

          <!-- 任务类型选择 -->
          <div class="panel-row" style="margin-bottom: 8px">
            <span style="font-size: 13px; font-weight: 500">任务类型</span>
            <a-select
              v-model="taskType"
              placeholder="选择任务类型"
              style="width: 140px"
              size="small"
            >
              <a-option value="patrol">巡检任务</a-option>
              <a-option value="transport">运输任务</a-option>
            </a-select>
          </div>

          <!-- 执行模式选择 -->
          <div class="panel-row" style="margin-bottom: 8px">
            <span style="font-size: 13px; font-weight: 500">执行模式</span>
            <a-select
              v-model="executionMode"
              placeholder="选择执行模式"
              style="width: 140px"
              size="small"
            >
              <a-option value="frontend">前端模式</a-option>
              <a-option value="backend">后端模式</a-option>
            </a-select>
          </div>

          <!-- 车辆选择 -->
          <div class="panel-row" style="margin-bottom: 12px">
            <span style="font-size: 13px; font-weight: 500">执行车辆</span>
            <a-select
              v-model="selectedVehicle"
              placeholder="选择车辆"
              :disabled="availableVehicles.length === 0"
              style="width: 160px"
              size="small"
            >
              <a-option
                v-for="vehicle in availableVehicles"
                :key="vehicle.name"
                :value="vehicle.name"
                :disabled="vehicle.status !== 'idle'"
              >
                {{ vehicle.name }} ({{ getVehicleStatusText(vehicle.status) }})
              </a-option>
              <template #empty>
                <div style="padding: 8px; text-align: center; color: #999">
                  {{
                    availableVehicles.length === 0 ? "无可用车辆" : "请选择车辆"
                  }}
                </div>
              </template>
            </a-select>
          </div>

          <!-- 巡检任务界面 -->
          <div v-if="taskType === 'patrol'">
            <!-- 添加任务点 -->
            <div class="panel-row" style="margin-bottom: 6px">
              <span style="font-size: 12px; color: #999">
                {{
                  navMode === "task"
                    ? "地点击图添加巡检点"
                    : "切换到任务模式添加点"
                }}
              </span>
            </div>
            <a-button
              :type="navMode === 'task' ? 'primary' : 'outline'"
              long
              size="small"
              @click="navMode = navMode === 'task' ? 'view' : 'task'"
              style="margin-bottom: 8px"
            >
              {{ navMode === "task" ? " 退出添加模式" : " 进入添加巡检点模式" }}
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
                >
                  ✕
                </a-button>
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

            <!-- 任务管理 -->
            <div class="panel-row" style="margin-bottom: 8px; margin-top: 8px">
              <div style="font-size: 12px; color: #666; width: 100%">
                <div v-if="activeTaskId" style="margin-bottom: 4px">
                  <span>当前任务：</span>
                  <span style="font-weight: bold">{{
                    taskName || "未命名任务"
                  }}</span>
                </div>
                <a-space direction="vertical" style="width: 100%">
                  <a-button
                    type="outline"
                    size="small"
                    long
                    @click="showTaskDialog = true"
                    :disabled="patrolPoints.length === 0 || patrolState.running"
                  >
                    💾 保存任务
                  </a-button>

                  <a-button
                    type="outline"
                    size="small"
                    long
                    @click="showTaskListDialog = true"
                  >
                    📋 任务列表
                  </a-button>

                  <a-button
                    type="outline"
                    size="small"
                    long
                    @click="clearPatrolPoints"
                    :disabled="patrolPoints.length === 0 || patrolState.running"
                  >
                    🗑️ 清空巡检点
                  </a-button>
                </a-space>
              </div>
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
                  patrolState.waiting || //正在等待间隔时禁用
                  !selectedVehicle // 没有选择车辆时禁用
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

            <!-- 摄像头画面 -->
            <div
              class="panel-card"
              v-if="currentImage"
              style="margin-top: 12px; padding: 12px"
            >
              <div class="panel-title">📸 当前摄像头画面</div>
              <img
                :src="currentImage"
                style="width: 100%; border-radius: 4px; margin-bottom: 8px"
              />
              <a-button
                size="small"
                @click="
                  saveSnapshot(
                    currentImage,
                    patrolState.currentRound,
                    patrolState.currentIdx
                  )
                "
                :disabled="!patrolState.running"
                style="margin-right: 8px"
              >
                保存当前快照
              </a-button>
              <a-button size="small" @click="currentImage = null">
                隐藏画面
              </a-button>
            </div>

            <!-- 巡检日志管理 -->
            <div class="panel-card" style="margin-top: 12px; padding: 12px">
              <div class="panel-title">📋 巡检日志</div>
              <div style="font-size: 12px; color: #666; margin-bottom: 8px">
                已记录 {{ patrolLogs.length }} 条日志
              </div>
              <div style="display: flex; gap: 6px">
                <a-button
                  size="small"
                  @click="exportPatrolLogs"
                  style="flex: 1"
                >
                  导出日志
                </a-button>
                <a-button
                  size="small"
                  status="danger"
                  @click="clearPatrolLogs"
                  style="flex: 1"
                >
                  清空日志
                </a-button>
              </div>
            </div>
          </div>

          <div v-else-if="taskType === 'transport'" class="transport-config">
            <!-- 运输任务界面 -->
            <div class="panel-row" style="margin-bottom: 8px">
              <span style="font-size: 13px; font-weight: 500">货物信息</span>
            </div>

            <div class="panel-row" style="margin-bottom: 8px">
              <span>货物类型</span>
              <a-input
                v-model="transportGoodsType"
                placeholder="例如：枸杞"
                style="width: 140px"
                size="small"
              />
            </div>

            <div class="panel-row" style="margin-bottom: 12px">
              <span>重量(kg)</span>
              <a-input-number
                v-model="transportGoodsWeight"
                :min="0"
                :step="0.1"
                placeholder="重量"
                style="width: 120px"
                size="small"
              />
            </div>

            <div class="panel-row" style="margin-bottom: 12px">
              <span>目的地</span>
              <div style="display: flex; flex-direction: column; gap: 4px">
                <a-button
                  size="small"
                  @click="selectDestinationOnMap"
                  :disabled="navMode === 'task'"
                >
                  {{
                    transportDestination
                      ? "重新选择目的地"
                      : "在地图上选择目的地"
                  }}
                </a-button>
                <div
                  v-if="transportDestination"
                  style="font-size: 12px; color: #666"
                >
                  已选择: ({{ transportDestination.x.toFixed(2) }},
                  {{ transportDestination.y.toFixed(2) }})
                </div>
              </div>
            </div>

            <a-button
              type="primary"
              long
              style="margin-top: 12px"
              @click="publishTransportTask"
              :disabled="!selectedVehicle || !transportGoodsType"
            >
              发布运输任务
            </a-button>

            <!-- 任务状态显示 -->
            <div
              v-if="publishedTasks.length > 0"
              class="task-status-panel"
              style="
                margin-top: 12px;
                padding: 12px;
                background: #f9f9f9;
                border-radius: 6px;
              "
            >
              <div
                class="panel-title"
                style="font-size: 14px; font-weight: 600; margin-bottom: 8px"
              >
                📋 已发布任务状态
              </div>
              <div
                v-for="task in publishedTasks"
                :key="task.id"
                class="task-status-item"
                style="
                  display: flex;
                  justify-content: space-between;
                  align-items: center;
                  padding: 6px 0;
                  border-bottom: 1px solid #eee;
                "
              >
                <span style="font-size: 12px">{{ task.name }}</span>
                <a-tag :color="getTaskStatusColor(task.status)" size="small">
                  {{ getTaskStatusText(task.status) }}
                </a-tag>
              </div>
            </div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script lang="ts">
import {
  defineComponent,
  ref,
  computed,
  onUnmounted,
  nextTick,
  watch,
  onActivated,
  onDeactivated,
  onMounted,
} from "vue";
import * as ROSLIB from "roslib";
import patrolLogsApi from "@/api/patrolLogs.js";
import { patrolTaskManager } from "@/utils/patrolTaskManager";
import { generateTaskId } from "@/utils/idGenerator";
import type { PatrolTask } from "@/types/task";
import { vehicleManager, type VehicleInfo } from "@/utils/vehicleManager";
import type {
  TaskType,
  TaskStatus,
  TransportTask,
  ExecutionMode,
} from "@/types/task";
import { addTask } from "@/api/solutions";
import { WebSocketClient } from "@/sdk/web-socket/WebSocketClient";

export default defineComponent({
  name: "RosMapView",
  setup() {
    // ── 连接 ──────────────────────────────────
    const rosUrl = ref(
      localStorage.getItem("rosConnectionUrl") || "ws://172.25.49.32:9090"
    );
    const connected = ref(
      localStorage.getItem("rosConnectionStatus") === "true"
    );
    const statusText = ref("未连接");
    const navMode = ref("view");

    // URL格式验证：确保以ws://或wss://开头
    if (
      rosUrl.value &&
      !rosUrl.value.startsWith("ws://") &&
      !rosUrl.value.startsWith("wss://")
    ) {
      console.warn("无效的ROS地址格式，恢复默认值:", rosUrl.value);
      rosUrl.value = "ws://172.25.49.32:9090";
    }

    // 监听rosUrl变化并自动保存到localStorage
    watch(
      rosUrl,
      (newUrl) => {
        try {
          localStorage.setItem("rosConnectionUrl", newUrl);
        } catch (error) {
          console.warn("无法保存ROS连接地址:", error);
        }
      },
      { immediate: true }
    );

    // 监听connected变化并自动保存到localStorage
    watch(
      connected,
      (newConnected) => {
        try {
          localStorage.setItem("rosConnectionStatus", newConnected.toString());
        } catch (error) {
          console.warn("无法保存ROS连接状态:", error);
        }
      },
      { immediate: true }
    );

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
    let odomSub: ROSLIB.Topic | null = null;
    let cmdVelTopic: ROSLIB.Topic | null = null;
    let patrolResultSub: ROSLIB.Topic | null = null;
    let cameraSub: ROSLIB.Topic | null = null;
    let taskStatusSub: ROSLIB.Topic | null = null;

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
    // 摄像头快照
    const currentImage = ref<string | null>(null);
    const patrolLogs = ref<any[]>(
      JSON.parse(localStorage.getItem("patrolLogs") || "[]")
    );
    let patrolCountdownTimer: ReturnType<typeof setInterval> | null = null;
    let patrolWaitTimer: ReturnType<typeof setTimeout> | null = null;

    // ── 任务发布 ──────────────────────────────
    const wsClient = ref<WebSocketClient | null>(null);
    const taskType = ref<TaskType>("patrol");
    const executionMode = ref<ExecutionMode>("frontend");
    const selectedVehicle = ref<string>("");
    const availableVehicles = ref<VehicleInfo[]>([]);
    const transportGoodsType = ref("");
    const transportGoodsWeight = ref(0);
    const transportDestination = ref<{ x: number; y: number } | null>(null);
    const selectingTransportDestination = ref(false);
    const publishedTasks = ref<TransportTask[]>([]);

    // 车辆和任务辅助函数
    const updateAvailableVehicles = () => {
      availableVehicles.value = vehicleManager.getAllVehicles();
    };

    const getVehicleStatusText = (status: VehicleInfo["status"]): string => {
      return vehicleManager.getStatusText(status);
    };

    const getTaskStatusText = (status: TaskStatus): string => {
      const statusMap: Record<TaskStatus, string> = {
        pending: "等待中",
        running: "进行中",
        completed: "已完成",
        failed: "失败",
        cancelled: "已取消",
      };
      return statusMap[status] || "未知";
    };

    const getTaskStatusColor = (status: TaskStatus): string => {
      const colorMap: Record<TaskStatus, string> = {
        pending: "orange",
        running: "blue",
        completed: "green",
        failed: "red",
        cancelled: "gray",
      };
      return colorMap[status] || "gray";
    };

    const publishTransportTask = async () => {
      if (!selectedVehicle.value || !transportGoodsType.value) {
        (window as any).$message?.warning("请选择车辆并填写货物信息");
        return;
      }

      // 检查执行模式
      if (executionMode.value === "backend") {
        publishTransportTaskToBackend();
        return;
      }

      // 检查WebSocket连接状态
      if (!wsClient.value?.isConnected) {
        (window as any).$message?.warning(
          "WebSocket连接未就绪，车辆状态可能无法实时更新"
        );
        // 注意：仍然允许发布任务，但警告用户状态更新可能延迟
      }

      // 验证车辆存在性
      const selectedVehicleInfo = vehicleManager.getVehicleByName(
        selectedVehicle.value
      );
      if (!selectedVehicleInfo) {
        (window as any).$message?.error(`车辆 ${selectedVehicle.value} 不存在`);
        return;
      }

      try {
        const taskData = {
          taskConfig: {
            name: `运输任务_${new Date().toLocaleTimeString()}`,
            type: "transport" as const,
            destinations: transportDestination.value
              ? [
                  {
                    name: "目的地",
                    x: transportDestination.value.x,
                    z: transportDestination.value.y, // 后端使用z坐标
                    stay: 0,
                  },
                ]
              : [],
            intendedVehicle: selectedVehicle.value,
            payload: {
              goods: transportGoodsType.value,
              weight: transportGoodsWeight.value,
            },
          },
        };

        await addTask(taskData);
        // 立即更新车辆状态为"任务中"，提供即时反馈
        vehicleManager.updateVehicleStatus(
          selectedVehicle.value,
          "busy",
          taskData.taskConfig.name
        );
        (window as any).$message?.success("运输任务发布成功");

        // 重置表单
        transportGoodsType.value = "";
        transportGoodsWeight.value = 0;
        transportDestination.value = null;
      } catch (error) {
        console.error("发布运输任务失败:", error);
        (window as any).$message?.error("发布运输任务失败");
      }
    };

    const selectDestinationOnMap = () => {
      // 切换到目标点选择模式
      navMode.value = "goal";
      // 设置运输目的地选择标志
      selectingTransportDestination.value = true;

      // 提示用户点击地图选择目的地
      (window as any).$message?.info("请在地图上点击选择目的地");
    };

    // WebSocket客户端初始化
    const initWebSocketClient = () => {
      try {
        // 创建WebSocket客户端实例，连接到后端服务器
        const client = new WebSocketClient("ws://localhost:8090");
        wsClient.value = client;

        // 设置vehicleManager的WebSocket客户端
        vehicleManager.setWebSocketClient(client);

        // 监听任务更新事件
        client.on("task_updated", (data: any) => {
          console.log("收到任务更新:", data);
          // 更新publishedTasks列表
          if (data.taskId && data.status) {
            const index = publishedTasks.value.findIndex(
              (task) => task.id === data.taskId
            );
            if (index !== -1) {
              publishedTasks.value[index].status = data.status;
              publishedTasks.value = [...publishedTasks.value]; // 触发响应式更新
            }
          }
        });

        // 连接WebSocket
        client.connect();

        console.log("WebSocket客户端已初始化");
      } catch (error) {
        console.error("初始化WebSocket客户端失败:", error);
      }
    };

    // ── 巡检任务管理 ──────────────────────────────
    const patrolTasks = ref<PatrolTask[]>([]);
    const activeTaskId = ref<string | null>(null);
    const showTaskDialog = ref(false);
    const showTaskListDialog = ref(false);
    const taskName = ref("");
    const taskDescription = ref("");
    const currentExecutionId = ref<string | null>(null);

    // 初始化任务管理
    onMounted(() => {
      patrolTasks.value = patrolTaskManager.getTaskList();
      activeTaskId.value = patrolTaskManager.getActiveTaskId();

      // 恢复活跃任务名称
      if (activeTaskId.value) {
        const task = patrolTaskManager.getTask(activeTaskId.value);
        if (task) {
          taskName.value = task.name;
          taskDescription.value = task.description || "";
        }
      }

      // 数据迁移
      migrateOldPatrolData();

      // 初始化车辆列表
      updateAvailableVehicles();

      // 监听车辆状态变化
      vehicleManager.addListener((vehicles) => {
        availableVehicles.value = vehicles;
      });

      // 初始化WebSocket客户端
      initWebSocketClient();
    });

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

    const unsubscribeAllTopics = () => {
      mapSub?.unsubscribe();
      amclSub?.unsubscribe();
      odomSub?.unsubscribe();
      patrolResultSub?.unsubscribe();
      cameraSub?.unsubscribe();
      taskStatusSub?.unsubscribe();
      // 重置订阅变量
      mapSub = null;
      amclSub = null;
      odomSub = null;
      patrolResultSub = null;
      cameraSub = null;
      taskStatusSub = null;
    };

    const disconnect = () => {
      unsubscribeAllTopics();
      ros?.close();
      connected.value = false;
      statusText.value = "未连接";
    };

    // 自动重连逻辑已移除，使用keep-alive保持ROS连接状态
    // 如果需要应用启动时自动重连，可以取消注释以下代码
    /*
    nextTick(() => {
      if (connected.value && rosUrl.value) {
        console.log("检测到上次连接状态，尝试自动重连...");
        statusText.value = "已断开";
        setTimeout(() => {
          toggleConnect();
        }, 500);
      }
    });
    */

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
      odomSub = new ROSLIB.Topic({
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

      // 订阅摄像头图像（使用压缩格式以提高传输效率）
      cameraSub = new ROSLIB.Topic({
        ros,
        name: "/camera/image_raw/compressed",
        messageType: "sensor_msgs/CompressedImage",
      });
      cameraSub.subscribe((msg: any) => {
        try {
          // 将 base64 格式的压缩图像转换为 data URL
          const imageUrl = `data:image/jpeg;base64,${msg.data}`;
          currentImage.value = imageUrl;
        } catch (error) {
          console.error("摄像头图像处理失败:", error);
        }
      });

      // 订阅任务状态更新（后端模式）
      taskStatusSub = new ROSLIB.Topic({
        ros,
        name: "/task_status",
        messageType: "task_msgs/TaskStatus",
      });
      taskStatusSub.subscribe((msg: any) => {
        console.log("收到任务状态更新:", msg);
        // 处理任务状态更新
        // TODO: 根据任务状态更新UI，如任务列表、车辆状态等
        (window as any).$message?.info(
          `任务 ${msg.task_id} 状态: ${msg.status}`
        );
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

        // 检查是否正在选择运输任务目的地
        if (selectingTransportDestination.value) {
          transportDestination.value = {
            x: goal.value.x,
            y: goal.value.y,
          };
          selectingTransportDestination.value = false;
          (window as any).$message?.success("目的地已选择");
        }

        redraw();
      } else if (navMode.value === "pose") {
        robot.value.x = w.x.toFixed(2);
        robot.value.y = w.y.toFixed(2);
        sendInitialPose(w.x, w.y);
        redraw();
      } else if (navMode.value === "task" && taskType.value === "patrol") {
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

    // 发布巡检任务到后端（ROS话题）
    const publishPatrolTaskToBackend = () => {
      if (!ros) {
        (window as any).$message?.error("ROS未连接");
        return;
      }
      if (!selectedVehicle.value) {
        (window as any).$message?.warning("请选择执行车辆");
        return;
      }
      if (patrolPoints.value.length === 0) {
        (window as any).$message?.warning("请添加巡检点");
        return;
      }

      // 创建任务ID
      const taskId = generateTaskId();

      // 构建任务命令消息
      // 注意：这里使用临时的消息结构，需要根据实际的ROS消息类型调整
      const taskCommand = {
        task_id: taskId,
        task_type: "patrol",
        vehicle_name: selectedVehicle.value,
        points: patrolPoints.value.map((pt, idx) => ({
          x: pt.x,
          y: pt.y,
          yaw: (pt.yawDeg * Math.PI) / 180, // 转换为弧度
          order: idx + 1,
          name: `巡检点${idx + 1}`,
        })),
        total_rounds: patrolConfig.value.totalRounds,
        interval_sec: patrolConfig.value.intervalSec,
        created_by: "frontend",
        created_at: { secs: Math.floor(Date.now() / 1000), nsecs: 0 },
      };

      try {
        // 创建ROS话题
        const topic = new ROSLIB.Topic({
          ros,
          name: "/task_command",
          messageType: "task_msgs/TaskCommand", // 需要先定义ROS消息包
        });

        topic.publish(taskCommand);

        // 记录任务开始
        if (activeTaskId.value) {
          currentExecutionId.value = patrolTaskManager.recordExecutionStart(
            activeTaskId.value
          );
        } else {
          // 创建临时任务记录
          const tempTaskId = taskId;
          const task: PatrolTask = {
            id: tempTaskId,
            name: `后端巡检任务_${new Date().toLocaleTimeString()}`,
            points: patrolPoints.value.map((pt, idx) => ({
              x: pt.x,
              y: pt.y,
              yawDeg: pt.yawDeg,
              order: idx + 1,
            })),
            config: { ...patrolConfig.value },
            createdAt: new Date().toISOString(),
            updatedAt: new Date().toISOString(),
            executionCount: 1,
            type: "patrol",
            status: "running",
            assignedVehicle: selectedVehicle.value,
          };
          patrolTaskManager.saveTask(task);
          activeTaskId.value = tempTaskId;
          patrolTaskManager.setActiveTaskId(tempTaskId);
          currentExecutionId.value =
            patrolTaskManager.recordExecutionStart(tempTaskId);
        }

        // 更新巡检状态
        patrolState.value.running = true;
        patrolState.value.waiting = false;
        patrolState.value.done = false;
        patrolState.value.currentRound = 1;
        patrolState.value.currentIdx = 0;

        (window as any).$message?.success("巡检任务已发送到后端执行");
        console.log("巡检任务已发送到后端:", taskCommand);

        // 保存任务状态
        saveCurrentTaskState();
      } catch (error) {
        console.error("发送后端任务失败:", error);
        (window as any).$message?.error("发送后端任务失败");
      }
    };

    // 发布运输任务到后端（ROS话题）
    const publishTransportTaskToBackend = () => {
      if (!ros) {
        (window as any).$message?.error("ROS未连接");
        return;
      }
      if (!selectedVehicle.value || !transportGoodsType.value) {
        (window as any).$message?.warning("请选择车辆并填写货物信息");
        return;
      }
      if (!transportDestination.value) {
        (window as any).$message?.warning("请选择目的地");
        return;
      }

      // 创建任务ID
      const taskId = generateTaskId();

      // 构建任务命令消息
      const taskCommand = {
        task_id: taskId,
        task_type: "transport",
        vehicle_name: selectedVehicle.value,
        destinations: [
          {
            x: transportDestination.value.x,
            y: transportDestination.value.y,
            yaw: 0, // 运输任务默认朝向为0
            order: 1,
            name: "目的地",
          },
        ],
        goods: transportGoodsType.value,
        weight: transportGoodsWeight.value,
        created_by: "frontend",
        created_at: { secs: Math.floor(Date.now() / 1000), nsecs: 0 },
      };

      try {
        // 创建ROS话题
        const topic = new ROSLIB.Topic({
          ros,
          name: "/task_command",
          messageType: "task_msgs/TaskCommand", // 需要先定义ROS消息包
        });

        topic.publish(taskCommand);

        // 立即更新车辆状态为"任务中"，提供即时反馈
        vehicleManager.updateVehicleStatus(
          selectedVehicle.value,
          "busy",
          `运输任务_${taskId}`
        );

        (window as any).$message?.success("运输任务已发送到后端执行");
        console.log("运输任务已发送到后端:", taskCommand);

        // 重置表单
        transportGoodsType.value = "";
        transportGoodsWeight.value = 0;
        transportDestination.value = null;
      } catch (error) {
        console.error("发送后端任务失败:", error);
        (window as any).$message?.error("发送后端任务失败");
      }
    };

    // 开始巡检
    const startPatrol = () => {
      // 新增车辆选择验证
      if (!selectedVehicle.value) {
        (window as any).$message?.warning("请选择执行车辆");
        return;
      }

      // 检查执行模式
      if (executionMode.value === "backend") {
        publishPatrolTaskToBackend();
        return;
      }

      if (patrolPoints.value.length === 0) return;

      // 如果巡检已经完成，重置状态从头开始
      if (patrolState.value.done) {
        patrolState.value = {
          running: false,
          waiting: false,
          done: false,
          currentRound: 1,
          currentIdx: 0,
          countdownSec: 0,
        };
      }

      // 记录任务执行开始（如果还没有执行记录）
      if (!currentExecutionId.value) {
        if (activeTaskId.value) {
          currentExecutionId.value = patrolTaskManager.recordExecutionStart(
            activeTaskId.value
          );
        } else {
          // 如果没有活跃任务，创建一个临时任务
          const tempTaskId = generateTaskId();
          const task: PatrolTask = {
            id: tempTaskId,
            name: `临时任务_${new Date().toLocaleTimeString()}`,
            points: patrolPoints.value.map((pt, idx) => ({
              x: pt.x,
              y: pt.y,
              yawDeg: pt.yawDeg,
              order: idx + 1,
            })),
            config: { ...patrolConfig.value },
            createdAt: new Date().toISOString(),
            updatedAt: new Date().toISOString(),
            executionCount: 1,
            type: "patrol",
            status: "running",
            assignedVehicle: selectedVehicle.value,
          };
          patrolTaskManager.saveTask(task);
          activeTaskId.value = tempTaskId;
          patrolTaskManager.setActiveTaskId(tempTaskId);
          currentExecutionId.value =
            patrolTaskManager.recordExecutionStart(tempTaskId);
        }
      }

      // 检查当前巡检进度，决定从哪个点开始
      let startIdx = patrolState.value.currentIdx;
      let startRound = patrolState.value.currentRound;

      // 如果当前索引超出范围（一轮已完成），开始下一轮
      if (startIdx >= patrolPoints.value.length) {
        if (startRound >= patrolConfig.value.totalRounds) {
          // 所有轮次都已完成，标记为完成
          patrolState.value.done = true;
          patrolState.value.running = false;
          (window as any).$message?.warning(
            "巡检任务已完成，请重置任务重新开始"
          );
          return;
        } else {
          // 开始下一轮
          startRound += 1;
          startIdx = 0;
          patrolState.value.currentRound = startRound;
          patrolState.value.currentIdx = startIdx;
        }
      }

      // 更新巡检状态
      patrolState.value.running = true;
      patrolState.value.waiting = false;
      patrolState.value.countdownSec = 0;

      // 发送目标到当前点
      sendPatrolGoal(patrolPoints.value[startIdx]);
      redraw();
      console.log(`巡检继续：第${startRound}轮，第${startIdx + 1}个点`);
      // 保存开始巡检的状态
      saveCurrentTaskState();
    };

    // 保存快照（优先上传到服务器，失败则本地下载）
    const saveSnapshot = async (
      imageData: string,
      round: number,
      pointIdx: number,
      point: any
    ) => {
      const timestamp = new Date().toISOString().replace(/[:.]/g, "-");
      const filename = `patrol_round${round}_point${
        pointIdx + 1
      }_${timestamp}.jpg`;

      // 首先尝试保存到服务器
      try {
        // 创建包含图片数据的日志条目
        const logEntryWithImage = {
          timestamp: new Date().toISOString(),
          round: round,
          pointIndex: pointIdx,
          point: point,
          imageSaved: true,
          imageFilename: filename,
          imageData: imageData, // 包含完整前缀的base64数据
          robotPosition: {
            x: robot.value.x,
            y: robot.value.y,
            yaw: robot.value.yaw,
          },
        };

        // 保存到服务器
        await patrolLogsApi.savePatrolLog(logEntryWithImage);
        console.log(`快照已上传到服务器: ${filename}`);

        // 同时保存精简版到localStorage（不含图片数据）
        const logEntryWithoutImage = {
          timestamp: logEntryWithImage.timestamp,
          round: round,
          pointIndex: pointIdx,
          point: point,
          imageSaved: true,
          imageFilename: filename,
          robotPosition: logEntryWithImage.robotPosition,
        };
        const logs = JSON.parse(localStorage.getItem("patrolLogs") || "[]");
        logs.push(logEntryWithoutImage);
        localStorage.setItem("patrolLogs", JSON.stringify(logs));
        patrolLogs.value = logs;

        // 返回文件名，不触发本地下载
        return filename;
      } catch (error) {
        console.warn("服务器保存失败，降级到本地下载:", error);

        // 触发本地下载
        const link = document.createElement("a");
        link.href = imageData;
        link.download = filename;
        document.body.appendChild(link);
        link.click();
        document.body.removeChild(link);

        // 保存日志条目到localStorage
        const logEntry = {
          timestamp: new Date().toISOString(),
          round: round,
          pointIndex: pointIdx,
          point: point,
          imageSaved: true,
          imageFilename: filename,
          robotPosition: {
            x: robot.value.x,
            y: robot.value.y,
            yaw: robot.value.yaw,
          },
        };
        const logs = JSON.parse(localStorage.getItem("patrolLogs") || "[]");
        logs.push(logEntry);
        localStorage.setItem("patrolLogs", JSON.stringify(logs));
        patrolLogs.value = logs;

        console.log(`快照已保存到本地: ${filename}`);
        return filename;
      }
    };

    // 保存巡检日志（优先保存到服务器，失败则使用localStorage）
    const savePatrolLog = async (logEntry: any) => {
      // 增强日志条目，添加任务相关信息
      const enhancedLog = {
        ...logEntry,
        taskId: activeTaskId.value || null,
        executionId: currentExecutionId.value || null,
        taskName: taskName.value || null,
      };

      try {
        // 首先尝试保存到服务器
        await patrolLogsApi.savePatrolLog(enhancedLog);
        console.log("巡检日志已保存到服务器:", enhancedLog);

        // 同时也在localStorage中保存一份副本（用于离线查看）
        const logs = JSON.parse(localStorage.getItem("patrolLogs") || "[]");
        logs.push(enhancedLog);
        localStorage.setItem("patrolLogs", JSON.stringify(logs));
        patrolLogs.value = logs;
      } catch (error) {
        console.warn("服务器保存失败，降级到localStorage:", error);

        // 降级方案：保存到localStorage
        const logs = JSON.parse(localStorage.getItem("patrolLogs") || "[]");
        logs.push(enhancedLog);
        localStorage.setItem("patrolLogs", JSON.stringify(logs));
        patrolLogs.value = logs;

        console.log("巡检日志已保存到localStorage:", enhancedLog);
      }
    };

    // 导出巡检日志
    const exportPatrolLogs = async () => {
      try {
        // 首先尝试从服务器获取日志
        const serverLogs = await patrolLogsApi.getPatrolLogs();
        if (
          serverLogs.success &&
          serverLogs.logs &&
          serverLogs.logs.length > 0
        ) {
          // 获取所有日志的完整数据
          const fullLogs = [];
          for (const logSummary of serverLogs.logs) {
            try {
              const logDetail = await patrolLogsApi.getPatrolLog(
                logSummary.filename
              );
              if (logDetail.success) {
                fullLogs.push(logDetail.log);
              }
            } catch (e) {
              console.warn(`获取日志详情失败 ${logSummary.filename}:`, e);
            }
          }

          if (fullLogs.length > 0) {
            // 使用patrolLogsApi的导出功能
            patrolLogsApi.exportLogsToFile(fullLogs);
            (window as any).$message?.success(
              `已从服务器导出 ${fullLogs.length} 条日志`
            );
            return;
          }
        }

        // 降级方案：从localStorage导出
        const localLogs = JSON.parse(
          localStorage.getItem("patrolLogs") || "[]"
        );
        if (localLogs.length === 0) {
          (window as any).$message?.warning("暂无巡检日志");
          return;
        }

        patrolLogsApi.exportLogsToFile(localLogs);
        (window as any).$message?.success(
          `已从本地导出 ${localLogs.length} 条日志`
        );
      } catch (error) {
        console.error("导出日志失败:", error);
        // 最终降级：从localStorage导出
        const localLogs = JSON.parse(
          localStorage.getItem("patrolLogs") || "[]"
        );
        if (localLogs.length === 0) {
          (window as any).$message?.warning("暂无巡检日志");
          return;
        }

        patrolLogsApi.exportLogsToFile(localLogs);
        (window as any).$message?.success(
          `已从本地导出 ${localLogs.length} 条日志`
        );
      }
    };

    // 清空巡检日志
    const clearPatrolLogs = () => {
      // 确认对话框
      if (
        !confirm(
          "确定要清空本地巡检日志吗？\n\n注意：服务器上的日志文件不会被删除，需要手动清理public/log目录。"
        )
      ) {
        return;
      }

      localStorage.removeItem("patrolLogs");
      patrolLogs.value = [];
      (window as any).$message?.success("本地巡检日志已清空");
    };

    // 到达一个任务点后的处理
    const onPatrolPointReached = () => {
      const state = patrolState.value;
      const currentPoint = patrolPoints.value[state.currentIdx];
      const nextIdx = state.currentIdx + 1;

      // 🔥 保存当前点的快照和日志
      if (currentImage.value && currentPoint) {
        // 保存快照（包含完整日志数据）
        saveSnapshot(
          currentImage.value,
          state.currentRound,
          state.currentIdx,
          currentPoint
        );
        // 注意：saveSnapshot函数会同时保存日志到服务器和localStorage
      } else if (currentPoint) {
        // 即使没有图像也保存日志
        const logEntry = {
          timestamp: new Date().toISOString(),
          round: state.currentRound,
          pointIndex: state.currentIdx,
          point: currentPoint,
          imageSaved: false,
          robotPosition: {
            x: robot.value.x,
            y: robot.value.y,
            yaw: robot.value.yaw,
          },
        };
        savePatrolLog(logEntry);
      }

      if (nextIdx < patrolPoints.value.length) {
        // 本轮还有下一个点
        state.currentIdx = nextIdx;
        // 保存状态更新
        saveCurrentTaskState();
        sendPatrolGoal(patrolPoints.value[nextIdx]);
        redraw();
      } else {
        // 本轮结束
        if (state.currentRound >= patrolConfig.value.totalRounds) {
          // 全部轮次完成
          state.running = false;
          state.done = true;
          (window as any).$message?.success("巡检任务完成！");

          // 更新执行状态为已完成
          if (currentExecutionId.value) {
            patrolTaskManager.updateExecutionStatus(
              currentExecutionId.value,
              "completed"
            );
            currentExecutionId.value = null;
          }

          // 保存最终状态
          saveCurrentTaskState();
          redraw();
        } else {
          // 还有下一轮，等待间隔
          state.running = false;
          state.waiting = true;
          state.countdownSec = patrolConfig.value.intervalSec;
          // 保存等待状态
          saveCurrentTaskState();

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
            // 保存新一轮开始的状态
            saveCurrentTaskState();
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

      // 更新执行状态为已取消
      if (currentExecutionId.value) {
        patrolTaskManager.updateExecutionStatus(
          currentExecutionId.value,
          "cancelled"
        );
        currentExecutionId.value = null;
      }

      // 保存停止后的状态
      saveCurrentTaskState();
      redraw();
    };

    // 删除任务点
    const removePatrolPoint = (idx: number) => {
      patrolPoints.value.splice(idx, 1);
      redraw();
    };

    // 清空所有巡检点
    const clearPatrolPoints = () => {
      if (patrolPoints.value.length === 0) return;
      if (!confirm(`确定要清空 ${patrolPoints.value.length} 个巡检点吗？`)) {
        return;
      }
      patrolPoints.value = [];
      // 重置巡检状态
      patrolState.value = {
        running: false,
        waiting: false,
        done: false,
        currentRound: 1,
        currentIdx: 0,
        countdownSec: 0,
      };
      // 清除任务特定的状态存储
      if (activeTaskId.value) {
        const taskStateKey = `patrol_taskstate_${activeTaskId.value}`;
        localStorage.removeItem(taskStateKey);
      }
      activeTaskId.value = null;
      patrolTaskManager.setActiveTaskId(null);
      // 清除当前任务状态
      patrolTaskManager.clearCurrentTaskState();
      redraw();
      (window as any).$message?.success("巡检点已清空");
    };

    // 保存巡检任务
    const savePatrolTask = async () => {
      if (!taskName.value.trim()) {
        (window as any).$message?.warning("请输入任务名称");
        return;
      }

      if (patrolPoints.value.length === 0) {
        (window as any).$message?.warning("请先添加巡检点");
        return;
      }

      const taskId = activeTaskId.value || generateTaskId();
      const task: PatrolTask = {
        id: taskId,
        name: taskName.value.trim(),
        description: taskDescription.value.trim() || undefined,
        points: patrolPoints.value.map((pt, idx) => ({
          x: pt.x,
          y: pt.y,
          yawDeg: pt.yawDeg,
          order: idx + 1,
        })),
        config: { ...patrolConfig.value },
        createdAt: activeTaskId.value
          ? patrolTaskManager.getTask(taskId)?.createdAt ||
            new Date().toISOString()
          : new Date().toISOString(),
        updatedAt: new Date().toISOString(),
        executionCount: activeTaskId.value
          ? patrolTaskManager.getTask(taskId)?.executionCount || 0
          : 0,
        type: "patrol",
        status: "pending",
      };

      try {
        await patrolTaskManager.saveTask(task);
        patrolTasks.value = patrolTaskManager.getTaskList();
        activeTaskId.value = task.id;
        patrolTaskManager.setActiveTaskId(task.id);

        (window as any).$message?.success(`任务"${task.name}"已保存`);
        showTaskDialog.value = false;
        // 不清除taskName和taskDescription，以便继续编辑
      } catch (error) {
        console.error("保存任务失败:", error);
        (window as any).$message?.error("保存任务失败");
      }
    };

    // 加载巡检任务
    const loadPatrolTask = async (taskId: string) => {
      const task = patrolTaskManager.getTask(taskId);
      if (!task) {
        (window as any).$message?.warning("任务不存在");
        return;
      }

      patrolPoints.value = task.points.map((pt) => ({
        x: pt.x,
        y: pt.y,
        yawDeg: pt.yawDeg,
      }));

      patrolConfig.value = { ...task.config };
      activeTaskId.value = task.id;
      patrolTaskManager.setActiveTaskId(task.id);

      // 重置巡检状态（新任务从头开始）
      patrolState.value = {
        running: false,
        waiting: false,
        done: false,
        currentRound: 1,
        currentIdx: 0,
        countdownSec: 0,
      };

      // 更新任务名称显示
      taskName.value = task.name;
      taskDescription.value = task.description || "";

      redraw();
      (window as any).$message?.success(`已加载任务"${task.name}"`);
      showTaskListDialog.value = false;
    };

    // 删除任务
    const deleteTask = async (taskId: string) => {
      if (!confirm("确定要删除这个任务吗？此操作不可恢复。")) {
        return;
      }

      try {
        await patrolTaskManager.deleteTask(taskId);
        patrolTasks.value = patrolTaskManager.getTaskList();

        // 清理任务特定的状态存储
        const taskStateKey = `patrol_taskstate_${taskId}`;
        localStorage.removeItem(taskStateKey);

        // 如果删除的是当前活跃任务，清空活跃任务
        if (activeTaskId.value === taskId) {
          activeTaskId.value = null;
          patrolTaskManager.setActiveTaskId(null);
          taskName.value = "";
          taskDescription.value = "";
          patrolPoints.value = [];
          redraw();
        }

        (window as any).$message?.success("任务已删除");
      } catch (error) {
        console.error("删除任务失败:", error);
        (window as any).$message?.error("删除任务失败");
      }
    };

    // 重命名任务
    const renameTask = async (task: PatrolTask) => {
      const newName = prompt("请输入新的任务名称：", task.name);
      if (!newName || newName.trim() === "") return;

      task.name = newName.trim();
      task.updatedAt = new Date().toISOString();

      try {
        await patrolTaskManager.saveTask(task);
        patrolTasks.value = patrolTaskManager.getTaskList();

        // 如果是当前活跃任务，更新显示
        if (activeTaskId.value === task.id) {
          taskName.value = task.name;
        }

        (window as any).$message?.success("任务已重命名");
      } catch (error) {
        console.error("重命名任务失败:", error);
        (window as any).$message?.error("重命名任务失败");
      }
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

    // 保存当前任务状态
    const saveCurrentTaskState = () => {
      if (patrolPoints.value.length > 0) {
        const taskState = {
          points: patrolPoints.value,
          config: patrolConfig.value,
          state: patrolState.value,
          activeTaskId: activeTaskId.value,
          timestamp: new Date().toISOString(),
        };

        // 保存到任务特定的存储（如果有关联任务）
        if (activeTaskId.value) {
          const taskKey = `patrol_taskstate_${activeTaskId.value}`;
          localStorage.setItem(taskKey, JSON.stringify(taskState));
          console.log(`巡检任务状态已保存到任务: ${activeTaskId.value}`);
        }

        // 同时保存到全局存储（向后兼容）
        patrolTaskManager.saveCurrentTaskState(taskState);
      }
    };

    // 恢复任务状态
    const restoreTaskState = () => {
      let savedState = null;
      let savedFromTask = false;

      // 首先尝试从全局存储获取activeTaskId
      const globalState = patrolTaskManager.getCurrentTaskState();
      if (globalState && globalState.activeTaskId) {
        // 尝试从任务特定存储恢复
        const taskKey = `patrol_taskstate_${globalState.activeTaskId}`;
        const taskStateData = localStorage.getItem(taskKey);
        if (taskStateData) {
          try {
            savedState = JSON.parse(taskStateData);
            savedFromTask = true;
            console.log(`从任务特定存储恢复状态: ${globalState.activeTaskId}`);
          } catch (error) {
            console.error("解析任务特定状态失败:", error);
          }
        }
      }

      // 如果没有从任务特定存储恢复，使用全局存储
      if (!savedState && globalState) {
        savedState = globalState;
        console.log("从全局存储恢复状态");
      }

      if (savedState) {
        try {
          patrolPoints.value = savedState.points || [];
          patrolConfig.value = savedState.config || {
            totalRounds: 1,
            intervalSec: 10,
          };
          patrolState.value = savedState.state || {
            running: false,
            waiting: false,
            done: false,
            currentRound: 1,
            currentIdx: 0,
            countdownSec: 0,
          };
          activeTaskId.value = savedState.activeTaskId || null;

          // 重新绘制地图
          redraw();
          console.log("巡检任务状态已恢复");
        } catch (error) {
          console.error("恢复任务状态失败:", error);
        }
      }
    };

    // 数据迁移：从旧格式迁移到新格式
    const migrateOldPatrolData = () => {
      // 检查是否有旧格式的巡检点数据
      const oldPoints = localStorage.getItem("patrol_points");
      if (oldPoints) {
        try {
          const points = JSON.parse(oldPoints);
          if (Array.isArray(points) && points.length > 0) {
            // 转换为新格式并保存为任务
            const taskId = generateTaskId();
            const task: PatrolTask = {
              id: taskId,
              name: "迁移的巡检任务",
              points: points.map((pt: any, idx: number) => ({
                x: pt.x,
                y: pt.y,
                yawDeg: pt.yawDeg || 0,
                order: idx + 1,
              })),
              config: {
                totalRounds: 1,
                intervalSec: 10,
              },
              createdAt: new Date().toISOString(),
              updatedAt: new Date().toISOString(),
              executionCount: 0,
              type: "patrol",
              status: "pending",
            };

            patrolTaskManager.saveTask(task);
            localStorage.removeItem("patrol_points");
            console.log("已迁移旧版巡检数据");
          }
        } catch (error) {
          console.error("迁移旧版巡检数据失败:", error);
        }
      }
    };

    onDeactivated(() => {
      // 组件被缓存时，取消所有话题订阅以减少资源消耗，但保持ROS WebSocket连接
      console.log("RosMapView组件被缓存，保存任务状态...");
      // 保存当前巡检任务状态
      saveCurrentTaskState();
      stopCmd(); // 停止速度控制
      stopPatrol(); // 停止巡检
      unsubscribeAllTopics(); // 取消所有话题订阅
      // 注意：这里不断开ROS WebSocket连接，保持连接状态
    });

    onActivated(() => {
      // 组件从缓存恢复时，重新订阅话题
      console.log("RosMapView组件从缓存恢复，恢复任务状态...");
      // 恢复巡检任务状态
      restoreTaskState();
      // 如果ROS连接还存在，重新初始化话题
      if (ros && connected.value) {
        statusText.value = "已连接";
        initTopics();
      }
    });

    onUnmounted(() => {
      // 组件真正销毁时才断开ROS连接
      console.log("RosMapView组件被销毁，断开ROS连接...");
      stopCmd();
      stopPatrol(); // ← 加这行
      mapSub?.unsubscribe();
      amclSub?.unsubscribe();
      odomSub?.unsubscribe();
      patrolResultSub?.unsubscribe(); // ← 加这行
      cameraSub?.unsubscribe();
      ros?.close();
      connected.value = false;

      // 关闭WebSocket客户端
      if (wsClient.value) {
        // WebSocketClient类可能有disconnect方法，这里假设有关闭方法
        // 实际实现可能需要根据WebSocketClient的API调整
        console.log("关闭WebSocket客户端");
      }

      // 确保状态保存到localStorage
      try {
        localStorage.setItem("rosConnectionStatus", "false");
      } catch (error) {
        console.warn("无法保存ROS连接状态:", error);
      }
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
      currentImage,
      patrolLogs,
      saveSnapshot: (imageData: string, round: number, pointIdx: number) => {
        const point = patrolPoints.value[pointIdx];
        return saveSnapshot(imageData, round, pointIdx, point);
      },
      exportPatrolLogs,
      clearPatrolLogs,

      // 任务发布
      taskType,
      executionMode,
      selectedVehicle,
      availableVehicles,
      transportGoodsType,
      transportGoodsWeight,
      transportDestination,
      publishedTasks,
      getVehicleStatusText,
      getTaskStatusText,
      getTaskStatusColor,
      publishTransportTask,
      selectDestinationOnMap,

      // 巡检任务管理
      patrolTasks,
      activeTaskId,
      showTaskDialog,
      showTaskListDialog,
      taskName,
      taskDescription,
      savePatrolTask,
      loadPatrolTask,
      deleteTask,
      renameTask,
      clearPatrolPoints,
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

// 运输任务配置样式
.transport-config {
  margin-top: 12px;
  padding-top: 12px;
  border-top: 1px solid #eee;
}

// 任务状态面板样式
.task-status-panel {
  margin-top: 12px;
  padding: 12px;
  background: #f9f9f9;
  border-radius: 6px;

  .panel-title {
    font-size: 14px;
    font-weight: 600;
    margin-bottom: 8px;
  }
}

.task-status-item {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 6px 0;
  border-bottom: 1px solid #eee;

  &:last-child {
    border-bottom: none;
  }
}
</style>
