#include "primes/primes.hpp"
#include "primes/thread_pool.hpp"
#include <benchmark/benchmark.h>
#include <cstdint>

void BM_Single(benchmark::State& state)
{
	const auto to = static_cast<std::int32_t>(state.range(0));

	for (auto _ : state)
		benchmark::DoNotOptimize(countPrimes(0, to));
}

void BM_Dynamic(benchmark::State& state)
{
	const auto to = static_cast<std::int32_t>(state.range(0));
	const auto threads = static_cast<std::int32_t>(state.range(1));

	for (auto _ : state)
		benchmark::DoNotOptimize(countPrimesDynamic(0, to, threads));
}

void BM_Pool(benchmark::State& state)
{
	const auto to = static_cast<std::int32_t>(state.range(0));
	const auto threads = static_cast<std::int32_t>(state.range(1));

	ThreadPool pool(threads);

	for (auto _ : state)
		benchmark::DoNotOptimize(countPrimesPool(pool, 0, to));
}

BENCHMARK(BM_Single)->Arg(20000)->Arg(5000000)->Unit(benchmark::kMillisecond)->UseRealTime();
BENCHMARK(BM_Dynamic)
	->ArgsProduct({{20000, 5000000}, {2, 4, 8, 16}})
	->Unit(benchmark::kMillisecond)
	->UseRealTime();
BENCHMARK(BM_Pool)
	->ArgsProduct({{20000, 5000000}, {2, 4, 8, 16}})
	->Unit(benchmark::kMillisecond)
	->UseRealTime();