#pragma once
#include <cstdint>
#include <cstddef>
#include "primes/thread_pool.hpp"

bool isPrime(std::int32_t n);
std::size_t countPrimes(std::int32_t from, std::int32_t to);
std::size_t countPrimesMutex(std::int32_t from, std::int32_t to, std::int32_t threadCount);
std::size_t countPrimesAtomic(std::int32_t from, std::int32_t to, std::int32_t threadCount);
std::size_t countPrimesLocal(std::int32_t from, std::int32_t to, std::int32_t threadCount);
std::size_t countPrimesDynamic(std::int32_t from, std::int32_t to, std::int32_t threadCount);
std::size_t countPrimesPool(ThreadPool& pool, std::int32_t from, std::int32_t to);
