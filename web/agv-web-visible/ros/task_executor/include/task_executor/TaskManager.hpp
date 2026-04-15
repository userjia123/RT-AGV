#ifndef TASK_EXECUTOR_TASK_MANAGER_HPP
#define TASK_EXECUTOR_TASK_MANAGER_HPP

#include <deque>
#include <mutex>
#include <optional>
#include <vector>
#include <task_msgs/TaskCommand.h>
#include "types.hpp"

namespace task_executor {

class TaskManager {
public:
    TaskManager();

    // 任务队列操作
    bool addTask(const task_msgs::TaskCommand& task);
    std::optional<task_msgs::TaskCommand> getNextTask();

    // 任务状态管理
    void completeCurrentTask();
    void failCurrentTask(const std::string& reason = "");
    void cancelCurrentTask();

    // 查询操作
    size_t getQueueSize() const;
    std::vector<TaskHistory> getTaskHistory(size_t limit = 10) const;

    // 队列管理
    void clearQueue();
    bool prioritizeTask(const std::string& task_id);

    // 线程安全访问
    std::mutex& getMutex() { return mutex_; }

private:
    static const size_t MAX_QUEUE_SIZE = 100;

    std::deque<task_msgs::TaskCommand> task_queue_;
    std::optional<task_msgs::TaskCommand> current_task_;
    std::vector<TaskHistory> task_history_;
    mutable std::mutex mutex_;
};

} // namespace task_executor

#endif // TASK_EXECUTOR_TASK_MANAGER_HPP