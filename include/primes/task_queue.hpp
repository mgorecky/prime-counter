#pragma once
#include <functional>
#include <mutex>
#include <optional>
#include <queue>

using Task = std::move_only_function<void()>;

class TaskQueue
{
	public:
		void push(Task task);
		std::optional<Task> tryPop();

	private:
		std::mutex mutex_;
		std::queue<Task> tasks_;
};
