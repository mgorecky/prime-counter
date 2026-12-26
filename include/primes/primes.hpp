#pragma once
#include <cstdint>
#include <cstddef>

bool isPrime(std::int32_t n);
std::size_t countPrimes(std::int32_t from, std::int32_t to);
std::size_t countPrimesParallel(std::int32_t from, std::int32_t to, std::int32_t threadCount);
