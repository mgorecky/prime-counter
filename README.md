# prime-counter

[![CI](https://github.com/mgorecky/prime-counter/actions/workflows/ci.yml/badge.svg)](https://github.com/mgorecky/prime-counter/actions/workflows/ci.yml)

A C++23 learning project about multithreading. It counts prime numbers in a range in several ways, from a single-threaded loop to a reusable thread pool, and compares their speed.

The primality test is simple trial division on purpose. The project is about splitting work between threads, not about finding primes as fast as possible.

## What is inside

| Function | How it works |
|---|---|
| `countPrimes` | single thread, used as the reference in tests |
| `countPrimesMutex` | equal ranges, shared counter protected by a mutex |
| `countPrimesAtomic` | equal ranges, shared atomic counter |
| `countPrimesLocal` | equal ranges, one counter per thread, summed at the end |
| `countPrimesDynamic` | threads take chunks of 8192 numbers until the range is done |
| `countPrimesPool` | the same chunks, submitted as tasks to a `ThreadPool` |

`ThreadPool` runs tasks on a fixed number of threads. Its `submit()` returns a `std::future`, which also passes on exceptions. It is built on `TaskQueue`, a blocking queue that uses a mutex and a condition variable.

## Results

Measured with Google Benchmark on an Intel Core i9-12900K with E-cores disabled (8 cores, 16 threads), in WSL2, built with Clang 18 in Release mode.

Range 0 to 5,000,000. One thread takes 807 ms.

| Threads | `countPrimesDynamic` | `countPrimesPool` |
|---:|---:|---:|
| 2 | 448 ms | 482 ms |
| 4 | 253 ms | 266 ms |
| 8 | 142 ms | 143 ms |
| 16 | 104 ms | 103 ms |

Range 0 to 20,000. One thread takes 0.41 ms.

| Threads | `countPrimesDynamic` | `countPrimesPool` |
|---:|---:|---:|
| 2 | 0.32 ms | 0.38 ms |
| 4 | 0.30 ms | 0.31 ms |
| 8 | 0.32 ms | 0.30 ms |
| 16 | 0.48 ms | 0.29 ms |

What I learned from the measurements:

- **Work splitting matters more than the type of counter.** The mutex, atomic and local versions take about the same time. Larger numbers take longer to check, so with equal ranges the first threads finish early and wait. Small chunks fix that.
- **Creating threads has a cost.** For the small range, `countPrimesDynamic` on 16 threads is slower than a single thread. The pool avoids this, because its threads already exist.

## Build and run

You need Clang 18, CMake 3.28, Ninja and the GCC 14 standard library (for `<print>`). On Ubuntu 24.04:

```bash
sudo apt-get install clang cmake ninja-build g++-14
```

Build and count the primes from 0 up to, but not including, 5,000,000 on 16 threads:

```bash
cmake --preset release
cmake --build --preset release
./build/release/prime-counter 0 5000000 16
```

Without arguments the program compares all versions. To run the benchmarks:

```bash
./build/release/bench/primes_bench
```

## Tests

```bash
ctest --preset release
```

The tests use GoogleTest and also run the whole program with valid and invalid arguments. GitHub Actions runs them on every pull request with four presets:

| Preset | Purpose |
|---|---|
| `debug` | no optimization |
| `release` | full optimization, also builds the benchmarks |
| `asan` | AddressSanitizer and UndefinedBehaviorSanitizer |
| `tsan` | ThreadSanitizer, finds data races |

## Known limitations

- Calling `countPrimesPool` from a task that runs in the same pool can deadlock.
- In the equal-range versions, `to - from` must fit in `std::int32_t`.
