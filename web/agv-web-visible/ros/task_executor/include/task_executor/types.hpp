#ifndef TASK_EXECUTOR_TYPES_HPP
#define TASK_EXECUTOR_TYPES_HPP

#include <string>
#include <vector>
#include <ros/time.h>
#include <task_msgs/TaskCommand.h>
#include <task_msgs/TaskPoint.h>
#include <task_msgs/TaskStatus.h>

namespace task_executor {

// 任务状态枚举
enum class TaskStatusEnum {
    PENDING,
    RUNNING,
    COMPLETED,
    FAILED,
    CANCELLED
};

// 巡检状态结构
struct PatrolState {
    int current_point_index = 0;
    uint32_t current_round = 1;
    size_t total_points = 0;
    uint32_t total_rounds = 1;
    float interval_sec = 0.0f;
    std::vector<task_msgs::TaskPoint> points;
    std::string task_id;
    ros::Time last_point_time;
};

// 任务历史记录
struct TaskHistory {
    task_msgs::TaskCommand task;
    ros::Time completion_time;
    TaskStatusEnum status;
    std::string reason;
};

// 状态转换辅助函数
std::string taskStatusToString(TaskStatusEnum status);
TaskStatusEnum stringToTaskStatus(const std::string& status_str);

} // namespace task_executor

#endif // TASK_EXECUTOR_TYPES_HPP