# Лабораторная работа №8

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 8

Двоичный поиск и хеш таблицы

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать итеративный и рекурсивный двоичный поиск записи Person по возрасту, а также хеш-таблицу с целочисленным ключом, строковым значением и линейным пробированием. Проверить граничные случаи и сравнить время поиска при 1000, 10000 и 100000 элементах.

## 2 Теоретическая часть

Двоичный поиск работает в массиве, упорядоченном по тому же ключу, по которому выполняется поиск. На каждом шаге сравнение со средним элементом исключает половину интервала. В реализации используется полуинтервал [left, right), а середина вычисляется как left + (right - left) / 2. Пустой интервал означает отсутствие ключа. При повторяющемся возрасте возвращается любое совпадение.

Хеш-таблица преобразует ключ в индекс массива. Коллизия возникает при совпадении начальных индексов разных ключей. Метод цепочек хранит записи в списках бакетов. Открытая адресация размещает все записи в массиве; линейное пробирование проверяет следующие позиции с переходом через конец массива.

Ячейки имеют три состояния: Empty, Occupied и Deleted. Поиск останавливается на Empty, но проходит через Deleted. Удаление сохраняет цепочку пробирования. Вставка запоминает первую удалённую ячейку и продолжает поиск существующего ключа, чтобы обновление не создало дубликат. Каждый проход ограничен размером таблицы.

## 3 Постановка задачи

Вариант 8. Часть 1: struct Person, поиск по возрасту. Часть 2: линейное пробирование, ключ int, значение string. Часть 3: сравнение двоичного поиска и хеш-таблицы для N = 1000, 10000, 100000; таблица и график зависимости времени от N.

Дополнительно реализована рекурсивная версия поиска. Хеш-таблица поддерживает insert, find и remove. Повторная вставка обновляет значение. При отсутствии ключа поиск возвращает nullptr, двоичный поиск - индекс -1. Вставка в полную таблицу возвращает false; нулевая ёмкость вызывает invalid_argument. Динамическое расширение для этого варианта не требуется.

Хеш-функция смешивает 32 бита ключа операциями XOR, сдвигами и умножением в uint32_t, затем берёт остаток по ёмкости. Беззнаковая арифметика определена по модулю 2^32, поэтому отрицательные ключи и INT_MIN обрабатываются без abs и переполнения знакового типа. Смешивание уменьшает регулярность последовательных ключей, но не исключает коллизии.

## 4 Листинг программы

Полные тексты исходников и проверок.

### algorithms.hpp

```cpp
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
```

### tests.cpp

```cpp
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
```

### main.cpp

```cpp
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "algorithms.hpp"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>

using namespace lab8;
volatile std::uint64_t checksumSink = 0;
template<class Lookup>
// Измеряем серии запросов, исключая прогрев из итоговой медианы.
double measure(const std::vector<int>& queries, Lookup lookup) {
    std::vector<double> times;
    for (int repeat = 0; repeat < 8; ++repeat) {
        std::uint64_t checksum = 0;
        const auto start = std::chrono::steady_clock::now();
        for (int key : queries) checksum += lookup(key);
        const auto stop = std::chrono::steady_clock::now();
        checksumSink = checksum;
        if (repeat) times.push_back(
            std::chrono::duration<double, std::micro>(stop - start).count());
    }
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}
// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main(int argc, char** argv) {
    // Исключения из операций передаются соответствующему обработчику.
    try {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (argc > 2) throw std::invalid_argument("Usage: lab8 [csv_directory]");
        runTests();
        std::cout << "Lab 8 | Variant 8 | All tests passed\n";
        std::vector<Person> people{{"Anna", 18}, {"Boris", 21},
                                  {"Daniil", 21}, {"Elena", 35}};
        for (int age : {18, 21, 35, 99}) {
            const auto i = binarySearch(people, age);
            const auto r = binarySearchRecursive(people, age);
            std::cout << "Age " << age << ": iterative=" << i
                      << " recursive=" << r;
            if (i >= 0) std::cout << " name=" << people[i].name;
            std::cout << '\n';
        }
        HashTable demo(5);
        for (int key : {10, 20, -5})
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!demo.insert(key, std::to_string(key)))
                throw std::runtime_error("demo insertion failed");
        demo.insert(20, "twenty");
        std::cout << "Key 20 after update: " << *demo.find(20) << '\n';
        demo.remove(20);
        std::cout << "Key 20 after removal: "
                  << (demo.find(20) ? "found" : "not found") << '\n';
        std::ofstream csv;
        if (argc > 1) {
            csv.open(std::filesystem::path(argv[1]) / "benchmark.csv");
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!csv) throw std::runtime_error("cannot open benchmark.csv");
            csv << "n,queries,scenario,algorithm,median_us,load_factor\n";
        }
        std::mt19937 rng(808);
        std::cout << "10000 queries; median of 7 runs; time in us\n";
        std::cout << "N scenario iterative recursive hash load\n";
        for (int n : {1000, 10000, 100000}) {
            std::vector<Person> a;
            HashTable hash(static_cast<std::size_t>(n) * 2 + 1);
            for (int i = 0; i < n; ++i) {
                // Искусственные значения возраста позволяют измерить стоимость поиска при заданном N.
                a.push_back({"Person" + std::to_string(i), i * 2});
                // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
                if (!hash.insert(i * 2, a.back().name))
                    throw std::runtime_error("benchmark insertion failed");
            }
            for (const std::string scenario : {"hit", "miss", "mixed"}) {
                std::vector<int> queries;
                for (int i = 0; i < 10000; ++i) {
                    int key = static_cast<int>(rng() % n) * 2;
                    if (scenario == "miss" || (scenario == "mixed" && i % 2))
                        ++key;
                    queries.push_back(key);
                }
                // Проверяем каждый запрос вне измеряемого участка.
                for (int key : queries) {
                    const bool expected = key % 2 == 0;
                    if ((binarySearch(a, key) >= 0) != expected ||
                        (binarySearchRecursive(a, key) >= 0) != expected ||
                        (hash.find(key) != nullptr) != expected)
                        throw std::runtime_error("benchmark validation failed");
                }
                auto iter = [&](int k) -> std::uint64_t {
                    const auto i = binarySearch(a, k);
                    return i < 0 ? 0 : a[i].name.size();
                };
                auto recur = [&](int k) -> std::uint64_t {
                    const auto i = binarySearchRecursive(a, k);
                    return i < 0 ? 0 : a[i].name.size();
                };
                auto lookup = [&](int k) -> std::uint64_t {
                    const auto* v = hash.find(k); return v ? v->size() : 0;
                };
                const double ti = measure(queries, iter);
                const double tr = measure(queries, recur);
                const double th = measure(queries, lookup);
                const std::string names[]{"iterative", "recursive", "hash"};
                const double values[]{ti, tr, th};
                if (csv.is_open())
                    for (int j = 0; j < 3; ++j)
                        csv << n << ",10000," << scenario << ',' << names[j]
                            << ',' << std::fixed << std::setprecision(3)
                            << values[j] << ',' << hash.loadFactor() << '\n';
                std::cout << n << ' ' << scenario << ' ' << std::fixed
                          << std::setprecision(3) << ti << ' ' << tr << ' '
                          << th << ' ' << hash.loadFactor() << '\n';
            }
        }
        if (csv.is_open()) {
            csv.flush();
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!csv) throw std::runtime_error("CSV write failed");
            std::cout << "benchmark.csv saved. ";
        }
        std::cout << "Checksum: " << checksumSink << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
```

## 5 Результаты работы

Запуск завершился сообщением All tests passed. Возраста 18, 21 и 35 найдены, для возраста 99 обе реализации вернули -1. При возрасте 21 возвращена запись Daniil. После обновления ключ 20 содержит twenty, после удаления он не найден.

![Результат работы 1](screenshots/results.png)

Рисунок 1 - Сохранённый фактический вывод программы.

Проверены массивы длины 0..100 с повторяющимися возрастами и отсутствующими ключами, крайние int, нулевая ёмкость, полный цикл пробирования и переход через конец массива. Отдельно проверены обновление после удаления, повторное использование Deleted и удаление всех записей. Для таблицы выполнены 20000 случайных операций с сопоставлением всех 51 ключа с эталоном std::map после каждого шага. Проверки работают и при NDEBUG.

## 6 Анализ сложности

| Алгоритм | Среднее время | Худшее время | Доп память |
| --- | --- | --- | --- |
| Двоичный итеративный | O(log n) | O(log n) | O(1) |
| Двоичный рекурсивный | O(log n) | O(log n) | O(log n) стек |
| Хеш поиск и удаление | O(1)* | O(m) | O(1) |
| Хеш вставка | O(1)* + O(L) | O(m + L) | O(L) копия |

m - ёмкость таблицы, L - длина строкового значения. Средняя оценка со звёздочкой предполагает хорошее распределение и коэффициент загрузки, отделённый от 1; большое число Deleted также ухудшает поиск. В худшем случае просматриваются все m ячеек. При m = Θ(n) это O(n). Удаление включает освобождение строкового значения. Хранение таблицы требует O(m + сумма длин строк); массив Person - O(n + сумма длин имён). Лучший случай двоичного поиска и поиска в таблице O(1).

## 7 Методика измерений

Windows x64, Zig 0.13.0 c++ (Clang), C++17, -O2 -Wall -Wextra -Werror -pedantic. Таймер steady_clock. Каждый результат - медиана семи серий после одного прогрева, каждая серия содержит 10000 запросов. Генератор mt19937, seed 808. Все три метода получают одинаковые запросы в пределах сценария.

В массиве находятся Person с ключами age = 2i и именами Personi. Для больших N возраст является синтетическим числовым ключом, а не реалистичным возрастом человека. Демонстрация выше использует обычные возраста. Хеш-таблица хранит те же ключи и имена, ёмкость 2N + 1, загрузка около 0,5.

Сценарии hit - только существующие чётные ключи, miss - только отсутствующие нечётные, mixed - чередование попаданий и промахов. Формирование данных, заполнение таблицы, генерация запросов и проверки исключены из замера. Внутри замера выполняется поиск и суммирование длины найденного имени. Контрольная сумма записывается в volatile, что сохраняет наблюдаемый результат вычислений. Измеряется серия целиком, не один запрос.

![Результат работы 2](screenshots/benchmark.png)

Рисунок 2 - Фактические результаты замеров в микросекундах.

## 8 Сравнение производительности

| N | Сценарий | Итерат мкс | Рекурс мкс | Хеш мкс |
| --- | --- | --- | --- | --- |
| 1000 | hit | 973.700 | 778.000 | 138.800 |
| 1000 | miss | 794.200 | 797.400 | 202.500 |
| 1000 | mixed | 749.100 | 700.800 | 115.300 |
| 10000 | hit | 1013.600 | 1008.000 | 138.800 |
| 10000 | miss | 935.400 | 890.000 | 223.000 |
| 10000 | mixed | 845.900 | 912.600 | 153.800 |
| 100000 | hit | 2072.100 | 2303.300 | 350.700 |
| 100000 | miss | 1832.300 | 2676.200 | 754.200 |
| 100000 | mixed | 2228.200 | 2370.800 | 513.400 |

Хеш-таблица быстрее обеих реализаций двоичного поиска во всех девяти сценариях данного запуска. При промахах линейное пробирование может просматривать несколько занятых ячеек до Empty. Поиск в большем массиве затрагивает больше уровней и менее локальные области памяти. Время зависит от кеша и нагрузки; эти результаты не являются универсальным рейтингом.

## 9 График зависимости времени от N

![Результат работы 3](screenshots/performance.png)

Рисунок 3 - Медианное время серии из 10000 запросов, мкс. По горизонтали три категории N: 1000, 10000, 100000; расстояния между категориями одинаковы. Шкалы времени панелей различаются.

Двоичный поиск подходит для уже отсортированных данных и требует мало дополнительной памяти. Хеш-таблица ускоряет точечный поиск при контролируемой загрузке, но требует свободных ячеек и не сохраняет порядок ключей. Сортировка и построение таблицы не входят в приведённое время; при единичном запросе стоимость подготовки может определить выбор метода.

## 10 Ответы на контрольные вопросы

1 Условие двоичного поиска

Массив должен быть упорядочен по ключу поиска с согласованным отношением сравнения. Здесь это неубывание возраста.

2 Сложность двоичного поиска

Худшее время O(log n): после k шагов остаётся примерно n / 2^k элементов. Лучший случай O(1), когда совпал средний элемент.

3 Итерация и рекурсия

Итерация изменяет границы в цикле и требует O(1) памяти. Рекурсия выражает ту же логику вызовами и требует O(log n) стека без оптимизации хвостовых вызовов.

4 Вычисление середины

Сумма left + right может переполниться. Формула left + (right - left) / 2 безопасна при корректном полуинтервале 0 &lt;= left &lt;= right &lt;= size.

5 Хеш таблица

Ассоциативная структура с массивом ячеек, хеш-функцией, ключами, значениями и способом разрешения коллизий.

6 Требования к хеш функции

Детерминированность, быстрое вычисление, равномерное распределение для ожидаемых ключей. Равные ключи должны иметь одинаковый хеш.

7 Коллизия

Разные ключи дают один индекс. Используются цепочки, линейное или квадратичное пробирование, двойное хеширование.

8 Цепочки и открытая адресация

Цепочки размещают записи в отдельных узлах бакетов. Открытая адресация хранит их в одном массиве и ищет свободную ячейку по последовательности проб. Для вставки нового ключа нужна свободная ячейка.

9 Кластеризация

Первичная - образование длинных непрерывных групп при линейном пробировании. Вторичная - одинаковые последовательности проб у ключей с одинаковым начальным хешем, например при квадратичном пробировании.

10 Сложность хеш таблицы

Ожидаемые O(1) для поиска и удаления при хорошей хеш-функции и ограниченной загрузке. В открытой адресации худшее O(m), где m - ёмкость. При m = Θ(n) это O(n); копирование строки при вставке добавляет O(L).

11 Выбор метода поиска

Двоичный поиск удобен для отсортированного массива, упорядоченного обхода и диапазонных запросов. Хеш-таблица удобна для частых точных запросов и изменений без требования порядка; важны стоимость подготовки и память.

12 Коэффициент загрузки

α = n / m, число записей к числу ячеек. При приближении α к 1 открытая адресация делает больше проб. Deleted не входит в n, но тоже удлиняет поиск.

13 Рехеширование

Создаётся новый массив, все Occupied заново вставляются по новому модулю, Deleted отбрасываются. Ожидаемая стоимость O(n + m) при хорошей хеш-функции; единичное расширение не O(1), хотя вставка может быть амортизированно O(1).

14 Размер таблицы

Выбирают с запасом под допустимую загрузку. Простое число уменьшает некоторые регулярные совпадения при простом модульном хеше, но не обязательно для смешивающей функции. Шаг 1 проходит все ячейки при любой положительной ёмкости.

15 Хеширование строк

Можно последовательно накапливать h = h * 31 + byte в беззнаковом типе и затем брать остаток по ёмкости. Символы следует трактовать как unsigned char. Стоимость O(L); равенство полного ключа всё равно проверяется.

## 11 Выводы

Выполнены все три части варианта 8. Реализованы две формы поиска Person по возрасту и хеш-таблица int → string с линейным пробированием. Удалённые ячейки сохраняют цепочки поиска; заполненная таблица не вызывает бесконечный цикл. Граничные и случайные проверки прошли. На фактических сериях из 10000 запросов таблица с загрузкой около 0,5 быстрее двоичного поиска, используя больше памяти. Среднее O(1) для таблицы зависит от распределения ключей и загрузки, а двоичный поиск гарантирует O(log n).

## 12 Репозиторий и запуск

https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab8

Сборка: `g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab8`. Запуск: `./lab8` (PowerShell: `.\lab8.exe`). Демонстрация и измерения выводятся в консоль; без аргументов файлы не создаются. Для дополнительной выгрузки CSV передайте единственным аргументом существующий каталог вне папки сдачи. Ошибки открытия или записи выгрузки и неудачные проверки завершают программу с кодом 1.
