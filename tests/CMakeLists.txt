include(FetchContent)

set(INSTALL_GTEST OFF)
set(BUILD_GMOCK OFF)

FetchContent_Declare(
	googletest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG v1.17.0
	GIT_SHALLOW TRUE
	SYSTEM
)
FetchContent_MakeAvailable(googletest)

add_executable(primes_tests prime_test.cpp task_queue_test.cpp thread_pool_test.cpp parse_test.cpp)
target_link_libraries(primes_tests PRIVATE primes GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(primes_tests PROPERTIES TIMEOUT 10)
