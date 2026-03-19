import request from "./request";

/**
 * 新增小车
 * @param data
 * @returns {*}
 */
export function addVehicle(data) {
  return request({
    url: "/agvs",
    method: "post",
    data,
    timeout: 60000,
  });
}

/**
 * 新增任务
 * @param data
 * @returns {*}
 */
export function addTask(data) {
  return request({
    url: "/tasks",
    method: "post",
    data,
    timeout: 60000,
  });
}

/**
 * 完成任务
 * @param data
 * @returns {*}
 */
export const completeTask = (data) => {
  return request({
    url: "/completeTask",
    method: "post",
    data,
    timeout: 60000,
  });
};
