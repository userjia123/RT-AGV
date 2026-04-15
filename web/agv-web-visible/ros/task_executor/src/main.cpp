#include "task_executor/TaskExecutor.hpp"
#include <ros/ros.h>

int main(int argc, char** argv) {
    // 初始化ROS节点
    ros::init(argc, argv, "task_executor");

    try {
        // 创建任务执行器
        task_executor::TaskExecutor executor;

        // 运行主循环
        executor.run();

        ROS_INFO("Task executor shutting down");
    } catch (const std::exception& e) {
        ROS_ERROR_STREAM("Task executor error: " << e.what());
        return 1;
    }

    return 0;
}