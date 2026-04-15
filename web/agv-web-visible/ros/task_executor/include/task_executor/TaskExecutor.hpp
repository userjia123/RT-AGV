#ifndef TASK_EXECUTOR_TASK_EXECUTOR_HPP
#define TASK_EXECUTOR_TASK_EXECUTOR_HPP

#include <ros/ros.h>
#include <ros/time.h>
#include <geometry_msgs/PoseStamped.h>
#include <move_base_msgs/MoveBaseActionResult.h>
#include <task_msgs/TaskCommand.h>
#include <task_msgs/TaskStatus.h>
#include <memory>
#include "TaskManager.hpp"
#include "PatrolTask.hpp"
#include "TransportTask.hpp"
#include "types.hpp"

namespace task_executor {

class TaskExecutor {
public:
    TaskExecutor();
    void run();

private:
    // ROS句柄和话题
    ros::NodeHandle nh_;
    ros::Publisher status_pub_;
    ros::Publisher goal_pub_;
    ros::Subscriber task_command_sub_;
    ros::Subscriber nav_result_sub_;

    // 任务管理
    TaskManager task_manager_;
    std::shared_ptr<TaskBase> current_task_;
    PatrolState patrol_state_;

    // 回调函数
    void taskCommandCallback(const task_msgs::TaskCommand::ConstPtr& msg);
    void navigationResultCallback(const move_base_msgs::MoveBaseActionResult::ConstPtr& msg);

    // 任务处理
    void processNextTask();
    void publishTaskStatus(const std::string& task_id, const std::string& status,
                          float progress, const std::string& message);
    void sendGoal(float x, float y, float yaw, const std::string& point_name);

    // 任务执行
    void executePatrolTask(const task_msgs::TaskCommand& task);
    void executeTransportTask(const task_msgs::TaskCommand& task);
    void sendPatrolPoint(int point_index);
    void handleNavigationSuccess();
    void handleNavigationFailure(const std::string& reason);
};

} // namespace task_executor

#endif // TASK_EXECUTOR_TASK_EXECUTOR_HPP