
#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>
#include "cache.hpp"
#include <vector>

int main() {

    std::cout << "\nRunning CacheLab tests...\n";

    // TEST 1: Basic SET and GET
    Cache cache(3);

    cache.set("A", "Apple");
    cache.set("B", "Banana");
    cache.set("C", "Cherry");

    assert(cache.size() == 3);
    assert(cache.get("B").value() == "Banana");

    std::cout << "Basic SET and GET passed!\n";


    // TEST 2: LRU eviction
    Cache lruCache(3);

    lruCache.set("A", "Apple");
    lruCache.set("B", "Banana");
    lruCache.set("C", "Cherry");

    // Access A, making it the most recently used.
    lruCache.get("A");

    // Insert D. B should now be evicted.
    lruCache.set("D", "Dragonfruit");

    assert(!lruCache.get("B").has_value());
    assert(lruCache.get("A").has_value());
    assert(lruCache.get("C").has_value());
    assert(lruCache.get("D").has_value());

    std::cout << "LRU eviction passed!\n";


    // TEST 3: Updating existing key
    Cache updateCache(2);

    updateCache.set("A", "Apple");
    updateCache.set("A", "Avocado");

    assert(updateCache.size() == 1);
    assert(updateCache.get("A").value() == "Avocado");

    std::cout << "Update test passed!\n";


    // TEST 4: Missing key
    assert(!updateCache.get("X").has_value());
    assert(!updateCache.erase("X"));

    std::cout << "Missing key test passed!\n";


    // TEST 5: Zero capacity
    Cache zeroCache(0);

    zeroCache.set("A", "Apple");

    assert(zeroCache.size() == 0);
    assert(!zeroCache.get("A").has_value());

    std::cout << "Zero capacity test passed!\n";


    // TEST 6: TTL expiration
    Cache ttlCache(3);

    ttlCache.set("session", "user123", std::chrono::seconds(2));

    assert(ttlCache.get("session").has_value());

    std::this_thread::sleep_for(std::chrono::seconds(3));

    assert(!ttlCache.get("session").has_value());

    std::cout << "TTL expiration test passed!\n";


    // TEST 7: TTL reset
    ttlCache.set("token", "old", std::chrono::seconds(1));

    std::this_thread::sleep_for(std::chrono::milliseconds(600));

    ttlCache.set("token", "new", std::chrono::seconds(2));

    std::this_thread::sleep_for(std::chrono::seconds(1));

    assert(ttlCache.get("token").value() == "new");

    std::cout << "TTL reset test passed!\n";


    // TEST 8: Concurrent access

    Cache concurrentCache(4000);

    const int threadCount = 4;
    const int operationsPerThread = 1000;

    std::vector<std::thread> threads;

    for (int threadId = 0; threadId < threadCount; threadId++) {
        threads.emplace_back([threadId, &concurrentCache]() {

            for (int i = 0; i < 1000; i++) {
                std::string key =
                    "thread" + std::to_string(threadId) + "_key_" + std::to_string(i);

                std::string value =
                    "value_" + std::to_string(i);

                concurrentCache.set(key, value);

                auto result = concurrentCache.get(key);

                assert(result.has_value());
                assert(result.value() == value);
            }
        });
    }

    // Wait for every thread to finish.
    for (std::thread& thread : threads) {
        thread.join();
    }

    assert(concurrentCache.size() == 4000);
    assert(concurrentCache.hits() == 4000);

    std::cout << "Concurrent access test passed!\n";

    std::cout << "\nAll CacheLab tests passed!\n";

    return 0;
}
