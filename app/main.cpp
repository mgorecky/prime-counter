#include "primes/primes.hpp"
#include <print>
#include <chrono>

int main()
{
	auto start = std::chrono::steady_clock::now();
	std::size_t result = countPrimes(0, 5000000);
	auto end = std::chrono::steady_clock::now();

	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	std::println("found {} prime numbers in {}", result, duration);

	return 0;
}