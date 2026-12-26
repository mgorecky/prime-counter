#include "primes/primes.hpp"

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
