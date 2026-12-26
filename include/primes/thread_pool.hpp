#pragma once
#include "primes/task_queue.hpp"
#include <cstdint>
#include <thread>
#include <vector>
#include <future>
#include <type_traits>
#include <utility>

class ThreadPool
{
	public:
		explicit ThreadPool(std::int32_t threadCount);
		~ThreadPool();

		template <typename F> auto submit(F function)
		{
			using Result = std::invoke_result_t<F&>;

			std::packaged_task<Result()> task(std::move(function));
			std::future<Result> future = task.get_future();
			queue_.push(std::move(task));
			return future;
		}

	private:
		TaskQueue queue_;
		std::vector<std::jthread> workers_;
};