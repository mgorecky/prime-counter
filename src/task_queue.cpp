#include "primes/task_queue.hpp"
#include <mutex>
#include <optional>
#include <utility>
#include <condition_variable>

void TaskQueue::push(Task task)
{
	std::lock_guard l(mutex_);
	tasks_.push(std::move(task));
	condition_.notify_one();
}

std::optional<Task> TaskQueue::waitPop()
{
	std::unique_lock l(mutex_);
	condition_.wait(l, [this] { return closed_ || !tasks_.empty(); });

	if (tasks_.empty())
		return std::nullopt;

	Task task = std::move(tasks_.front());
	tasks_.pop();

	return task;
}

void TaskQueue::close()
{
	std::lock_guard l(mutex_);
	closed_ = true;
	condition_.notify_all();
}
