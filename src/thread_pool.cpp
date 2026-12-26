#include "primes/thread_pool.hpp"
#include <stdexcept>
#include <utility>

ThreadPool::ThreadPool(std::int32_t threadCount)
{
	if (threadCount <= 0)
		throw std::invalid_argument("threadCount must be at least 1");

	workers_.reserve(static_cast<std::size_t>(threadCount));

	for (std::int32_t t = 0; t < threadCount; ++t)
	{
		workers_.emplace_back(
			[this]
			{
				while (auto task = queue_.waitPop())
					(*task)();
			});
	}
}

ThreadPool::~ThreadPool()
{
	queue_.close();
}

void ThreadPool::submit(Task task)
{
	queue_.push(std::move(task));
}