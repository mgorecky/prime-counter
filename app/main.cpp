#include "primes/primes.hpp"
#include <print>
#include <chrono>
#include <string_view>
#include "primes/thread_pool.hpp"

int main()
{
	auto measure = [](std::string_view name, auto function)
	{
		auto start = std::chrono::steady_clock::now();
		std::size_t result = function();
		auto end = std::chrono::steady_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

		std::println("{}: found {} prime numbers in {}", name, result, duration);
	};

	measure("single core", [] { return countPrimes(0, 5000000); });

	for (std::int32_t threads : {2, 4, 6, 8, 16})
	{
		std::println("--- {} threads", threads);
		measure("mutex", [threads] { return countPrimesMutex(0, 5000000, threads); });
		measure("atomic", [threads] { return countPrimesAtomic(0, 5000000, threads); });
		measure("local", [threads] { return countPrimesLocal(0, 5000000, threads); });
		measure("dynamic", [threads] { return countPrimesDynamic(0, 5000000, threads); });

		ThreadPool pool(threads);
		measure("pool", [&pool] { return countPrimesPool(pool, 0, 5000000); });
	}

	return 0;
}