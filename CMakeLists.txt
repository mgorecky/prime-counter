cmake_minimum_required(VERSION 3.28)
project(prime-counter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(primes src/primes.cpp src/task_queue.cpp src/thread_pool.cpp src/parse.cpp)
target_include_directories(primes PUBLIC include)

find_package(Threads REQUIRED)
target_link_libraries(primes PUBLIC Threads::Threads)


add_executable(prime-counter app/main.cpp)
target_link_libraries(prime-counter PRIVATE primes)

target_compile_options(primes PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
target_compile_options(prime-counter PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

option(PRIMES_BUILD_BENCHMARKS "Build benchmarks" OFF)
if(PRIMES_BUILD_BENCHMARKS)
    add_subdirectory(bench)
endif()
