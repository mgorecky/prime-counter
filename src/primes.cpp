#include "primes/primes.hpp"
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>
#include <algorithm>
#include <stdexcept>

namespace
{
void requireValidThreadCount(std::int32_t threadCount)
{
	if (threadCount <= 0)
		throw std::invalid_argument("threadCount must be at least 1");
}
} // namespace

bool isPrime(std::int32_t n)
{
	if (n < 2)
		return false;

	for (std::int64_t i = 2; i * i <= n; ++i)
	{
		if (n % i == 0)
			return false;
	}

	return true;
}

std::size_t countPrimes(std::int32_t from, std::int32_t to)
{
	std::size_t count = 0;
	for (std::int32_t n = from; n < to; ++n)
	{
		if (isPrime(n))
			++count;
	}

	return count;
}

std::size_t countPrimesMutex(std::int32_t from, std::int32_t to, std::int32_t threadCount)
{
	requireValidThreadCount(threadCount);

	std::mutex m;
	std::size_t count = 0;
	const std::int32_t step = (to - from) / threadCount;

	{
		std::vector<std::jthread> workers;
		workers.reserve(static_cast<std::size_t>(threadCount));
		for (std::int32_t t = 0; t < threadCount; ++t)
		{
			const std::int32_t begin = from + t * step;
			const std::int32_t end = (t == threadCount - 1) ? to : begin + step;

			workers.emplace_back(
				[&count, &m, begin, end]
				{
					for (std::int32_t n = begin; n < end; ++n)
					{
						if (isPrime(n))
						{
							std::lock_guard lock(m);
							++count;
						}
					}
				});
		}
	}

	return count;
}

std::size_t countPrimesAtomic(std::int32_t from, std::int32_t to, std::int32_t threadCount)
{
	requireValidThreadCount(threadCount);

	std::atomic<std::size_t> count = 0;
	const std::int32_t step = (to - from) / threadCount;

	{
		std::vector<std::jthread> workers;
		workers.reserve(static_cast<std::size_t>(threadCount));
		for (std::int32_t t = 0; t < threadCount; ++t)
		{
			const std::int32_t begin = from + t * step;
			const std::int32_t end = (t == threadCount - 1) ? to : begin + step;

			workers.emplace_back(
				[&count, begin, end]
				{
					for (std::int32_t n = begin; n < end; ++n)
					{
						if (isPrime(n))
						{
							++count;
						}
					}
				});
		}
	}

	return count;
}

std::size_t countPrimesLocal(std::int32_t from, std::int32_t to, std::int32_t threadCount)
{
	requireValidThreadCount(threadCount);

	std::atomic<std::size_t> count = 0;
	const std::int32_t step = (to - from) / threadCount;

	{
		std::vector<std::jthread> workers;
		workers.reserve(static_cast<std::size_t>(threadCount));
		for (std::int32_t t = 0; t < threadCount; ++t)
		{
			const std::int32_t begin = from + t * step;
			const std::int32_t end = (t == threadCount - 1) ? to : begin + step;

			workers.emplace_back(
				[&count, begin, end]
				{
					std::size_t local = 0;
					for (std::int32_t n = begin; n < end; ++n)
					{
						if (isPrime(n))
							++local;
					}

					count += local;
				});
		}
	}

	return count;
}

std::size_t countPrimesDynamic(std::int32_t from, std::int32_t to, std::int32_t threadCount)
{
	requireValidThreadCount(threadCount);

	constexpr std::int64_t chunk = 8192;
	std::atomic<std::size_t> count = 0;
	std::atomic<std::int64_t> next = from;

	{
		std::vector<std::jthread> workers;
		workers.reserve(static_cast<std::size_t>(threadCount));
		for (std::int32_t t = 0; t < threadCount; ++t)
		{
			workers.emplace_back(
				[&count, &next, to]
				{
					std::size_t local = 0;
					while (true)
					{
						const std::int64_t begin = next.fetch_add(chunk);
						if (begin >= to)
							break;

						const std::int64_t end = std::min<std::int64_t>(begin + chunk, to);

						for (std::int64_t n = begin; n < end; ++n)
						{
							if (isPrime(static_cast<std::int32_t>(n)))
								++local;
						}
					}

					count += local;
				});
		}
	}

	return count;
}

std::size_t countPrimesPool(ThreadPool& pool, std::int32_t from, std::int32_t to)
{
	constexpr std::int64_t chunk = 8192;
	std::vector<std::future<std::size_t>> results;

	for (std::int64_t begin = from; begin < to; begin += chunk)
	{
		const std::int64_t end = std::min<std::int64_t>(begin + chunk, to);

		results.push_back(pool.submit(
			[begin, end] {
				return countPrimes(static_cast<std::int32_t>(begin),
								   static_cast<std::int32_t>(end));
			}));
	}

	std::size_t count = 0;
	for (auto& result : results)
		count += result.get();

	return count;
}