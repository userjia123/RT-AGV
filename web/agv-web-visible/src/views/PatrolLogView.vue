<template>
  <div class="patrol-log-view">
    <!-- 标题和工具栏 -->
    <div class="header">
      <h1>巡检日志查看</h1>
      <div class="toolbar">
        <a-space size="large">
          <!-- 日期选择器 -->
          <div class="date-selector">
            <span style="margin-right: 8px">选择日期:</span>
            <a-date-picker
              v-model="selectedDate"
              format="YYYY-MM-DD"
              value-format="YYYY-MM-DD"
              placeholder="请选择日期"
              @change="handleDateChange"
              :disabled-date="
                (current) => current && current.valueOf() > Date.now()
              "
            />
            <a-button
              type="outline"
              @click="resetDate"
              :disabled="!selectedDate"
              style="margin-left: 8px"
            >
              重置
            </a-button>
          </div>

          <!-- 刷新按钮 -->
          <a-button type="primary" @click="loadLogs" :loading="loading">
            <template #icon>
              <icon-refresh />
            </template>
            刷新
          </a-button>
        </a-space>
      </div>
    </div>

    <!-- 日期列表（如果有多个日期） -->
    <div v-if="availableDates.length > 0" class="date-list">
      <a-space wrap>
        <span style="color: #666; font-size: 14px">最近日期:</span>
        <a-tag
          v-for="date in availableDates.slice(0, 10)"
          :key="date"
          :color="date === selectedDate ? 'blue' : 'default'"
          @click="selectDate(date)"
          style="cursor: pointer"
        >
          {{ date }}
        </a-tag>
        <a-tag v-if="availableDates.length > 10" color="gray">
          +{{ availableDates.length - 10 }} 更多
        </a-tag>
      </a-space>
    </div>

    <!-- 日志列表 -->
    <div class="log-list-container">
      <a-alert
        v-if="errorMessage"
        type="error"
        :message="errorMessage"
        show-icon
        style="margin-bottom: 16px"
      />

      <a-empty
        v-if="!loading && filteredLogs.length === 0"
        description="暂无巡检日志"
      />

      <div v-else class="log-list">
        <a-table
          :data="filteredLogs"
          :loading="loading"
          :pagination="pagination"
          @page-change="handlePageChange"
        >
          <template #columns>
            <a-table-column title="日志文件" data-index="filename" :width="200">
              <template #cell="{ record }">
                <a-tooltip :content="record.filename">
                  <span
                    >{{ record.filename.substring(0, 30)
                    }}{{ record.filename.length > 30 ? "..." : "" }}</span
                  >
                </a-tooltip>
              </template>
            </a-table-column>

            <a-table-column title="日期" data-index="date" :width="120">
              <template #cell="{ record }">
                <a-tag color="blue">{{ record.date }}</a-tag>
              </template>
            </a-table-column>

            <a-table-column title="时间" data-index="timestamp" :width="180">
              <template #cell="{ record }">
                {{ formatDateTime(record.timestamp) }}
              </template>
            </a-table-column>

            <a-table-column
              title="巡检点数"
              data-index="pointsCount"
              :width="100"
            >
              <template #cell="{ record }">
                <span>{{ record.pointsCount }}</span>
              </template>
            </a-table-column>

            <a-table-column
              title="日志条目"
              data-index="logsCount"
              :width="100"
            >
              <template #cell="{ record }">
                <span>{{ record.logsCount }}</span>
              </template>
            </a-table-column>

            <a-table-column
              title="图片数"
              data-index="imagesCount"
              :width="100"
            >
              <template #cell="{ record }">
                <a-tag v-if="record.imagesCount > 0" color="green">
                  {{ record.imagesCount }}
                </a-tag>
                <span v-else>0</span>
              </template>
            </a-table-column>

            <a-table-column title="操作" :width="200" fixed="right">
              <template #cell="{ record }">
                <a-space>
                  <a-button
                    type="text"
                    size="small"
                    @click="viewLogDetail(record)"
                  >
                    查看详情
                  </a-button>
                  <a-button
                    type="text"
                    size="small"
                    status="danger"
                    @click="deleteLog(record)"
                  >
                    删除
                  </a-button>
                </a-space>
              </template>
            </a-table-column>
          </template>
        </a-table>
      </div>
    </div>

    <!-- 日志详情模态框 -->
    <a-modal
      v-model:visible="detailModalVisible"
      :title="
        selectedLog ? `巡检日志详情 - ${selectedLog.filename}` : '日志详情'
      "
      width="80%"
      :footer="false"
      :mask-closable="false"
    >
      <div v-if="selectedLogDetail" class="log-detail">
        <!-- 基本信息 -->
        <div class="detail-section">
          <h3>基本信息</h3>
          <a-descriptions :column="2" bordered>
            <a-descriptions-item label="日志文件">
              {{ selectedLogDetail.filename }}
            </a-descriptions-item>
            <a-descriptions-item label="巡检日期">
              {{ selectedLogDetail.date }}
            </a-descriptions-item>
            <a-descriptions-item label="创建时间">
              {{ formatDateTime(selectedLogDetail.timestamp) }}
            </a-descriptions-item>
            <a-descriptions-item label="巡检轮次">
              {{ selectedLogDetail.summary?.totalRounds || "未知" }}
            </a-descriptions-item>
            <a-descriptions-item label="任务点数">
              {{ selectedLogDetail.summary?.totalPoints || "未知" }}
            </a-descriptions-item>
            <a-descriptions-item label="已完成轮次">
              {{ selectedLogDetail.summary?.completedRounds || "未知" }}
            </a-descriptions-item>
          </a-descriptions>
        </div>

        <!-- 巡检点列表 -->
        <div
          v-if="selectedLogDetail.points && selectedLogDetail.points.length > 0"
          class="detail-section"
        >
          <h3>巡检点位 ({{ selectedLogDetail.points.length }})</h3>
          <a-table
            :data="selectedLogDetail.points"
            :pagination="{ pageSize: 5 }"
          >
            <template #columns>
              <a-table-column title="序号" data-index="index" :width="80">
                <template #cell="{ rowIndex }">
                  {{ rowIndex + 1 }}
                </template>
              </a-table-column>
              <a-table-column title="X坐标" data-index="x" :width="120">
                <template #cell="{ record }">
                  {{ record.x.toFixed(2) }}
                </template>
              </a-table-column>
              <a-table-column title="Y坐标" data-index="y" :width="120">
                <template #cell="{ record }">
                  {{ record.y.toFixed(2) }}
                </template>
              </a-table-column>
              <a-table-column title="朝向 (°)" data-index="yawDeg" :width="120">
                <template #cell="{ record }">
                  {{ record.yawDeg }}
                </template>
              </a-table-column>
            </template>
          </a-table>
        </div>

        <!-- 巡检日志条目 -->
        <div
          v-if="selectedLogDetail.logs && selectedLogDetail.logs.length > 0"
          class="detail-section"
        >
          <h3>巡检记录 ({{ selectedLogDetail.logs.length }} 条)</h3>
          <div
            v-for="(logEntry, index) in selectedLogDetail.logs"
            :key="index"
            class="log-entry"
          >
            <a-card size="small" style="margin-bottom: 12px">
              <template #title>
                <div
                  style="
                    display: flex;
                    justify-content: space-between;
                    align-items: center;
                  "
                >
                  <span>
                    第 {{ logEntry.round }} 轮 - 点
                    {{ logEntry.pointIndex + 1 }}
                    <span
                      style="color: #666; font-size: 12px; margin-left: 8px"
                    >
                      {{ formatDateTime(logEntry.timestamp) }}
                    </span>
                  </span>
                  <a-tag v-if="logEntry.imageSaved" color="green">
                    已保存图片
                  </a-tag>
                  <a-tag v-else color="gray"> 无图片 </a-tag>
                </div>
              </template>

              <div class="log-entry-content">
                <div
                  style="
                    display: grid;
                    grid-template-columns: 1fr 1fr;
                    gap: 16px;
                  "
                >
                  <div>
                    <h4>点位信息</h4>
                    <div style="font-size: 13px; color: #666">
                      <div>
                        坐标: ({{ logEntry.point?.x?.toFixed(2) }},
                        {{ logEntry.point?.y?.toFixed(2) }})
                      </div>
                      <div>朝向: {{ logEntry.point?.yawDeg }}°</div>
                    </div>
                  </div>

                  <div>
                    <h4>机器人位置</h4>
                    <div style="font-size: 13px; color: #666">
                      <div>
                        坐标: ({{ logEntry.robotPosition?.x }},
                        {{ logEntry.robotPosition?.y }})
                      </div>
                      <div>朝向: {{ logEntry.robotPosition?.yaw }}°</div>
                    </div>
                  </div>
                </div>

                <!-- 图片显示 -->
                <div
                  v-if="logEntry.imageSaved && logEntry.imageFilename"
                  class="image-section"
                >
                  <h4>快照图片</h4>
                  <div class="image-container">
                    <img
                      :src="
                        getImageUrl(
                          selectedLogDetail.date,
                          logEntry.imageFilename
                        )
                      "
                      :alt="logEntry.imageFilename"
                      @click="
                        viewFullImage(
                          selectedLogDetail.date,
                          logEntry.imageFilename
                        )
                      "
                      style="
                        max-width: 300px;
                        max-height: 200px;
                        cursor: pointer;
                        border-radius: 4px;
                        border: 1px solid #eee;
                      "
                    />
                    <div style="margin-top: 8px; font-size: 12px; color: #666">
                      {{ logEntry.imageFilename }}
                    </div>
                  </div>
                </div>
              </div>
            </a-card>
          </div>
        </div>
      </div>

      <div v-else-if="loadingDetail" style="text-align: center; padding: 40px">
        <a-spin tip="加载日志详情..." />
      </div>
    </a-modal>

    <!-- 图片查看模态框 -->
    <a-modal
      v-model:visible="imageModalVisible"
      :title="currentImageInfo.filename || '快照图片'"
      width="60%"
      :footer="false"
      :mask-closable="true"
      @cancel="closeImageModal"
    >
      <div v-if="currentImageInfo.url" style="text-align: center">
        <img
          :src="currentImageInfo.url"
          :alt="currentImageInfo.filename"
          style="max-width: 100%; max-height: 70vh; border-radius: 4px"
        />
        <div style="margin-top: 16px; font-size: 14px; color: #666">
          拍摄时间:
          {{
            currentImageInfo.timestamp
              ? formatDateTime(currentImageInfo.timestamp)
              : "未知"
          }}
        </div>
      </div>
      <div v-else style="text-align: center; padding: 40px">
        <a-empty description="图片加载失败或不存在" />
      </div>
    </a-modal>
  </div>
</template>

<script lang="ts" setup>
import { ref, onMounted, computed } from "vue";
import { Message } from "@arco-design/web-vue";
import { IconRefresh } from "@arco-design/web-vue/es/icon";
import patrolLogsApi from "@/api/patrolLogs.js";

// 响应式数据
const selectedDate = ref<string | null>(null);
const availableDates = ref<string[]>([]);
const logs = ref<any[]>([]);
const filteredLogs = ref<any[]>([]);
const loading = ref(false);
const loadingDetail = ref(false);
const errorMessage = ref<string | null>(null);

// 模态框状态
const detailModalVisible = ref(false);
const selectedLog = ref<any>(null);
const selectedLogDetail = ref<any>(null);
const imageModalVisible = ref(false);
const currentImageInfo = ref({
  url: "",
  filename: "",
  timestamp: "",
});

// 分页配置
const pagination = ref({
  current: 1,
  pageSize: 10,
  total: 0,
});

// 计算属性
const computedFilteredLogs = computed(() => {
  if (!selectedDate.value) {
    return logs.value;
  }
  return logs.value.filter((log) => log.date === selectedDate.value);
});

// 格式化日期时间
const formatDateTime = (timestamp: string) => {
  if (!timestamp) return "未知";
  const date = new Date(timestamp);
  return date.toLocaleString("zh-CN", {
    year: "numeric",
    month: "2-digit",
    day: "2-digit",
    hour: "2-digit",
    minute: "2-digit",
    second: "2-digit",
  });
};

// 获取图片URL
const getImageUrl = (date: string, filename: string) => {
  return patrolLogsApi.getPatrolImageUrl(date, filename);
};

// 加载可用日期
const loadAvailableDates = async () => {
  try {
    const result = await patrolLogsApi.getPatrolDates();
    if (result.success) {
      availableDates.value = result.dates;
    } else {
      console.error("获取日期列表失败:", result.message);
      availableDates.value = [];
    }
  } catch (error) {
    console.error("获取日期列表异常:", error);
    availableDates.value = [];
  }
};

// 加载日志列表
const loadLogs = async () => {
  loading.value = true;
  errorMessage.value = null;

  try {
    const result = await patrolLogsApi.getPatrolLogs(
      selectedDate.value || undefined
    );
    if (result.success) {
      logs.value = result.logs || [];
      filteredLogs.value = computedFilteredLogs.value;
      pagination.value.total = filteredLogs.value.length;
      pagination.value.current = 1;
    } else {
      errorMessage.value = `加载日志失败: ${result.message}`;
      Message.error(`加载日志失败: ${result.message}`);
    }
  } catch (error: any) {
    console.error("加载日志异常:", error);
    errorMessage.value = `网络错误: ${error.message}`;
    Message.error(`网络错误: ${error.message}`);
  } finally {
    loading.value = false;
  }
};

// 日期变更处理
const handleDateChange = (date: string | null) => {
  selectedDate.value = date;
  filterLogsByDate();
};

// 重置日期
const resetDate = () => {
  selectedDate.value = null;
  filterLogsByDate();
};

// 选择日期标签
const selectDate = (date: string) => {
  selectedDate.value = date;
  filterLogsByDate();
};

// 按日期筛选日志
const filterLogsByDate = () => {
  filteredLogs.value = computedFilteredLogs.value;
  pagination.value.total = filteredLogs.value.length;
  pagination.value.current = 1;
};

// 分页变更处理
const handlePageChange = (page: number) => {
  pagination.value.current = page;
};

// 查看日志详情
const viewLogDetail = async (log: any) => {
  selectedLog.value = log;
  selectedLogDetail.value = null;
  detailModalVisible.value = true;
  loadingDetail.value = true;

  try {
    const result = await patrolLogsApi.getPatrolLog(log.filename);
    if (result.success && result.log) {
      selectedLogDetail.value = {
        ...result.log,
        filename: log.filename,
        date: log.date,
      };
    } else {
      Message.error(`获取日志详情失败: ${result.message || "未知错误"}`);
    }
  } catch (error: any) {
    console.error("获取日志详情异常:", error);
    Message.error(`获取日志详情失败: ${error.message}`);
  } finally {
    loadingDetail.value = false;
  }
};

// 删除日志
const deleteLog = async (log: any) => {
  // 这里可以添加删除功能，但目前只是提示
  Message.warning("删除功能尚未实现，如需删除请手动清理 public/log 目录");
};

// 查看完整图片
const viewFullImage = (date: string, filename: string) => {
  currentImageInfo.value = {
    url: getImageUrl(date, filename),
    filename: filename,
    timestamp: "",
  };
  imageModalVisible.value = true;
};

// 关闭图片模态框
const closeImageModal = () => {
  imageModalVisible.value = false;
  currentImageInfo.value = {
    url: "",
    filename: "",
    timestamp: "",
  };
};

// 初始化
onMounted(async () => {
  await loadAvailableDates();
  await loadLogs();
});
</script>

<style scoped lang="less">
.patrol-log-view {
  padding: 20px;
  height: 100%;
  display: flex;
  flex-direction: column;

  .header {
    margin-bottom: 20px;

    h1 {
      margin: 0 0 16px 0;
      color: #1d2129;
      font-size: 24px;
    }

    .toolbar {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 16px;
      background: #f8f9fa;
      border-radius: 4px;
    }

    .date-selector {
      display: flex;
      align-items: center;
    }
  }

  .date-list {
    margin-bottom: 20px;
    padding: 12px 16px;
    background: #f8f9fa;
    border-radius: 4px;
  }

  .log-list-container {
    flex: 1;
    overflow: hidden;

    .log-list {
      height: 100%;
    }
  }

  .log-detail {
    max-height: 70vh;
    overflow-y: auto;

    .detail-section {
      margin-bottom: 24px;

      h3 {
        margin: 0 0 12px 0;
        color: #1d2129;
        font-size: 16px;
      }
    }

    .log-entry {
      .log-entry-content {
        margin-top: 12px;

        h4 {
          margin: 0 0 8px 0;
          color: #4e5969;
          font-size: 14px;
        }

        .image-section {
          margin-top: 16px;

          .image-container {
            display: flex;
            flex-direction: column;
            align-items: flex-start;
          }
        }
      }
    }
  }
}

// 响应式调整
@media (max-width: 768px) {
  .patrol-log-view {
    padding: 12px;

    .header {
      margin-bottom: 16px;

      h1 {
        font-size: 20px;
        margin-bottom: 12px;
      }
    }

    .date-list {
      margin-bottom: 16px;
    }
  }
}
</style>
