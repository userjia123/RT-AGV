import axios from "axios";

// 创建专门用于日志服务的axios实例
const patrolLogsApi = axios.create({
  baseURL: "http://localhost:3001/api",
  timeout: 10000,
});

// 请求拦截器
patrolLogsApi.interceptors.request.use(
  (config) => {
    // 可以在这里添加认证token等
    const token = localStorage.getItem("token");
    if (token) {
      config.headers.Authorization = `Bearer ${token}`;
    }
    return config;
  },
  (error) => {
    return Promise.reject(error);
  }
);

// 响应拦截器
patrolLogsApi.interceptors.response.use(
  (response) => response.data,
  (error) => {
    console.error("日志API请求失败:", error);
    return Promise.reject(error);
  }
);

export default {
  /**
   * 保存巡检日志
   * @param {Object} logData - 日志数据
   * @returns {Promise}
   */
  savePatrolLog(logData) {
    return patrolLogsApi.post("/save-patrol-log", logData);
  },

  /**
   * 获取巡检日志列表
   * @param {string} date - 可选，日期格式：YYYY-MM-DD
   * @returns {Promise}
   */
  getPatrolLogs(date) {
    const params = date ? { date } : {};
    return patrolLogsApi.get("/patrol-logs", { params });
  },

  /**
   * 获取日志详情
   * @param {string} filename - 日志文件名
   * @returns {Promise}
   */
  getPatrolLog(filename) {
    return patrolLogsApi.get(`/patrol-log/${filename}`);
  },

  /**
   * 获取快照图片URL
   * @param {string} date - 日期
   * @param {string} filename - 图片文件名
   * @returns {string} 图片URL
   */
  getPatrolImageUrl(date, filename) {
    return `http://localhost:3001/api/patrol-images/${date}/${filename}`;
  },

  /**
   * 获取有日志的日期列表
   * @returns {Promise}
   */
  getPatrolDates() {
    return patrolLogsApi.get("/patrol-dates");
  },

  /**
   * 导出日志为JSON文件
   * @param {Array} logs - 日志数据
   * @param {string} filename - 导出文件名
   */
  exportLogsToFile(
    logs,
    filename = `patrol_logs_${new Date().toISOString().split("T")[0]}.json`
  ) {
    const blob = new Blob([JSON.stringify(logs, null, 2)], {
      type: "application/json",
    });
    const url = URL.createObjectURL(blob);
    const link = document.createElement("a");
    link.href = url;
    link.download = filename;
    link.click();
    URL.revokeObjectURL(url);
  },

  /**
   * 检查日志服务是否可用
   * @returns {Promise<boolean>}
   */
  async checkServiceAvailability() {
    try {
      await patrolLogsApi.get("/patrol-dates");
      return true;
    } catch (error) {
      console.warn("日志服务不可用，将使用localStorage降级方案");
      return false;
    }
  },
};
