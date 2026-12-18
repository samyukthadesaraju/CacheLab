# CacheLab

A lightweight, Redis-inspired, in-memory key-value cache engine built using C++.

CacheLab started as an exploration of the LRU Cache problem and grew into a project to understand how caching systems work internally, including data structures, expiration policies, concurrency, and performance.

## Features

- **Key-Value Storage:** Store, retrieve, update, and delete key-value pairs.
- **Fast Lookups:** Uses `std::unordered_map` for average O(1) key lookups.
- **LRU Eviction:** Uses `std::list` to track usage and evict the least recently used entry when capacity is exceeded.
- **TTL Expiration:** Supports time-based expiration using `std::chrono::steady_clock`.
- **Thread Safety:** Uses `std::mutex` to protect shared cache operations.
- **Cache Statistics:** Tracks hits, misses, and capacity-based evictions.
- **Interactive CLI:** Provides a terminal interface to interact with the cache.
- **Automated Tests:** Includes tests for core operations, eviction, expiration, and concurrent access.
- **Performance Benchmarking:** Measures SET and GET operation throughput and latency.

## Tech Stack

- C++
- C++20
- Standard Template Library (STL)
- CMake
- MinGW / GCC
- Git

## Project Structure

```text
CacheLab/
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── include/
│   └── cache.hpp
│
├── src/
│   ├── main.cpp
│   └── cache.cpp
│
├── tests/
│   └── cache_tests.cpp
│
└── benchmarks/
    └── cache_benchmark.cpp
```

## Getting Started

### Prerequisites

- C++20 compatible compiler
- CMake 3.20 or newer
- MinGW or another supported C++ toolchain

### Build

Clone the repository:

```bash
git clone <YOUR_REPOSITORY_URL>
cd CacheLab
```

Configure the project:

```bash
cmake -S . -B build -G "MinGW Makefiles"
```

Build all targets:

```bash
cmake --build build
```

### Run the application

```powershell
.\build\CacheLab.exe
```

## CLI Commands

| Command | Description |
|---|---|
| `SET <key> <value>` | Insert or update an entry |
| `SET <key> <value> TTL <seconds>` | Insert an entry with expiration |
| `GET <key>` | Retrieve an entry |
| `DELETE <key>` | Delete an entry |
| `SIZE` | Display the number of stored entries |
| `STATS` | Display cache statistics |
| `HELP` | Display available commands |
| `EXIT` | Exit CacheLab |

### Example

```text
cache> SET name Alice
OK

cache> GET name
Alice

cache> SET session user123 TTL 30
OK (expires in 30 seconds)

cache> STATS

Cache Statistics
-------------------------
Hits:      1
Misses:    0
Evictions: 0
Size:      2
```

## Testing

Run the automated test executable:

```powershell
.\build\CacheTests.exe
```

The test suite covers:

- Basic SET and GET operations
- LRU eviction
- Updating existing keys
- Missing keys
- Zero-capacity behavior
- TTL expiration
- TTL reset on update
- Concurrent access using multiple threads

## Benchmarking

Run the benchmark executable:

```powershell
.\build\CacheBenchmark.exe
```

Initial benchmark results from a single run on the development machine:

| Operation | Throughput | Average Latency |
|---|---:|---:|
| SET | ~1.07 million ops/sec | ~0.932 µs |
| GET | ~2.17 million ops/sec | ~0.461 µs |

These are preliminary measurements, not production performance claims. More rigorous benchmarking is planned.

## What I Learned

Building CacheLab helped me explore:

- How hash maps and linked lists work together to implement LRU caching.
- How to manage entry expiration using TTL.
- Why synchronization is necessary when multiple threads access shared data.
- How mutexes protect shared resources.
- How to write automated tests for data structures and concurrent operations.
- How to measure execution time and throughput using C++ chrono utilities.
- How to organize a multi-target C++ project using CMake.

## Future Improvements

- Improve benchmark reliability with repeated runs and more workloads.
- Add more comprehensive test coverage.
- Explore more efficient expiration cleanup strategies.
- Introduce network-based client-server communication.
- Compare performance under concurrent workloads.

---

**CacheLab is an educational project inspired by the core mechanisms of in-memory caching systems. It is not intended to be a production-ready replacement for Redis.**