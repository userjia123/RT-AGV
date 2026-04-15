#ifndef TASK_EXECUTOR_TASK_BASE_HPP
#define TASK_EXECUTOR_TASK_BASE_HPP

#include <string>
#include <functional>
#include "types.hpp"

namespace task_executor {

// 抽象任务基类
class TaskBase {
public:
    virtual ~TaskBase() = default;

    virtual void execute() = 0;
    virtual void cancel() = 0;
    virtual TaskStatusEnum getStatus() const = 0;
    virtual float getProgress() const = 0;
    virtual std::string getTaskId() const = 0;

protected:
    std::string task_id_;
    std::string task_type_;
    std::string vehicle_name_;
    TaskStatusEnum status_ = TaskStatusEnum::PENDING;
    float progress_ = 0.0f;
};

} // namespace task_executor

#endif // TASK_EXECUTOR_TASK_BASE_HPP