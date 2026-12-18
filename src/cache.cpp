
#include "cache.hpp"

#include <iterator>

// Constructor
Cache::Cache(std::size_t capacity)
    : capacity_(capacity) {
}

// Internal SET implementation
void Cache::setInternal(
    const std::string& key,
    const std::string& value,
    std::optional<std::chrono::steady_clock::time_point> expiry
) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (capacity_ == 0) {
        return;
    }

    auto it = index_.find(key);

    // Update existing entry.
    if (it != index_.end()) {
        it->second->value = value;
        it->second->expiry = expiry;

        items_.splice(items_.begin(), items_, it->second);
        return;
    }

    // Insert new entry at MRU position.
    items_.push_front(Entry{key, value, expiry});
    index_[key] = items_.begin();

    // Evict LRU if capacity is exceeded.
    if (items_.size() > capacity_) {
        const std::string& lruKey = items_.back().key;

        index_.erase(lruKey);
        items_.pop_back();

        evictions_++;
    }
}

// SET without expiration
void Cache::set(const std::string& key, const std::string& value) {
    setInternal(key, value, std::nullopt);
}

// SET with TTL
void Cache::set(
    const std::string& key,
    const std::string& value,
    std::chrono::seconds ttl
) {
    auto expiry = std::chrono::steady_clock::now() + ttl;

    setInternal(key, value, expiry);
}

// GET operation
std::optional<std::string> Cache::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = index_.find(key);

    if (it == index_.end()) {
        misses_++;
        return std::nullopt;
    }

    // Check whether the entry has expired.
    if (it->second->expiry.has_value() &&
        std::chrono::steady_clock::now() >= it->second->expiry.value()) {

        items_.erase(it->second);
        index_.erase(it);

        misses_++;
        return std::nullopt;
    }

    // Move accessed entry to MRU position.
    items_.splice(items_.begin(), items_, it->second);

    hits_++;

    return it->second->value;
}

// DELETE operation
bool Cache::erase(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = index_.find(key);

    if (it == index_.end()) {
        return false;
    }

    items_.erase(it->second);
    index_.erase(it);

    return true;
}

// SIZE operation
std::size_t Cache::size() const {
    std::lock_guard<std::mutex> lock(mutex_);

    return items_.size();
}

//STATISTIC GETTERS
std::size_t Cache::hits() const {
    std::lock_guard<std::mutex> lock(mutex_);

    return hits_;
}

std::size_t Cache::misses() const {
    std::lock_guard<std::mutex> lock(mutex_);

    return misses_;
}

std::size_t Cache::evictions() const {
    std::lock_guard<std::mutex> lock(mutex_);

    return evictions_;
}