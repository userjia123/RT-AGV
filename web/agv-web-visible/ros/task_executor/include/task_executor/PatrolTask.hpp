#ifndef TASK_EXECUTOR_PATROL_TASK_HPP
#define TASK_EXECUTOR_PATROL_TASK_HPP

#include <vector>
#include <functional>
#include <task_msgs/TaskCommand.h>
#include <task_msgs/TaskPoint.h>
#include "TaskBase.hpp"

namespace task_executor {

class PatrolTask : public TaskBase {
public:
    explicit PatrolTask(const task_msgs::TaskCommand& task_cmd);

    void execute() override;
    void cancel() override;
    TaskStatusEnum getStatus() const override;
    float getProgress() const override;
    std::string getTaskId() const override { return task_id_; }

    void setGoalCallback(std::function<void(float, float, float, std::string)> callback);
    void onNavigationSuccess();

    // 获取当前状态（用于状态发布）
    int getCurrentPointIndex() const { return current_point_index_; }
    uint32_t getCurrentRound() const { return current_round_; }
    uint32_t getTotalRounds() const { return total_rounds_; }
    size_t getTotalPoints() const { return points_.size(); }
    float getIntervalSec() const { return interval_sec_; }

private:
    std::vector<task_msgs::TaskPoint> points_;
    uint32_t total_rounds_ = 1;
    float interval_sec_ = 0.0f;

    // 巡检状态
    int current_point_index_ = 0;
    uint32_t current_round_ = 1;
    std::function<void(float, float, float, std::string)> goal_callback_;

    void sendNextPoint();
};

} // namespace task_executor

#endif // TASK_EXECUTOR_PATROL_TASK_HPP