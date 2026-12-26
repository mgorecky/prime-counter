#include "primes/task_queue.hpp"
#include <mutex>
#include <optional>
#include <utility>

void TaskQueue::push(Task task)
{
	std::lock_guard l(mutex_);
	tasks_.push(std::move(task));
}

std::optional<Task> TaskQueue::tryPop()
{
	std::lock_guard l(mutex_);

	if (tasks_.empty())
		return std::nullopt;

	Task task = std::move(tasks_.front());
	tasks_.pop();

	return task;
}
