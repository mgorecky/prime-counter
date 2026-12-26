#include "primes/task_queue.hpp"
#include <gtest/gtest.h>
#include <thread>
#include <vector>

TEST(TaskQueue, EmptyQueueReturnsNothing)
{
	TaskQueue queue;
	EXPECT_FALSE(queue.tryPop().has_value());
}

TEST(TaskQueue, ReturnsTasksInOrder)
{
	TaskQueue queue;
	std::vector<int> order;
	queue.push([&order] { order.push_back(1); });
	queue.push([&order] { order.push_back(2); });

	while (auto task = queue.tryPop())
		(*task)();

	EXPECT_EQ(order, (std::vector<int>{1, 2}));
}

TEST(TaskQueue, AcceptsTasksFromManyThreads)
{
	TaskQueue queue;
	{
		std::vector<std::jthread> workers;
		for (std::size_t t = 0; t < 4; ++t)
		{
			workers.emplace_back(
				[&queue]
				{
					for (std::size_t i = 0; i < 1000; ++i)
						queue.push([] {});
				});
		}
	}

	int count = 0;
	while (queue.tryPop())
		++count;

	EXPECT_EQ(count, 4000);
}
