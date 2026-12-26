#include "primes/thread_pool.hpp"
#include <atomic>
#include <gtest/gtest.h>
#include <stdexcept>

TEST(ThreadPool, RunsAllTasksBeforeDestruction)
{
	std::atomic<int> count = 0;
	{
		ThreadPool pool(4);
		for (std::size_t i = 0; i < 1000; ++i)
		{
			pool.submit([&count] { ++count; });
		}
	}
	EXPECT_EQ(count, 1000);
}

TEST(ThreadPool, StopsWithoutTasks)
{
	ThreadPool pool(4);
}

TEST(ThreadPool, RejectsInvalidThreadCount)
{
	EXPECT_THROW(ThreadPool(0), std::invalid_argument);
	EXPECT_THROW(ThreadPool(-1), std::invalid_argument);
}
