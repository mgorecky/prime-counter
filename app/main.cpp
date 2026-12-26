#include "primes/primes.hpp"
#include <print>
#include <chrono>
#include <string_view>
#include "primes/thread_pool.hpp"
#include <cstdio>
#include "primes/parse.hpp"

void runBenchmark()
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
}

int main(int argc, char* argv[])
{
	if (argc == 1)
	{
		runBenchmark();
		return 0;
	}

	if (argc != 4)
	{
		std::println(stderr, "usage: prime-counter [FROM TO THREADS]");
		return 1;
	}

	const auto from = parseNumber(argv[1]);
	const auto to = parseNumber(argv[2]);
	const auto threads = parseNumber(argv[3]);

	if (!from || !to || !threads)
	{
		std::println(stderr, "error: FROM, TO and THREADS must be whole numbers up to INT_MAX");
		return 1;
	}

	if (*from > *to || *threads < 1 || *threads > 256)
	{
		std::println(stderr, "error: FROM must not be greater than TO, THREADS must be 1-256");
		return 1;
	}

	std::println("{}", countPrimesDynamic(*from, *to, *threads));
	return 0;
}
