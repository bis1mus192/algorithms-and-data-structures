#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab8 {
struct Person { std::string name; int age; };
using Index = std::ptrdiff_t;

// Input must be sorted by age. Return any match, or -1.
inline Index binarySearch(const std::vector<Person>& a, int age) {
    std::size_t left = 0, right = a.size();
    while (left < right) {
        const auto mid = left + (right - left) / 2;
        if (a[mid].age == age) return static_cast<Index>(mid);
        if (a[mid].age < age) left = mid + 1;
        else right = mid;
    }
    return -1;
}
inline Index recursiveRange(const std::vector<Person>& a, int age,
                            std::size_t left, std::size_t right) {
    if (left == right) return -1;
    const auto mid = left + (right - left) / 2;
    if (a[mid].age == age) return static_cast<Index>(mid);
    return a[mid].age < age ? recursiveRange(a, age, mid + 1, right)
                           : recursiveRange(a, age, left, mid);
}
inline Index binarySearchRecursive(const std::vector<Person>& a, int age) {
    return recursiveRange(a, age, 0, a.size());
}

// Fixed capacity: insertion reports a full table instead of looping forever.
class HashTable {
    enum class State { Empty, Occupied, Deleted };
    struct Entry {
        int key = 0;
        std::string value;
        State state = State::Empty;
    };
    std::vector<Entry> table_;
    std::size_t count_ = 0;
public:
    explicit HashTable(std::size_t capacity) : table_(capacity) {
        if (capacity == 0) throw std::invalid_argument("zero capacity");
    }
    std::size_t size() const { return count_; }
    std::size_t capacity() const { return table_.size(); }
    double loadFactor() const {
        return static_cast<double>(count_) / capacity();
    }
    // Unsigned arithmetic handles negative keys, including INT_MIN.
    std::size_t bucket(int key) const {
        std::uint32_t x = static_cast<std::uint32_t>(key);
        x ^= x >> 16; x *= 0x7feb352dU;
        x ^= x >> 15; x *= 0x846ca68bU;
        x ^= x >> 16;
        return static_cast<std::size_t>(x) % capacity();
    }
    bool insert(int key, const std::string& value) {
        const auto m = capacity();
        auto firstDeleted = m;
        auto pos = bucket(key);
        for (std::size_t i = 0; i < m; ++i) {
            auto& entry = table_[pos];
            if (entry.state == State::Occupied && entry.key == key) {
                entry.value = value; return true;
            }
            if (entry.state == State::Deleted && firstDeleted == m)
                firstDeleted = pos;
            if (entry.state == State::Empty) {
                const auto dest = firstDeleted == m ? pos : firstDeleted;
                table_[dest] = {key, value, State::Occupied};
                ++count_; return true;
            }
            pos = pos + 1 == m ? 0 : pos + 1;
        }
        if (firstDeleted != m) {
            table_[firstDeleted] = {key, value, State::Occupied};
            ++count_; return true;
        }
        return false;
    }
    const std::string* find(int key) const {
        auto pos = bucket(key);
        for (std::size_t i = 0; i < capacity(); ++i) {
            const auto& entry = table_[pos];
            if (entry.state == State::Empty) return nullptr;
            if (entry.state == State::Occupied && entry.key == key)
                return &entry.value;
            pos = pos + 1 == capacity() ? 0 : pos + 1;
        }
        return nullptr;
    }
    bool remove(int key) {
        auto pos = bucket(key);
        for (std::size_t i = 0; i < capacity(); ++i) {
            auto& entry = table_[pos];
            if (entry.state == State::Empty) return false;
            if (entry.state == State::Occupied && entry.key == key) {
                entry.state = State::Deleted;
                entry.value.clear(); --count_; return true;
            }
            pos = pos + 1 == capacity() ? 0 : pos + 1;
        }
        return false;
    }
};
void runTests();
} // namespace lab8
