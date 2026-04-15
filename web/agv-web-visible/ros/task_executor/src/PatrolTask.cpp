#include "task_executor/PatrolTask.hpp"
#include <ros/ros.h>
#include <stdexcept>

namespace task_executor {

PatrolTask::PatrolTask(const task_msgs::TaskCommand& task_cmd) {
    if (task_cmd.task_type != "patrol") {
        throw std::runtime_error("Task type mismatch, expected 'patrol'");
    }

    task_id_ = task_cmd.task_id;
    task_type_ = task_cmd.task_type;
    vehicle_name_ = task_cmd.vehicle_name;
    points_ = task_cmd.points;
    total_rounds_ = task_cmd.total_rounds;
    interval_sec_ = task_cmd.interval_sec;

    ROS_INFO_STREAM("PatrolTask created: " << task_id_
                    << ", points: " << points_.size()
                    << ", rounds: " << total_rounds_
                    << ", interval: " << interval_sec_ << "s");
}

void PatrolTask::execute() {
    if (points_.empty()) {
        throw std::runtime_error("No patrol points provided");
    }

    status_ = TaskStatusEnum::RUNNING;

    // 初始化状态
    current_point_index_ = 0;
    current_round_ = 1;

    ROS_INFO_STREAM("Starting patrol task: " << task_id_
                    << ", round " << current_round_
                    << "/" << total_rounds_);

    // 发送第一个点
    sendNextPoint();
}

void PatrolTask::cancel() {
    if (status_ == TaskStatusEnum::RUNNING) {
        status_ = TaskStatusEnum::CANCELLED;
        ROS_INFO_STREAM("Patrol task cancelled: " << task_id_);
    }
}

TaskStatusEnum PatrolTask::getStatus() const {
    return status_;
}

float PatrolTask::getProgress() const {
    if (points_.empty()) {
        return 0.0f;
    }

    if (status_ == TaskStatusEnum::COMPLETED) {
        return 100.0f;
    }

    if (status_ == TaskStatusEnum::PENDING) {
        return 0.0f;
    }

    // 计算当前轮次进度（与Python版本一致）
    // 进度 = 当前点索引 / 总点数 * 100
    return (static_cast<float>(current_point_index_) / static_cast<float>(points_.size())) * 100.0f;
}

void PatrolTask::setGoalCallback(std::function<void(float, float, float, std::string)> callback) {
    goal_callback_ = callback;
}

void PatrolTask::onNavigationSuccess() {
    if (status_ != TaskStatusEnum::RUNNING) {
        ROS_WARN_STREAM("Received navigation success but task is not running: " << task_id_);
        return;
    }

    // 如果有停留间隔，等待
    if (interval_sec_ > 0) {
        ROS_INFO_STREAM("Waiting interval " << interval_sec_ << " seconds at point "
                      << (current_point_index_ + 1) << "/" << points_.size());
        ros::Duration(interval_sec_).sleep();
    }

    // 移动到下一个点
    current_point_index_++;

    // 检查当前轮次是否完成
    if (current_point_index_ >= points_.size()) {
        // 当前轮次完成
        current_point_index_ = 0;
        current_round_++;

        // 检查所有轮次是否完成
        if (current_round_ > total_rounds_) {
            status_ = TaskStatusEnum::COMPLETED;
            ROS_INFO_STREAM("Patrol task completed: " << task_id_);
            return;
        }

        ROS_INFO_STREAM("Starting round " << current_round_ << "/" << total_rounds_);
    }

    // 发送下一个点
    sendNextPoint();
}

void PatrolTask::sendNextPoint() {
    if (current_point_index_ >= points_.size()) {
        ROS_WARN_STREAM("Point index out of range: " << current_point_index_);
        return;
    }

    const auto& point = points_[current_point_index_];

    // 计算进度
    float progress = getProgress();

    ROS_INFO_STREAM("Sending patrol point " << (current_point_index_ + 1)
                    << "/" << points_.size()
                    << " (round " << current_round_ << "/" << total_rounds_
                    << "): " << point.name
                    << " at (" << point.x << ", " << point.y << ", " << point.yaw << ")"
                    << ", progress: " << progress << "%");

    // 调用回调发送目标点
    if (goal_callback_) {
        goal_callback_(point.x, point.y, point.yaw, point.name);
    }
}

} // namespace task_executor