#ifndef TASK_EXECUTOR_TRANSPORT_TASK_HPP
#define TASK_EXECUTOR_TRANSPORT_TASK_HPP

#include <vector>
#include <string>
#include <task_msgs/TaskCommand.h>
#include <task_msgs/TaskPoint.h>
#include "TaskBase.hpp"

namespace task_executor {

class TransportTask : public TaskBase {
public:
    explicit TransportTask(const task_msgs::TaskCommand& task_cmd);

    void execute() override;
    void cancel() override;
    TaskStatusEnum getStatus() const override;
    float getProgress() const override;
    std::string getTaskId() const override { return task_id_; }

private:
    std::vector<task_msgs::TaskPoint> destinations_;
    std::string goods_;
    float weight_ = 0.0f;
    int current_dest_index_ = 0;
};

} // namespace task_executor

#endif // TASK_EXECUTOR_TRANSPORT_TASK_HPP