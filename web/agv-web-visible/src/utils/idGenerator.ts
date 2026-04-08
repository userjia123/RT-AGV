// 唯一ID生成器

/**
 * 生成唯一任务ID
 * 格式: task_YYYYMMDDTHHmmss_xxxx
 * 示例: task_20240408T143015_abc1
 */
export const generateTaskId = (): string => {
  const timestamp = new Date().toISOString().replace(/[-:.]/g, "").slice(0, 15); // YYYYMMDDTHHmmss
  const random = Math.random().toString(36).substring(2, 6);
  return `task_${timestamp}_${random}`;
};

/**
 * 生成执行ID
 * 格式: exec_taskId_timestamp
 * 示例: exec_task_20240408T143015_abc1_20240408T14301500
 */
export const generateExecutionId = (taskId: string): string => {
  const timestamp = new Date().toISOString().replace(/[-:.]/g, "").slice(0, 17); // YYYYMMDDTHHmmssSS
  return `exec_${taskId}_${timestamp}`;
};

/**
 * 格式化任务名称（带日期和序号）
 * 格式: basename_YYYYMMDD_001
 * 示例: 巡检任务_20240408_001
 */
export const formatTaskName = (baseName: string, count: number): string => {
  const date = new Date().toISOString().split("T")[0].replace(/-/g, "");
  return `${baseName}_${date}_${count.toString().padStart(3, "0")}`;
};

/**
 * 生成简单的唯一ID（用于临时标识）
 */
export const generateSimpleId = (): string => {
  return Math.random().toString(36).substring(2, 9) + Date.now().toString(36);
};
