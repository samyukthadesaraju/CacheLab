
cmake_minimum_required(VERSION 3.20)

project(CacheLab
    VERSION 1.0
    DESCRIPTION "A thread-safe in-memory key-value cache engine"
    LANGUAGES CXX
)

find_package(Threads REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Main application
add_executable(CacheLab
    src/main.cpp
    src/cache.cpp
)

# Separate test executable
add_executable(CacheTests
    tests/cache_tests.cpp
    src/cache.cpp
)

target_include_directories(CacheLab PRIVATE include)
target_include_directories(CacheTests PRIVATE include)
target_link_libraries(CacheLab PRIVATE Threads::Threads)
target_link_libraries(CacheTests PRIVATE Threads::Threads)

add_executable(CacheBenchmark
    benchmarks/cache_benchmark.cpp
    src/cache.cpp
)

target_include_directories(CacheBenchmark PRIVATE include)
target_link_libraries(CacheBenchmark PRIVATE Threads::Threads)