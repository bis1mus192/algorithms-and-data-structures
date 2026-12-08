#pragma once
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab8 {
struct Person { std::string name; int age; };
using Index = std::ptrdiff_t;

// Входной массив должен быть отсортирован по возрасту. Возвращаем индекс любого совпадения или −1.
inline Index binarySearch(const std::vector<Person>& a, int age) {
    std::size_t left = 0, right = a.size();
    while (left < right) {
        const auto mid = left + (right - left) / 2;
        // Совпадение в середине завершает поиск.
        if (a[mid].age == age) return static_cast<Index>(mid);
        if (a[mid].age < age) left = mid + 1;
        else right = mid;
    }
    return -1;
}
// Проверяем середину диапазона и рекурсивно выбираем подходящую половину.
inline Index recursiveRange(const std::vector<Person>& a, int age,
                            std::size_t left, std::size_t right) {
    // Пустой диапазон означает, что искомый возраст отсутствует.
    if (left == right) return -1;
    const auto mid = left + (right - left) / 2;
    // Совпадение в середине завершает поиск.
    if (a[mid].age == age) return static_cast<Index>(mid);
    return a[mid].age < age ? recursiveRange(a, age, mid + 1, right)
                           // Проверяем середину диапазона и рекурсивно выбираем подходящую половину.
                           : recursiveRange(a, age, left, mid);
}
// Запускаем рекурсивный поиск по всему массиву.
inline Index binarySearchRecursive(const std::vector<Person>& a, int age) {
    // Проверяем середину диапазона и рекурсивно выбираем подходящую половину.
    return recursiveRange(a, age, 0, a.size());
}

// Ёмкость фиксирована: при заполнении таблицы вставка сообщает об отказе и завершает поиск.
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
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (capacity == 0) throw std::invalid_argument("zero capacity");
    }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const { return count_; }
    // Возвращаем количество выделенных ячеек.
    std::size_t capacity() const { return table_.size(); }
    // Вычисляем долю занятых ячеек относительно ёмкости таблицы.
    double loadFactor() const {
        return static_cast<double>(count_) / capacity();
    }
    // Беззнаковая арифметика позволяет обрабатывать отрицательные ключи, включая INT_MIN.
    std::size_t bucket(int key) const {
        std::uint32_t x = static_cast<std::uint32_t>(key);
        x ^= x >> 16; x *= 0x7feb352dU;
        x ^= x >> 15; x *= 0x846ca68bU;
        x ^= x >> 16;
        return static_cast<std::size_t>(x) % capacity();
    }
    // Добавляем ключ или обновляем существующий; дубликат не увеличивает размер.
    bool insert(int key, const std::string& value) {
        const auto m = capacity();
        auto firstDeleted = m;
        auto pos = bucket(key);
        for (std::size_t i = 0; i < m; ++i) {
            auto& entry = table_[pos];
            if (entry.state == State::Occupied && entry.key == key) {
                entry.value = value; return true;
            }
            // Запоминаем удалённую ячейку, продолжая искать возможный дубликат ключа.
            if (entry.state == State::Deleted && firstDeleted == m)
                firstDeleted = pos;
            // Никогда не занятая ячейка завершает цепочку пробирования.
            if (entry.state == State::Empty) {
                const auto dest = firstDeleted == m ? pos : firstDeleted;
                table_[dest] = {key, value, State::Occupied};
                ++count_; return true;
            }
            pos = pos + 1 == m ? 0 : pos + 1;
        }
        // После полного обхода повторно используем ранее удалённую ячейку.
        if (firstDeleted != m) {
            table_[firstDeleted] = {key, value, State::Occupied};
            ++count_; return true;
        }
        return false;
    }
    // Ищем ключ; при отсутствии возвращаем пустой указатель.
    const std::string* find(int key) const {
        auto pos = bucket(key);
        for (std::size_t i = 0; i < capacity(); ++i) {
            const auto& entry = table_[pos];
            // Никогда не занятая ячейка завершает цепочку пробирования.
            if (entry.state == State::Empty) return nullptr;
            if (entry.state == State::Occupied && entry.key == key)
                return &entry.value;
            pos = pos + 1 == capacity() ? 0 : pos + 1;
        }
        return nullptr;
    }
    // Удаляем найденный ключ и обновляем состояние контейнера.
    bool remove(int key) {
        auto pos = bucket(key);
        for (std::size_t i = 0; i < capacity(); ++i) {
            auto& entry = table_[pos];
            // Никогда не занятая ячейка завершает цепочку пробирования.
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
// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests();
} // пространство имён lab8
