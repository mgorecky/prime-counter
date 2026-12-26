#include "primes/task_queue.hpp"
#include <gtest/gtest.h>
#include <thread>
#include <vector>
#include <atomic>

TEST(TaskQueue, EmptyQueueReturnsNothing)
{
	TaskQueue queue;
	queue.close();
	EXPECT_FALSE(queue.waitPop().has_value());
}

TEST(TaskQueue, ReturnsTasksInOrder)
{
	TaskQueue queue;
	std::vector<int> order;
	queue.push([&order] { order.push_back(1); });
	queue.push([&order] { order.push_back(2); });
	queue.close();

	while (auto task = queue.waitPop())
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

	queue.close();
	int count = 0;
	while (queue.waitPop())
		++count;

	EXPECT_EQ(count, 4000);
}

TEST(TaskQueue, CloseKeepsRemainingTasks)
{
	TaskQueue queue;
	queue.push([] {});
	queue.push([] {});
	queue.close();

	EXPECT_TRUE(queue.waitPop().has_value());
	EXPECT_TRUE(queue.waitPop().has_value());
	EXPECT_FALSE(queue.waitPop().has_value());
}

TEST(TaskQueue, CloseWakesWaitingThreads)
{
	TaskQueue queue;
	std::atomic<int> finished = 0;
	{
		std::vector<std::jthread> workers;
		for (std::size_t t = 0; t < 4; ++t)
		{
			workers.emplace_back(
				[&queue, &finished]
				{
					while (queue.waitPop())
					{
					}
					++finished;
				});
		}

		queue.close(); // po pętli, ale jeszcze w tej klamrze
	}
	EXPECT_EQ(finished, 4);
}