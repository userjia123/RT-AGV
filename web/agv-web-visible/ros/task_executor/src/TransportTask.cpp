#include "task_executor/TransportTask.hpp"
#include <ros/ros.h>
#include <stdexcept>

namespace task_executor {

TransportTask::TransportTask(const task_msgs::TaskCommand& task_cmd) {
    if (task_cmd.task_type != "transport") {
        throw std::runtime_error("Task type mismatch, expected 'transport'");
    }

    task_id_ = task_cmd.task_id;
    task_type_ = task_cmd.task_type;
    vehicle_name_ = task_cmd.vehicle_name;
    destinations_ = task_cmd.destinations;
    goods_ = task_cmd.goods;
    weight_ = task_cmd.weight;

    ROS_INFO_STREAM("TransportTask created: " << task_id_
                    << ", destinations: " << destinations_.size()
                    << ", goods: " << goods_
                    << ", weight: " << weight_ << "kg");
}

void TransportTask::execute() {
    if (destinations_.empty()) {
        throw std::runtime_error("No destinations provided");
    }

    status_ = TaskStatusEnum::RUNNING;
    current_dest_index_ = 0;

    ROS_INFO_STREAM("Starting transport task: " << task_id_
                    << ", destinations: " << destinations_.size());

    // TODO: 发送第一个目的地
    // 运输任务需要外部控制发送目标点，这里只标记开始
}

void TransportTask::cancel() {
    if (status_ == TaskStatusEnum::RUNNING) {
        status_ = TaskStatusEnum::CANCELLED;
        ROS_INFO_STREAM("Transport task cancelled: " << task_id_);
    }
}

TaskStatusEnum TransportTask::getStatus() const {
    return status_;
}

float TransportTask::getProgress() const {
    if (destinations_.empty()) {
        return 0.0f;
    }

    if (status_ == TaskStatusEnum::COMPLETED) {
        return 100.0f;
    }

    if (status_ == TaskStatusEnum::PENDING) {
        return 0.0f;
    }

    // 计算进度：基于已完成的目的地
    return (static_cast<float>(current_dest_index_) / static_cast<float>(destinations_.size())) * 100.0f;
}

} // namespace task_executor