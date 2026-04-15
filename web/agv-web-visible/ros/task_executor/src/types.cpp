#include "task_executor/types.hpp"
#include <stdexcept>

namespace task_executor {

std::string taskStatusToString(TaskStatusEnum status) {
    switch (status) {
        case TaskStatusEnum::PENDING: return "pending";
        case TaskStatusEnum::RUNNING: return "running";
        case TaskStatusEnum::COMPLETED: return "completed";
        case TaskStatusEnum::FAILED: return "failed";
        case TaskStatusEnum::CANCELLED: return "cancelled";
        default: return "unknown";
    }
}

TaskStatusEnum stringToTaskStatus(const std::string& status_str) {
    if (status_str == "pending") return TaskStatusEnum::PENDING;
    if (status_str == "running") return TaskStatusEnum::RUNNING;
    if (status_str == "completed") return TaskStatusEnum::COMPLETED;
    if (status_str == "failed") return TaskStatusEnum::FAILED;
    if (status_str == "cancelled") return TaskStatusEnum::CANCELLED;
    throw std::runtime_error("Unknown task status string: " + status_str);
}

} // namespace task_executor