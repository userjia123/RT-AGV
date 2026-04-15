#include "task_executor/TaskExecutor.hpp"
#include "task_executor/types.hpp"
#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.h>
#include <string>

namespace task_executor {

TaskExecutor::TaskExecutor() : nh_("~") {
    // 初始化发布器和订阅器
    status_pub_ = nh_.advertise<task_msgs::TaskStatus>("/task_status", 10);
    goal_pub_ = nh_.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 10);
    task_command_sub_ = nh_.subscribe("/task_command", 10, &TaskExecutor::taskCommandCallback, this);
    nav_result_sub_ = nh_.subscribe("/move_base/result", 10, &TaskExecutor::navigationResultCallback, this);

    ROS_INFO("C++ Task Executor initialized");
}

void TaskExecutor::run() {
    ros::Rate rate(10); // 10Hz

    while (ros::ok()) {
        ros::spinOnce();

        // 如果没有当前任务，尝试处理下一个
        if (!current_task_) {
            processNextTask();
        }

        rate.sleep();
    }
}

void TaskExecutor::taskCommandCallback(const task_msgs::TaskCommand::ConstPtr& msg) {
    ROS_INFO_STREAM("Received task command: ID=" << msg->task_id
                    << ", Type=" << msg->task_type
                    << ", Vehicle=" << msg->vehicle_name);

    if (!task_manager_.addTask(*msg)) {
        ROS_WARN_STREAM("Failed to add task to queue: " << msg->task_id);
        return;
    }

    // 如果没有当前任务，开始处理下一个
    if (!current_task_) {
        processNextTask();
    }
}

void TaskExecutor::navigationResultCallback(const move_base_msgs::MoveBaseActionResult::ConstPtr& msg) {
    if (msg->status.status == 3) {  // SUCCEEDED
        ROS_INFO("Navigation to goal succeeded");
        handleNavigationSuccess();
    } else if (msg->status.status == 4) {  // ABORTED
        ROS_WARN_STREAM("Navigation to goal failed: " << msg->status.text);
        handleNavigationFailure(msg->status.text);
    }
}

void TaskExecutor::processNextTask() {
    auto next_task = task_manager_.getNextTask();
    if (!next_task.has_value()) {
        return; // 队列为空
    }

    const auto& task = next_task.value();

    // 根据任务类型执行
    if (task.task_type == "patrol") {
        executePatrolTask(task);
    } else if (task.task_type == "transport") {
        executeTransportTask(task);
    } else {
        ROS_WARN_STREAM("Unknown task type: " << task.task_type);
        task_manager_.failCurrentTask("Unknown task type");
    }
}

void TaskExecutor::executePatrolTask(const task_msgs::TaskCommand& task) {
    ROS_INFO_STREAM("Executing patrol task: " << task.task_id);

    // 创建巡检任务对象
    auto patrol_task = std::make_shared<PatrolTask>(task);
    patrol_task->setGoalCallback([this](float x, float y, float yaw, std::string name) {
        this->sendGoal(x, y, yaw, name);
    });

    current_task_ = patrol_task;

    // 初始化巡检状态
    patrol_state_.task_id = task.task_id;
    patrol_state_.points = task.points;
    patrol_state_.total_points = task.points.size();
    patrol_state_.total_rounds = task.total_rounds;
    patrol_state_.interval_sec = task.interval_sec;
    patrol_state_.current_point_index = 0;
    patrol_state_.current_round = 1;
    patrol_state_.last_point_time = ros::Time::now();

    // 开始执行
    current_task_->execute();
    publishTaskStatus(task.task_id, "running", 0.0f, "Patrol task started");
}

void TaskExecutor::executeTransportTask(const task_msgs::TaskCommand& task) {
    ROS_INFO_STREAM("Executing transport task: " << task.task_id);

    // 检查目的地
    if (task.destinations.empty()) {
        ROS_WARN("Transport task has no destinations");
        publishTaskStatus(task.task_id, "failed", 0.0f, "没有目的地");
        task_manager_.failCurrentTask("No destinations");
        current_task_.reset();
        return;
    }

    // 创建运输任务对象
    auto transport_task = std::make_shared<TransportTask>(task);
    current_task_ = transport_task;

    // 开始执行
    current_task_->execute();

    // 发送第一个目的地
    const auto& dest = task.destinations[0];
    sendGoal(dest.x, dest.y, dest.yaw, dest.name);

    // 发布状态（类似Python版本）
    std::string message = "运输任务开始: " + task.goods +
                         " (" + std::to_string(task.weight) + "kg) 到 " + dest.name;
    publishTaskStatus(task.task_id, "running", 0.0f, message);
}

void TaskExecutor::sendGoal(float x, float y, float yaw, const std::string& point_name) {
    geometry_msgs::PoseStamped goal;
    goal.header.stamp = ros::Time::now();
    goal.header.frame_id = "map";
    goal.pose.position.x = x;
    goal.pose.position.y = y;
    goal.pose.position.z = 0.0;

    tf2::Quaternion q;
    q.setRPY(0, 0, yaw);
    goal.pose.orientation = tf2::toMsg(q);

    goal_pub_.publish(goal);
    ROS_INFO_STREAM("Sent goal to (" << x << ", " << y << ", " << yaw << "): " << point_name);
}

void TaskExecutor::publishTaskStatus(const std::string& task_id, const std::string& status,
                                    float progress, const std::string& message) {
    task_msgs::TaskStatus status_msg;
    status_msg.task_id = task_id;
    status_msg.status = status;
    status_msg.vehicle_name = "";  // 可选字段
    status_msg.progress = progress;

    // 设置当前点名称（如果巡检状态有效）
    if (!patrol_state_.points.empty() &&
        patrol_state_.current_point_index >= 0 &&
        patrol_state_.current_point_index < patrol_state_.points.size()) {
        status_msg.current_point = patrol_state_.points[patrol_state_.current_point_index].name;
    } else {
        status_msg.current_point = "";
    }

    status_msg.message = message;
    status_msg.timestamp = ros::Time::now().toSec();

    status_pub_.publish(status_msg);
}

void TaskExecutor::handleNavigationSuccess() {
    if (!current_task_) {
        ROS_WARN("Navigation succeeded but no current task");
        return;
    }

    // 如果当前任务是巡检任务，通知它导航成功
    auto patrol_task = std::dynamic_pointer_cast<PatrolTask>(current_task_);
    if (patrol_task) {
        patrol_task->onNavigationSuccess();

        // 更新巡检状态（从任务对象同步）
        patrol_state_.current_point_index = patrol_task->getCurrentPointIndex();
        patrol_state_.current_round = patrol_task->getCurrentRound();
        patrol_state_.last_point_time = ros::Time::now();

        // 检查任务是否完成
        if (patrol_task->getStatus() == TaskStatusEnum::COMPLETED) {
            ROS_INFO_STREAM("Patrol task completed: " << patrol_state_.task_id);
            task_manager_.completeCurrentTask();
            current_task_.reset();
            publishTaskStatus(patrol_state_.task_id, "completed", 100.0f, "Patrol task completed");
            return;
        }

        // 计算进度（使用任务对象的进度）
        float progress = patrol_task->getProgress();

        // 发布状态（类似Python版本的消息格式）
        std::string message = "第" + std::to_string(patrol_state_.current_round) +
                             "轮，第" + std::to_string(patrol_state_.current_point_index + 1) +
                             "个点: " + patrol_state_.points[patrol_state_.current_point_index].name;
        publishTaskStatus(patrol_state_.task_id, "running", progress, message);
    } else {
        // 运输任务处理（与Python版本一致：标记完成）
        auto transport_task = std::dynamic_pointer_cast<TransportTask>(current_task_);
        if (transport_task) {
            ROS_INFO("Transport task point reached");
            task_manager_.completeCurrentTask();
            current_task_.reset();
            publishTaskStatus(transport_task->getTaskId(), "completed", 100.0f, "运输任务完成");
        } else {
            ROS_WARN("Unknown task type after navigation success");
        }
    }
}

void TaskExecutor::handleNavigationFailure(const std::string& reason) {
    if (!current_task_) {
        ROS_WARN("Navigation failed but no current task");
        return;
    }

    std::string task_id = current_task_->getTaskId();
    float progress = current_task_->getProgress();

    ROS_WARN_STREAM("Navigation failed for task: " << task_id << ", reason: " << reason);

    // 标记任务失败
    task_manager_.failCurrentTask(reason);
    current_task_->cancel();
    current_task_.reset();

    publishTaskStatus(task_id, "failed", progress, "Navigation failed: " + reason);
}

} // namespace task_executor