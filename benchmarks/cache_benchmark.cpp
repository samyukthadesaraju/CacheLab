
#include <iostream>
#include <chrono>
#include <string>
#include "cache.hpp"

int main() {
    const std::size_t cacheCapacity = 100000;
    const int operations = 100000;

    Cache cache(cacheCapacity);

    std::cout << "========== CacheLab Benchmark ==========\n";
    std::cout << "Cache capacity: " << cacheCapacity << '\n';
    std::cout << "Operations: " << operations << "\n\n";

    // Benchmark SET operations.
    auto setStart = std::chrono::steady_clock::now();

    for (int i = 0; i < operations; i++) {
        std::string key = "key_" + std::to_string(i);
        std::string value = "value_" + std::to_string(i);

        cache.set(key, value);
    }

    auto setEnd = std::chrono::steady_clock::now();

    // Benchmark GET operations.
    auto getStart = std::chrono::steady_clock::now();

    for (int i = 0; i < operations; i++) {
        std::string key = "key_" + std::to_string(i);

        cache.get(key);
    }

    auto getEnd = std::chrono::steady_clock::now();

    // Calculate durations.
    auto setDuration =
        std::chrono::duration<double>(setEnd - setStart).count();

    auto getDuration =
        std::chrono::duration<double>(getEnd - getStart).count();

    // Calculate throughput.
    double setThroughput = operations / setDuration;
    double getThroughput = operations / getDuration;

    std::cout << "SET Benchmark\n";
    std::cout << "Total time: " << setDuration << " seconds\n";
    std::cout << "Average time: "
              << (setDuration * 1000000 / operations) << " microseconds\n";
    std::cout << "Throughput: " << setThroughput << " operations/second\n\n";

    std::cout << "GET Benchmark\n";
    std::cout << "Total time: " << getDuration << " seconds\n";
    std::cout << "Average time: "
              << (getDuration * 1000000 / operations) << " microseconds\n";
    std::cout << "Throughput: " << getThroughput << " operations/second\n";

    return 0;
}
