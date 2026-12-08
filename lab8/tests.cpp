// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "algorithms.hpp"
#include <algorithm>
#include <climits>
#include <map>
#include <random>

namespace lab8 {
// Прерываем проверку с исключением, если условие нарушено.
static void require(bool ok) {
    // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
    if (!ok) throw std::runtime_error("test failed");
}
// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests() {
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int n = 0; n <= 100; ++n) {
        std::vector<Person> a;
        // Перебираем набор случаев и сверяем результат каждой проверки.
        for (int i = 0; i < n; ++i) a.push_back({"P", i / 3 - 10});
        // Перебираем набор случаев и сверяем результат каждой проверки.
        for (int key = -12; key <= 30; ++key) {
            const bool exists = std::any_of(a.begin(), a.end(),
                [key](const Person& p) { return p.age == key; });
            // Перебираем набор случаев и сверяем результат каждой проверки.
            for (auto result : {binarySearch(a, key),
                                // Запускаем рекурсивный поиск по всему массиву.
                                binarySearchRecursive(a, key)}) {
                require((result >= 0) == exists);
                if (result >= 0) require(a.at(result).age == key);
            }
        }
    }
    const std::vector<Person> extremes{{"A", INT_MIN}, {"B", INT_MAX}};
    require(binarySearch(extremes, INT_MIN) == 0);
    require(binarySearchRecursive(extremes, INT_MAX) == 1);
    bool rejected = false;
    // Исключения из операций передаются соответствующему обработчику.
    try { HashTable invalid(0); }
    catch (const std::invalid_argument&) { rejected = true; }
    require(rejected);
    HashTable collision(5);
    std::vector<int> keys;
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int k = -1000; keys.size() < 6; ++k)
        if (collision.bucket(k) == 4) keys.push_back(k);
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int i = 0; i < 5; ++i) require(collision.insert(keys[i], "old"));
    require(!collision.insert(keys[5], "full"));
    require(!collision.find(keys[5]));
    require(!collision.remove(keys[5]));
    require(collision.insert(keys[4], "updated"));
    require(collision.size() == 5);
    require(collision.remove(keys[0]));
    require(*collision.find(keys[4]) == "updated");
    require(collision.insert(keys[4], "again"));
    require(collision.size() == 4); // Метка удалённой ячейки не должна приводить к созданию дубликата.
    require(collision.insert(keys[5], "reuse"));
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int i = 1; i < 6; ++i) require(collision.remove(keys[i]));
    require(collision.size() == 0 && !collision.find(keys[0]));
    require(collision.insert(INT_MIN, "min"));
    require(collision.insert(INT_MAX, "max"));
    require(*collision.find(INT_MIN) == "min");
    HashTable table(17);
    std::map<int, std::string> reference;
    std::mt19937 rng(808);
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int step = 0; step < 20000; ++step) {
        const int key = static_cast<int>(rng() % 51) - 25;
        const int op = static_cast<int>(rng() % 3);
        if (op == 0) {
            const auto value = std::to_string(step);
            const bool expected = reference.count(key) || reference.size() < 17;
            require(table.insert(key, value) == expected);
            if (expected) reference[key] = value;
        } else if (op == 1) {
            require(table.remove(key) == (reference.erase(key) != 0));
        }
        require(table.size() == reference.size());
        // Перебираем набор случаев и сверяем результат каждой проверки.
        for (int k = -25; k <= 25; ++k) {
            const auto* value = table.find(k);
            auto it = reference.find(k);
            require((value != nullptr) == (it != reference.end()));
            if (value) require(*value == it->second);
        }
    }
}
} // пространство имён lab8
