#include "task_executor/TaskManager.hpp"
#include "task_executor/types.hpp"
#include <ros/ros.h>
#include <algorithm>

namespace task_executor {

TaskManager::TaskManager() {
    ROS_INFO("Task Manager initialized");
}

bool TaskManager::addTask(const task_msgs::TaskCommand& task) {
    std::lock_guard<std::mutex> lock(mutex_);

    // 检查队列大小限制
    if (task_queue_.size() >= MAX_QUEUE_SIZE) {
        ROS_WARN_STREAM("Task queue is full, rejecting task: " << task.task_id);
        return false;
    }

    task_queue_.push_back(task);
    ROS_INFO_STREAM("Task added to queue: " << task.task_id);

    // 添加到历史记录（初始状态）
    TaskHistory history;
    history.task = task;
    history.completion_time = ros::Time::now();
    history.status = TaskStatusEnum::PENDING;
    history.reason = "Added to queue";
    task_history_.push_back(history);

    // 保持历史记录大小
    if (task_history_.size() > 100) {
        task_history_.erase(task_history_.begin());
    }

    return true;
}

std::optional<task_msgs::TaskCommand> TaskManager::getNextTask() {
    std::lock_guard<std::mutex> lock(mutex_);

    if (task_queue_.empty()) {
        return std::nullopt;
    }

    auto task = task_queue_.front();
    task_queue_.pop_front();
    current_task_ = task;

    ROS_INFO_STREAM("Starting task: " << task.task_id);
    return task;
}

void TaskManager::completeCurrentTask() {
    std::lock_guard<std::mutex> lock(mutex_);

    if (!current_task_.has_value()) {
        ROS_WARN("No current task to complete");
        return;
    }

    ROS_INFO_STREAM("Task completed: " << current_task_->task_id);

    // 更新历史记录
    for (auto& history : task_history_) {
        if (history.task.task_id == current_task_->task_id) {
            history.status = TaskStatusEnum::COMPLETED;
            history.completion_time = ros::Time::now();
            history.reason = "Completed successfully";
            break;
        }
    }

    current_task_.reset();
}

void TaskManager::failCurrentTask(const std::string& reason) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (!current_task_.has_value()) {
        ROS_WARN("No current task to fail");
        return;
    }

    ROS_WARN_STREAM("Task failed: " << current_task_->task_id << ", reason: " << reason);

    // 更新历史记录
    for (auto& history : task_history_) {
        if (history.task.task_id == current_task_->task_id) {
            history.status = TaskStatusEnum::FAILED;
            history.completion_time = ros::Time::now();
            history.reason = reason;
            break;
        }
    }

    current_task_.reset();
}

void TaskManager::cancelCurrentTask() {
    std::lock_guard<std::mutex> lock(mutex_);

    if (!current_task_.has_value()) {
        ROS_WARN("No current task to cancel");
        return;
    }

    ROS_INFO_STREAM("Task cancelled: " << current_task_->task_id);

    // 更新历史记录
    for (auto& history : task_history_) {
        if (history.task.task_id == current_task_->task_id) {
            history.status = TaskStatusEnum::CANCELLED;
            history.completion_time = ros::Time::now();
            history.reason = "Cancelled by user";
            break;
        }
    }

    current_task_.reset();
}

size_t TaskManager::getQueueSize() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return task_queue_.size();
}

std::vector<TaskHistory> TaskManager::getTaskHistory(size_t limit) const {
    std::lock_guard<std::mutex> lock(mutex_);

    if (task_history_.size() <= limit) {
        return task_history_;
    }

    // 返回最新的limit条记录
    std::vector<TaskHistory> result;
    size_t start = task_history_.size() - limit;
    for (size_t i = start; i < task_history_.size(); i++) {
        result.push_back(task_history_[i]);
    }
    return result;
}

void TaskManager::clearQueue() {
    std::lock_guard<std::mutex> lock(mutex_);
    ROS_INFO_STREAM("Clearing task queue, removed " << task_queue_.size() << " tasks");
    task_queue_.clear();
}

bool TaskManager::prioritizeTask(const std::string& task_id) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = std::find_if(task_queue_.begin(), task_queue_.end(),
                          [&task_id](const task_msgs::TaskCommand& task) {
                              return task.task_id == task_id;
                          });

    if (it == task_queue_.end()) {
        ROS_WARN_STREAM("Task not found in queue: " << task_id);
        return false;
    }

    // 移动到队列前端
    auto task = *it;
    task_queue_.erase(it);
    task_queue_.push_front(task);

    ROS_INFO_STREAM("Task prioritized: " << task_id);
    return true;
}

} // namespace task_executor