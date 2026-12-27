set(BENCHMARK_ENABLE_TESTING OFF)
set(BENCHMARK_ENABLE_INSTALL OFF)

include(FetchContent)
FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.4
    GIT_SHALLOW TRUE
    SYSTEM
)
FetchContent_MakeAvailable(benchmark)

add_executable(primes_bench primes_bench.cpp)
target_link_libraries(primes_bench PRIVATE primes benchmark::benchmark_main)
