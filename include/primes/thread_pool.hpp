#pragma once
#include "primes/task_queue.hpp"
#include <cstdint>
#include <thread>
#include <vector>

class ThreadPool
{
	public:
		explicit ThreadPool(std::int32_t threadCount);
		~ThreadPool();

		void submit(Task task);

	private:
		TaskQueue queue_;
		std::vector<std::jthread> workers_;
};