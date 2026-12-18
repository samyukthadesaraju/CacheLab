
#ifndef CACHE_HPP
#define CACHE_HPP

#include <list>
#include <string>
#include <unordered_map>
#include <optional>
#include <cstddef>
#include <chrono>
#include <mutex>

class Cache {
private:
    std::size_t hits_ = 0;
    std::size_t misses_ = 0;
    std::size_t evictions_ = 0;

    mutable std::mutex mutex_;

    struct Entry {
        std::string key;
        std::string value;
        std::optional<std::chrono::steady_clock::time_point> expiry;
    };

    using ListIterator = std::list<Entry>::iterator;

    std::size_t capacity_;

    // Front = Most Recently Used
    // Back = Least Recently Used
    std::list<Entry> items_;

    // Maps keys to their positions in the linked list
    std::unordered_map<std::string, ListIterator> index_;

public:
    explicit Cache(std::size_t capacity);
    std::size_t hits() const;
    std::size_t misses() const;
    std::size_t evictions() const;

    // SET without expiration
    void set(const std::string& key, const std::string& value);

    // SET with TTL
    void set(
        const std::string& key,
        const std::string& value,
        std::chrono::seconds ttl
    );

    std::optional<std::string> get(const std::string& key);

    bool erase(const std::string& key);

    std::size_t size() const;

    void setInternal(
    const std::string& key,
    const std::string& value,
    std::optional<std::chrono::steady_clock::time_point> expiry
);

};

#endif
