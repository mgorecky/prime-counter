#include "primes/primes.hpp"
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

TEST(IsPrime, RejectsNegativeNumbers)
{
	EXPECT_FALSE(isPrime(-7));
}

TEST(IsPrime, RejectNumbersBelow2)
{
	for (std::int32_t n : {0, 1})
		EXPECT_FALSE(isPrime(n));
}

TEST(IsPrime, AcceptsOnlyEvenPrime)
{
	EXPECT_TRUE(isPrime(2));
}

TEST(IsPrime, AcceptsPrimes)
{
	for (std::int32_t n : {3, 5, 7, 11, 13, 97, 7919})
		EXPECT_TRUE(isPrime(n)) << "n = " << n;
}

TEST(IsPrime, RejectsComposites)
{
	for (std::int32_t n : {4, 6, 15, 21, 91, 100, 7917})
		EXPECT_FALSE(isPrime(n)) << "n = " << n;
}

TEST(IsPrime, RejectsSquaresOfPrimes)
{
	for (std::int32_t n : {9, 25, 49})
		EXPECT_FALSE(isPrime(n)) << "n = " << n;
}

TEST(IsPrime, AcceptsIntMax)
{
	EXPECT_TRUE(isPrime(std::numeric_limits<std::int32_t>::max()));
}

TEST(CountPrimes, EmptyRange)
{
	EXPECT_EQ(countPrimes(10, 10), 0);
}

TEST(CountPrimes, SmallRange)
{
	EXPECT_EQ(countPrimes(0, 10), 4);
}

TEST(CountPrimes, UpperBoundIsExcluded)
{
	EXPECT_EQ(countPrimes(0, 7), 3);
	EXPECT_EQ(countPrimes(0, 8), 4);
}

TEST(CountPrimes, AdjacentRangesSumToWhole)
{
	EXPECT_EQ(countPrimes(0, 7) + countPrimes(7, 14), countPrimes(0, 14));
}

TEST(CountPrimesParallel, MatchesSequentialVersion)
{
	for (std::int32_t threads : {1, 2, 3, 8})
	{
		EXPECT_EQ(countPrimesMutex(0, 100000, threads), countPrimes(0, 100000));
		EXPECT_EQ(countPrimesAtomic(0, 100000, threads), countPrimes(0, 100000));
		EXPECT_EQ(countPrimesLocal(0, 100000, threads), countPrimes(0, 100000));
		EXPECT_EQ(countPrimesDynamic(0, 100000, threads), countPrimes(0, 100000));
	}
}

TEST(CountPrimesParallel, RangeNotStartingAtZero)
{
	EXPECT_EQ(countPrimesMutex(100, 200, 4), countPrimes(100, 200));
	EXPECT_EQ(countPrimesAtomic(100, 200, 4), countPrimes(100, 200));
	EXPECT_EQ(countPrimesLocal(100, 200, 4), countPrimes(100, 200));
	EXPECT_EQ(countPrimesDynamic(100, 200, 4), countPrimes(100, 200));
}

TEST(CountPrimesParallel, RejectsInvalidThreadCount)
{
	for (std::int32_t threads : {0, -1})
	{
		EXPECT_THROW(countPrimesMutex(0, 100, threads), std::invalid_argument);
		EXPECT_THROW(countPrimesAtomic(0, 100, threads), std::invalid_argument);
		EXPECT_THROW(countPrimesLocal(0, 100, threads), std::invalid_argument);
		EXPECT_THROW(countPrimesDynamic(0, 100, threads), std::invalid_argument);
	}
}

TEST(CountPrimesParallel, RangeEndingAtIntMax)
{
	constexpr std::int32_t to = std::numeric_limits<std::int32_t>::max();
	constexpr std::int32_t from = to - 20000;
	EXPECT_EQ(countPrimesDynamic(from, to, 4), countPrimes(from, to));
}

TEST(CountPrimesPool, RangeEndingAtIntMax)
{
	constexpr std::int32_t to = std::numeric_limits<std::int32_t>::max();
	constexpr std::int32_t from = to - 20000;

	ThreadPool pool(4);
	EXPECT_EQ(countPrimesPool(pool, from, to), countPrimes(from, to));
}

TEST(CountPrimesPool, MatchesSequentialVersion)
{
	ThreadPool pool(4);
	EXPECT_EQ(countPrimesPool(pool, 0, 100000), countPrimes(0, 100000));
	EXPECT_EQ(countPrimesPool(pool, 100, 200), countPrimes(100, 200));
	EXPECT_EQ(countPrimesPool(pool, 10, 10), 0);
}
