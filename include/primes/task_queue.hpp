#pragma once
#include <functional>
#include <mutex>
#include <optional>
#include <queue>
#include <condition_variable>

using Task = std::move_only_function<void()>;

class TaskQueue
{
	public:
		void push(Task task);
		std::optional<Task> waitPop();
		void close();

	private:
		std::mutex mutex_;
		std::queue<Task> tasks_;
		std::condition_variable condition_;
		bool closed_ = false;
};
