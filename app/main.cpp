#include "primes/primes.hpp"
#include <print>
#include <chrono>

int main()
{
	{
		auto start = std::chrono::steady_clock::now();
		std::size_t result = countPrimes(0, 5000000);
		auto end = std::chrono::steady_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

		std::println("single core: found {} prime numbers in {}", result, duration);
	}

	{
		for (std::int32_t threads_count : {2, 4, 6, 8, 16})
		{
			auto start = std::chrono::steady_clock::now();
			std::size_t result = countPrimesParallel(0, 5000000, threads_count);
			auto end = std::chrono::steady_clock::now();
			auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

			std::println("{} threads: found {} prime numbers in {}", threads_count, result,
			             duration);
		}
	}

	return 0;
}