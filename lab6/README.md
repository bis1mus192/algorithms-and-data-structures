# Лабораторная работа №6

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 6

Рекурсивные алгоритмы и простые сортировки

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать факториал, число сочетаний, разложение на слагаемые и подмножества рекурсивно. Сравнить пузырьковую сортировку, вставки, обычный и устойчивый выбор. Проверить корректность и оценить время и память.

## 2 Теоретическая часть

Рекурсивная функция решает задачу через подзадачи меньшего размера. Базовый случай завершает вызовы; шаг рекурсии приближает аргументы к нему. При прямой рекурсии функция вызывает себя, при косвенной вызовы проходят через другие функции. Стек вызовов хранит аргументы, локальные данные и точку возврата.

Поиск с возвратом строит частичное решение, рекурсивно продолжает его и отменяет последнее действие перед проверкой другого варианта. Мемоизация сохраняет ответы уже решённых подзадач и устраняет повторные вычисления.

Пузырьковая сортировка меняет соседние элементы, вставки помещают ключ в отсортированный префикс, выбор ищет минимум суффикса. Устойчивость сохраняет порядок равных ключей. Для устойчивого выбора вместо обмена выполняется сдвиг элементов.

## 3 Постановка задачи

Вычислить факториал рекурсивно; для сравнения реализовать итеративный вариант.

Вычислить C(n,k) рекурсивно по формуле Паскаля с мемоизацией; сравнить с итеративным вычислением.

Вывести разложения n на положительные неубывающие слагаемые, включая само число, без повторов перестановок.

Сгенерировать все подмножества набора различных элементов, включая пустое и полное.

Реализовать три простые сортировки и дополнительную устойчивую сортировку выбором; сравнить время, сравнения и перемещения на четырёх типах массивов.

## 4 Алгоритмы и область определения

Факториал

База: 0! = 1! = 1. Шаг: n! = n · (n - 1)!. Результат имеет тип uint64_t; допустимы n от 0 до 20. Значение 20! равно 2432902008176640000; 21! уже не помещается. Итеративная версия накапливает произведение в цикле.

Число сочетаний

Базы: C(n,0) = C(n,n) = 1. Шаг: C(n,k) = C(n - 1,k - 1) + C(n - 1,k). Используется r = min(k,n - k) и таблица ранее вычисленных значений. Допустимы 0 &lt;= k &lt;= n &lt;= 67: C(67,33) = 14226520737620288370 помещается в uint64_t. Итеративный алгоритм обновляет одну строку треугольника Паскаля справа налево, сохраняя значения предыдущей строки.

Разложение на слагаемые

Поддерживаются остаток суммы, минимально допустимое слагаемое и текущий путь. При нулевом остатке путь передаётся обработчику результата. На каждом уровне выбирается x не меньше предыдущего слагаемого, после рекурсии x удаляется из пути. Это исключает повторы вида 2 + 3 и 3 + 2. Для 0 существует одно пустое разложение; допустимы 0 &lt;= n &lt;= 30.

Все подмножества

Для каждой позиции выполняются две ветви: не включать и включить элемент. Когда обработаны все позиции, выдаётся текущее подмножество. Допустимо не более 20 элементов; для пустого входа выдаётся один пустой результат. Выбор идёт по позициям: при одинаковых входных значениях видимые результаты могут совпадать. Демонстрация использует различные значения.

Устойчивый выбор и обработка ошибок

На шаге i выбирается первый минимум суффикса, затем элементы интервала [i, best) сдвигаются вправо, а минимум записывается в i. Равные ключи не обгоняют друг друга. Недопустимые аргументы числовых функций и генераторов вызывают std::out_of_range. Генераторы не сохраняют весь вывод: обработчик получает ссылку на временный путь и должен копировать её содержимое для последующего хранения.

## 5 Листинг программы

algorithms.hpp содержит четыре рекурсивных алгоритма и четыре сортировки; tests.cpp - проверки; main.cpp - демонстрацию и измерения. std::vector используется как хранилище. Библиотечные сортировки применены только для подготовки данных, эталонных проверок и вычисления медианы замеров.

algorithms.hpp

```cpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>
 
namespace lab6 {
using U64 = std::uint64_t;
inline void factorialDomain(int n) {
    if (n < 0 || n > 20) throw std::out_of_range("factorial: 0 <= n <= 20");
}
inline U64 factorialStep(int n) {
    if (n <= 1) return 1; // Базовый случай: 0! = 1! = 1.
    return static_cast<U64>(n) * factorialStep(n - 1);
}
inline U64 factorialRecursive(int n) {
    factorialDomain(n); return factorialStep(n);
}
inline U64 factorialIterative(int n) {
    factorialDomain(n); U64 result = 1;
    for (int i = 2; i <= n; ++i) result *= static_cast<U64>(i);
    return result;
}
inline void chooseDomain(int n, int k) {
    if (n < 0 || n > 67 || k < 0 || k > n)
        throw std::out_of_range("choose: 0 <= k <= n <= 67");
}
// Рекурсия Паскаля с мемоизацией: одинаковая подзадача вычисляется один раз.
inline U64 chooseStep(int n, int k, std::vector<std::vector<U64>>& memo) {
    if (k == 0 || k == n) return 1;
    U64& cell = memo[n][k];
    if (cell == 0) cell = chooseStep(n-1, k-1, memo) + chooseStep(n-1, k, memo);
    return cell;
}
inline U64 chooseRecursive(int n, int k) {
    chooseDomain(n, k); k = std::min(k, n-k);
    std::vector<std::vector<U64>> memo(n+1, std::vector<U64>(k+1, 0));
    return chooseStep(n, k, memo);
}
inline U64 chooseIterative(int n, int k) {
    chooseDomain(n, k); k = std::min(k, n-k);
    std::vector<U64> row(k+1, 0); row[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = std::min(i, k); j >= 1; --j) row[j] += row[j-1];
    return row[k];
}
// Неубывающие положительные слагаемые исключают перестановочные повторы.
// Callback получает временное представление пути, для хранения нужна копия.
template<class Emit>
void partitionStep(int rest, int minimum, std::vector<int>& path, Emit& emit) {
    if (rest == 0) { emit(path); return; }
```

algorithms.hpp продолжение

```cpp
    for (int x = minimum; x <= rest; ++x) {
        path.push_back(x);
        partitionStep(rest-x, x, path, emit);
        path.pop_back(); // Возврат к состоянию до выбора x.
    }
}
template<class Emit> void partitions(int n, Emit emit) {
    if (n < 0 || n > 30) throw std::out_of_range("partitions: 0 <= n <= 30");
    std::vector<int> path; path.reserve(n);
    partitionStep(n, 1, path, emit);
}
// На каждом уровне элемент либо исключён, либо включён.
template<class T, class Emit>
void subsetStep(const std::vector<T>& input, std::size_t i,
                std::vector<T>& path, Emit& emit) {
    if (i == input.size()) { emit(path); return; }
    subsetStep(input, i+1, path, emit);
    path.push_back(input[i]);
    subsetStep(input, i+1, path, emit);
    path.pop_back();
}
template<class T, class Emit> void subsets(const std::vector<T>& input, Emit emit) {
    if (input.size() > 20) throw std::out_of_range("subsets: size <= 20");
    std::vector<T> path; path.reserve(input.size());
    subsetStep(input, 0, path, emit);
}
 
// Счётчики учитывают только сравнения ключей и записи элементов.
// Обмен учитывается как три перемещения, включая временную переменную.
struct Stats { U64 comparisons = 0, moves = 0; };
template<class T, class Less = std::less<T>>
Stats bubbleSort(std::vector<T>& a, Less less = {}) {
    Stats s;
    for (std::size_t end = a.size(); end > 1; --end) {
        bool swapped = false;
        for (std::size_t j = 1; j < end; ++j) {
            ++s.comparisons;
            if (less(a[j], a[j-1])) {
                std::swap(a[j], a[j-1]); s.moves += 3; swapped = true;
            }
        }
        if (!swapped) break;
    }
    return s;
}
template<class T, class Less = std::less<T>>
Stats insertionSort(std::vector<T>& a, Less less = {}) {
    Stats s;
    for (std::size_t i = 1; i < a.size(); ++i) {
        T key = a[i]; ++s.moves;
        std::size_t j = i;
        while (j > 0) {
```

algorithms.hpp продолжение

```cpp
            ++s.comparisons;
            if (!less(key, a[j-1])) break;
            a[j] = a[j-1]; ++s.moves; --j;
        }
        a[j] = key; ++s.moves;
    }
    return s;
}
template<class T, class Less = std::less<T>>
Stats selectionSort(std::vector<T>& a, Less less = {}) {
    Stats s;
    for (std::size_t i = 0; i < a.size(); ++i) {
        std::size_t best = i;
        for (std::size_t j = i+1; j < a.size(); ++j) {
            ++s.comparisons;
            if (less(a[j], a[best])) best = j;
        }
        if (best != i) { std::swap(a[i], a[best]); s.moves += 3; }
    }
    return s;
}
template<class T, class Less = std::less<T>>
Stats stableSelectionSort(std::vector<T>& a, Less less = {}) {
    Stats s;
    for (std::size_t i = 0; i < a.size(); ++i) {
        std::size_t best = i;
        for (std::size_t j = i+1; j < a.size(); ++j) {
            ++s.comparisons;
            if (less(a[j], a[best])) best = j; // Первый минимум, не последний.
        }
        if (best != i) {
            T key = a[best]; ++s.moves;
            // Вместо обмена сдвигаем интервал, сохраняя порядок равных ключей.
            for (std::size_t j = best; j > i; --j) {
                a[j] = a[j-1]; ++s.moves;
            }
            a[i] = key; ++s.moves;
        }
    }
    return s;
}
struct Record {
    int key; int id;
    bool operator==(const Record& other) const {
        return key == other.key && id == other.id;
    }
};
struct ByKey {
    bool operator()(const Record& a, const Record& b) const { return a.key < b.key; }
};
void runTests();
} // namespace lab6
```

tests.cpp

```cpp
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <numeric>
#include <set>
#include "algorithms.hpp"
 
namespace lab6 {
template<class F> void rejects(F f) {
    bool caught = false;
    try { f(); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);
}
void runTests() {
    for (int n = 0; n <= 20; ++n)
        assert(factorialRecursive(n) == factorialIterative(n));
    assert(factorialRecursive(0) == 1);
    assert(factorialRecursive(20) == UINT64_C(2432902008176640000));
    rejects([] { factorialRecursive(-1); });
    rejects([] { factorialIterative(21); });
    rejects([] { factorialRecursive(21); });
    rejects([] { chooseRecursive(68, 1); });
    rejects([] { chooseRecursive(5, 6); });
    rejects([] { chooseIterative(5, -1); });
    for (int n = 0; n <= 67; ++n) {
        for (int k = 0; k <= n; ++k) {
            U64 c = chooseRecursive(n, k);
            assert(c == chooseIterative(n, k));
            assert(c == chooseRecursive(n, n-k));
            if (k > 0 && k < n)
                assert(c == chooseRecursive(n-1, k-1) + chooseRecursive(n-1, k));
        }
    }
    assert(chooseRecursive(67, 33) == UINT64_C(14226520737620288370));
    const int known[] = {1,1,2,3,5,7,11,15,22,30,42};
    for (int n = 0; n <= 10; ++n) {
        std::set<std::vector<int>> seen; int count = 0;
        partitions(n, [&](const auto& path) {
            ++count;
            assert(std::accumulate(path.begin(), path.end(), 0) == n);
            assert(std::is_sorted(path.begin(), path.end()));
            assert(std::all_of(path.begin(), path.end(), [](int x) { return x > 0; }));
            assert(seen.insert(path).second);
        });
        assert(count == known[n]);
    }
    rejects([] { partitions(-1, [](const auto&) {}); });
    rejects([] { partitions(31, [](const auto&) {}); });
```

tests.cpp продолжение

```cpp
    int partitionCount = 0;
    partitions(30, [&](const auto&) { ++partitionCount; });
    assert(partitionCount == 5604);
    for (int n = 0; n <= 10; ++n) {
        std::vector<int> input(n); std::iota(input.begin(), input.end(), 0);
        std::set<std::vector<int>> seen;
        subsets(input, [&](const auto& path) {
            assert(std::is_sorted(path.begin(), path.end()));
            assert(seen.insert(path).second);
        });
        assert(seen.size() == (std::size_t{1} << n));
    }
    rejects([] { subsets(std::vector<int>(21), [](const auto&) {}); });
    std::size_t subsetCount = 0;
    subsets(std::vector<int>(20), [&](const auto&) { ++subsetCount; });
    assert(subsetCount == (std::size_t{1} << 20));
    // Исчерпывающая проверка всех 1093 массивов длины 0..6 над {-1,0,1}.
    // Метки исходных позиций позволяют одновременно проверить устойчивость.
    std::size_t tested = 0;
    for (int n = 0, variants = 1; n <= 6; ++n, variants *= 3) {
        for (int mask = 0; mask < variants; ++mask) {
            int value = mask; std::vector<Record> input;
            for (int i = 0; i < n; ++i) {
                input.push_back({value%3-1, i}); value /= 3;
            }
            auto expected = input;
            std::stable_sort(expected.begin(), expected.end(), ByKey{});
            auto a = input; bubbleSort(a, ByKey{}); assert(a == expected);
            a = input; insertionSort(a, ByKey{}); assert(a == expected);
            a = input; stableSelectionSort(a, ByKey{}); assert(a == expected);
            a = input; selectionSort(a, ByKey{});
            assert(std::is_sorted(a.begin(), a.end(), ByKey{}));
            auto byId = [](const Record& x, const Record& y) { return x.id < y.id; };
            std::sort(a.begin(), a.end(), byId); assert(a == input);
            ++tested;
        }
    }
    assert(tested == 1093);
    std::vector<Record> unstable = {{2,0},{2,1},{1,2}};
    selectionSort(unstable, ByKey{});
    assert((unstable == std::vector<Record>{{1,2},{2,1},{2,0}}));
    std::vector<int> ordered(100); std::iota(ordered.begin(), ordered.end(), 0);
    auto a = ordered; auto b = ordered; auto c = ordered;
    assert(bubbleSort(a).comparisons == 99);
    assert(insertionSort(b).comparisons == 99);
    assert(stableSelectionSort(c).comparisons == 4950);
}
} // namespace lab6
```

main.cpp

```cpp
#include "algorithms.hpp"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
 
using namespace lab6;
using Clock = std::chrono::steady_clock;
volatile U64 sink = 0;
template<class T> void print(const std::vector<T>& a, const char* sep = " ") {
    if (a.empty()) { std::cout << "{}"; return; }
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (i) std::cout << sep;
        std::cout << a[i];
    }
}
void printRecords(const std::vector<Record>& a) {
    for (const auto& x : a) std::cout << '(' << x.key << ',' << char('A'+x.id) << ") ";
    std::cout << '\n';
}
using Sort = Stats (*)(std::vector<int>&, std::less<int>);
const Sort sorts[] = {bubbleSort<int>, insertionSort<int>, selectionSort<int>,
                      stableSelectionSort<int>};
const char* names[] = {"bubble", "insertion", "selection", "stable_selection"};
void benchmarkSorts(const std::string& directory) {
    std::ofstream csv(directory + "/benchmark.csv");
    if (!csv) throw std::runtime_error("Cannot open benchmark.csv");
    csv << "dataset,n,algorithm,median_us,comparisons,moves\n";
    std::cout << "\nSORT BENCHMARK: n=1500, seed=806, median of 7 runs\n";
    std::cout << "Copy and verification excluded; counters included.\n";
    std::cout << "dataset    algorithm          us      comparisons  moves\n";
    std::mt19937 rng(806);
    for (const std::string type : {"random", "sorted", "reverse", "nearly"}) {
        std::vector<int> input(1500);
        for (int& x : input) x = static_cast<int>(rng()%10001)-5000;
        if (type != "random") std::sort(input.begin(), input.end());
        if (type == "reverse") std::reverse(input.begin(), input.end());
        if (type == "nearly")
            for (int i = 0; i < 15; ++i)
                std::swap(input[rng()%input.size()], input[rng()%input.size()]);
        auto expected = input; std::sort(expected.begin(), expected.end());
        for (int k = 0; k < 4; ++k) {
            std::vector<double> times; Stats stats;
            for (int run = 0; run < 8; ++run) { // Первый запуск - прогрев.
                auto a = input;
                auto start = Clock::now(); stats = sorts[k](a, std::less<int>{});
                auto stop = Clock::now();
                if (a != expected) throw std::logic_error("Sort benchmark failed");
                sink ^= static_cast<U64>(a.front());
                if (run) times.push_back(
                    std::chrono::duration<double, std::micro>(stop-start).count());
            }
            std::sort(times.begin(), times.end()); double median = times[3];
            std::cout << std::left << std::setw(11) << type << std::setw(19) << names[k]
                      << std::right << std::setw(9) << median << std::setw(13)
                      << stats.comparisons << std::setw(10) << stats.moves << '\n';
            csv << type << ",1500," << names[k] << ',' << median << ','
                << stats.comparisons << ',' << stats.moves << '\n';
        }
    }
    if (!csv) throw std::runtime_error("Cannot write benchmark.csv");
```

main.cpp продолжение

```cpp
}
template<class F> double perCallNs(F f, int repeats) {
    std::vector<double> samples;
    for (int run = 0; run < 8; ++run) {
        auto start = Clock::now();
        for (int i = 0; i < repeats; ++i) sink ^= f();
        auto stop = Clock::now();
        if (run) samples.push_back(
            std::chrono::duration<double, std::nano>(stop-start).count()/repeats);
    }
    std::sort(samples.begin(), samples.end()); return samples[3];
}
void benchmarkRecursion(const std::string& directory) {
    std::ofstream csv(directory + "/recursion_benchmark.csv");
    if (!csv) throw std::runtime_error("Cannot open recursion_benchmark.csv");
    csv << "task,recursive_ns,iterative_ns\n";
    volatile int n = 20, cn = 30, ck = 15;
    double fr = perCallNs([&] { return factorialRecursive(n); }, 100000);
    double fi = perCallNs([&] { return factorialIterative(n); }, 100000);
    double cr = perCallNs([&] { return chooseRecursive(cn, ck); }, 1000);
    double ci = perCallNs([&] { return chooseIterative(cn, ck); }, 1000);
    std::cout << "\nRECURSION VS ITERATION (median ns/call, 7 batches)\n";
    std::cout << "factorial(20): recursive=" << fr << ", iterative=" << fi << '\n';
    std::cout << "C(30,15): memo recursive=" << cr << ", iterative=" << ci << '\n';
    csv << "factorial(20)," << fr << ',' << fi << '\n';
    csv << "choose(30;15)," << cr << ',' << ci << '\n';
    if (!csv) throw std::runtime_error("Cannot write recursion_benchmark.csv");
}
int main(int argc, char** argv) {
    try {
        const std::string dir = argc > 1 ? argv[1] : ".";
        runTests();
        std::cout << "Lab 6 / Variant 8\n";
        std::cout << "0! = " << factorialRecursive(0) << "; 5! = " << factorialRecursive(5)
                  << "; 20! = " << factorialRecursive(20) << '\n';
        std::cout << "C(5,2) = " << chooseRecursive(5,2)
                  << "; C(67,33) = " << chooseRecursive(67,33) << '\n';
        std::size_t count = 0;
        std::cout << "Partitions of 5 (positive, nondecreasing):\n";
        partitions(5, [&](const auto& path) {
            print(path," + "); std::cout << '\n'; ++count;
        });
        std::cout << "Partition count: " << count << "\nSubsets of {1,2,3}:\n";
        count = 0;
        subsets(std::vector<int>{1,2,3}, [&](const auto& path) {
            print(path); std::cout << '\n'; ++count;
        });
        std::cout << "Subset count: " << count << '\n';
        std::vector<Record> original = {{2,0},{2,1},{1,2}};
        auto ordinary = original, stable = original;
        selectionSort(ordinary, ByKey{}); stableSelectionSort(stable, ByKey{});
        std::cout << "Original:         "; printRecords(original);
        std::cout << "Selection:        "; printRecords(ordinary);
        std::cout << "Stable selection: "; printRecords(stable);
        std::cout << "Tests: PASS (1093 arrays; recursion; limits; stability)\n";
        std::cout << std::fixed << std::setprecision(2);
        benchmarkSorts(dir); benchmarkRecursion(dir);
        std::cout << "All checks: PASS\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
```

## 6 Результаты работы

Получено 7 разложений числа 5 и 8 подмножеств набора {1,2,3}. На записях (2,A), (2,B), (1,C) обычный выбор меняет порядок A и B; устойчивая версия сохраняет его.

![Результат работы 1](screenshots/results.png)

Рисунок 1 - Фактический вывод рекурсивных алгоритмов и демонстрации устойчивости.

## 7 Проверка корректности

Проверены все 1093 массива длины от 0 до 6 над значениями {-1,0,1}. В качестве метки использован исходный индекс. Пузырьковая, вставками и устойчивый выбор совпали с эталоном std::stable_sort по ключу. Для обычного выбора проверены упорядоченность и сохранение всех записей; отдельный пример подтверждает его неустойчивость.

Факториалы сравниваются для всех n от 0 до 20, дополнительно проверены известные значения и исключения. Для всех 0 &lt;= k &lt;= n &lt;= 67 проверены равенство итеративному результату, симметрия и формула Паскаля. Верхняя граница C(67,33) проверена по известной константе.

Для разложений n от 0 до 10 проверены сумма, положительность, неубывание, уникальность и известные количества p(n). Для n = 30 получено 5604 результата. Подмножества различных элементов проверены по уникальности и числу 2^m до m = 10; верхняя граница m = 20 даёт 1048576 позиционных результатов. Проверены пустые входы и недопустимые аргументы.

Assert активны независимо от NDEBUG. При ошибке проверки процесс завершается неуспешно. Итог фактического запуска: Tests: PASS и All checks: PASS. Сборка выполнена Zig 0.13.0 c++ (Clang), Windows x64, C++17, -O2 -Wall -Wextra -Werror -pedantic без предупреждений.

## 8 Анализ сложности рекурсивных алгоритмов

Обозначения: r = min(k,n - k), p(n) - число разбиений целого n, m - число элементов входного набора. Стоимость одной операции с uint64_t считается постоянной. Память для хранения потребителем всех выданных результатов в таблице не учитывается.

| Алгоритм | Время | Дополнительная память |
| --- | --- | --- |
| Факториал рекурсивно | O(n) | O(n) стек |
| Факториал итеративно | O(n) | O(1) |
| C(n,k) с мемоизацией | O(n(r + 1)) | O(n(r + 1)), стек O(n) |
| C(n,k) итеративно | O(n(r + 1)) | O(r + 1) |
| Разложения с выводом | O(n p(n)), верхняя оценка | O(n) путь и стек |
| Подмножества с выводом | O(m 2^m) | O(m) путь и стек |

Факториал делает один рекурсивный вызов с меньшим n. Для сочетаний память и время ограничены размером таблицы; каждая достигнутая ячейка вычисляется один раз. Без мемоизации рекурсия Паскаля повторяла бы одни и те же подзадачи.

Для разложений учтён вывод до n слагаемых на результат. Дерево подмножеств содержит 2^(m + 1) - 1 вызовов; без копирования или печати путей обход занимает O(2^m), а вывод всех элементов требует O(m 2^m). Для нулевого размера генераторы работают за O(1).

## 9 Сравнение сортировок

Таблица 1 - Теоретические оценки для данной реализации. Входной массив не входит в дополнительную память.

| Алгоритм | Лучший | Средний | Худший | Память | Устойчивость |
| --- | --- | --- | --- | --- | --- |
| Пузырьковая | O(n) | O(n²) | O(n²) | O(1) | Да |
| Вставками | O(n) | O(n²) | O(n²) | O(1) | Да |
| Выбором | O(n²) | O(n²) | O(n²) | O(1) | Нет |
| Устойчивый выбор | O(n²) | O(n²) | O(n²) | O(1) | Да |

Пузырьковая сортировка завершается после прохода без обменов. Во вставках равный ключ не сдвигается, что обеспечивает устойчивость. Обе версии выбора всегда выполняют n(n - 1)/2 сравнений; устойчивый выбор может потребовать квадратичного числа сдвигов вместо линейного числа обменов обычной версии.

Методика: n = 1500, генератор mt19937 с seed = 806, целые значения в [-5000,5000]. Для каждой формы массива все четыре алгоритма получают одинаковые данные. Обратный массив невозрастающий и допускает равные значения. Почти отсортированный массив создаётся 15 случайными обменами отсортированного массива.

Сделан один прогрев и семь измерений steady_clock; в таблице указана медиана времени в микросекундах. Создание копии и проверка результата исключены из интервала, счётчики включены. Сравнение - вызов компаратора; перемещение - запись элемента, обмен учитывается как три перемещения. Измерения зависят от текущей нагрузки и не дают универсального рейтинга.

## 10 Фактические замеры сортировок

Таблица 2 - Медиана семи измерений при n = 1500. Сравнения и перемещения для каждого массива детерминированы.

| Данные | Алгоритм | Время мкс | Сравнения | Перемещения |
| --- | --- | --- | --- | --- |
| Случайный | Пузырьковая | 1221.80 | 1122170 | 1672461 |
| Случайный | Вставками | 295.50 | 558981 | 560485 |
| Случайный | Выбором | 454.50 | 1124250 | 4479 |
| Случайный | Устойчивый выбор | 486.70 | 1124250 | 560475 |
| Прямой | Пузырьковая | 0.50 | 1499 | 0 |
| Прямой | Вставками | 2.20 | 1499 | 2998 |
| Прямой | Выбором | 391.50 | 1124250 | 0 |
| Прямой | Устойчивый выбор | 375.30 | 1124250 | 0 |
| Обратный | Пузырьковая | 1725.20 | 1124250 | 3372363 |
| Обратный | Вставками | 570.60 | 1124245 | 1127119 |
| Обратный | Выбором | 440.30 | 1124250 | 2406 |
| Обратный | Устойчивый выбор | 459.40 | 1124250 | 1127119 |
| Почти упоряд. | Пузырьковая | 465.90 | 1072569 | 55014 |
| Почти упоряд. | Вставками | 12.80 | 19837 | 21336 |
| Почти упоряд. | Выбором | 387.00 | 1124250 | 51 |
| Почти упоряд. | Устойчивый выбор | 399.80 | 1124250 | 21254 |

Случайный массив: минимальная медиана в этом запуске у алгоритма «Вставками» - 295.50 мкс.

Прямой массив: минимальная медиана в этом запуске у алгоритма «Пузырьковая» - 0.50 мкс.

Обратный массив: минимальная медиана в этом запуске у алгоритма «Выбором» - 440.30 мкс.

Почти упоряд. массив: минимальная медиана в этом запуске у алгоритма «Вставками» - 12.80 мкс.

На прямом массиве пузырьковая сортировка и вставки выполнили по 1499 сравнений; обе версии выбора - 1124250. На почти упорядоченном массиве вставки использовали 19837 сравнений. Устойчивость выбора достигнута ценой сдвигов: на случайном массиве выполнено 560475 перемещений против 4479 у обычного выбора.

## 11 Вывод измерений

![Результат работы 2](screenshots/benchmark.png)

Рисунок 2 - Фактический вывод измерений сортировок и сравнения рекурсии с итерацией.

## 12 Сравнение рекурсии и итерации

Таблица 3 - Медиана наносекунд на один вызов по семи сериям после прогрева. Для факториала серия содержит 100000 вызовов, для сочетаний - 1000. Аргументы читаются из volatile, результат включается в volatile-контрольную сумму.

| Задача | Рекурсивно нс | Итеративно нс |
| --- | --- | --- |
| Факториал 20 | 5.58 | 7.23 |
| C(30,15) | 4604.50 | 274.10 |

Измерены публичные функции целиком: в сочетаниях включены выделение и инициализация таблицы или строки; в обоих случаях включены проверка аргументов, вызов и контрольная сумма. Поэтому различие времени отражает не только накладные расходы вызовов. Для короткого факториала оптимизатор может преобразовать рекурсию, и рекурсивная запись в данном запуске быстрее цикла. По этому результату нельзя заключать, что рекурсия в общем случае быстрее итерации.

Для сочетаний итеративный вариант использует одну строку и избегает рекурсивных обращений к двумерной таблице. Его временная оценка того же порядка, но дополнительная память меньше. Для генерации разложений и подмножеств рекурсия непосредственно отражает дерево решений, а размер полного вывода быстро растёт независимо от формы реализации.

## 13 Ответы на контрольные вопросы

1 Что такое рекурсия

Метод решения задачи через вызов функции для меньших подзадач. Рекурсивная функция содержит базовый случай и шаг, который приближает параметры к завершению.

2 Зачем нужен базовый случай

Он возвращает результат без нового рекурсивного вызова. Без достижимого базового случая вызовы продолжаются до переполнения стека.

3 Прямая и косвенная рекурсия

Прямая вызывает саму функцию. Косвенная проходит через цепочку других функций, например A вызывает B, а B вызывает A.

4 Хвостовая рекурсия

Рекурсивный вызов является последним действием функции. Компилятор может заменить его переходом и сократить расход стека, но стандарт C++ такой оптимизации не гарантирует.

5 Сложность наивного Фибоначчи

При F(n) = F(n - 1) + F(n - 2) повторяются одинаковые подзадачи. Число вызовов растёт экспоненциально: Θ(φ^n), где φ приблизительно 1,618; O(2^n) - допустимая верхняя оценка. Глубина стека O(n).

6 Оптимизация Фибоначчи

Мемоизация вычисляет каждое значение один раз: O(n) времени и памяти. Итеративная версия хранит два последних значения и использует O(1) памяти. Быстрое удвоение требует O(log n) арифметических шагов.

7 Рекурсия и итерация

Рекурсия хранит состояние в кадрах вызовов, итерация - в переменных цикла или явном стеке. Рекурсивная запись удобна для деревьев и поиска с возвратом; итерация часто уменьшает расход памяти и накладные расходы.

8 Сложность пузырьковой сортировки

В среднем и худшем случае O(n²). Лучший случай O(n) достигается на упорядоченном массиве, если после прохода без обменов выполняется досрочный выход.

9 Вставки и выбор

Вставки сдвигают элементы отсортированного префикса, находя место очередному ключу. Выбор ищет минимум суффикса и ставит его в начало. Вставки адаптивны к малому числу инверсий, выбор делает квадратичное число сравнений всегда.

10 Устойчивость простых сортировок

Устойчивость означает сохранение исходного порядка элементов с равными ключами. Пузырьковая и вставками устойчивы при строгом сравнении. Обычный выбор неустойчив; реализованный выбор со сдвигом устойчив.

11 Почти отсортированные данные

Обычно эффективны вставки: время O(n + I), где I - число инверсий. Пузырьковая с ранним выходом также адаптивна, но отдельный далёкий элемент способен потребовать много проходов.

12 Оптимизация пузырьковой сортировки

На каждом проходе сбрасывать признак обменов, уменьшать правую границу и выходить, если обменов не было. Дополнительно можно запоминать позицию последнего обмена.

13 Поиск с возвратом

Последовательно выбрать допустимый вариант, продолжить рекурсивно и отменить выбор при возврате. Такой подход перебирает ветви дерева решений и позволяет отсекать неподходящие продолжения.

14 Рекурсивный обход лабиринта

Проверить границы, стены и посещённость клетки. При достижении финиша вернуть успех; иначе отметить клетку и рекурсивно проверить соседей. Для поиска существования пути DFS с visited имеет время O(V + E); найденный путь не обязательно кратчайший.

15 Ханойские башни

Для n дисков нужно переместить n - 1 диск на вспомогательный стержень, перенести большой и вернуть n - 1 диск на целевой. T(n) = 2T(n - 1) + 1, число ходов 2^n - 1, время Θ(2^n), стек O(n). Для n = 0 ходов нет.

## 14 Выводы

Выполнены четыре рекурсивных задания варианта 8 и реализованы четыре версии простых сортировок. Мемоизация устраняет повторное вычисление сочетаний. Генераторы строят результаты с возвратом, сохраняя в памяти только текущий путь. Устойчивый выбор сохраняет порядок равных ключей за счёт сдвигов и остаётся квадратичным. Проверки подтвердили корректность результатов; измерения показали зависимость скорости от формы входного массива и стоимости перемещений.

## 15 Репозиторий и запуск

https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab6

Сборка: g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab6. Запуск: ./lab6 . (в PowerShell: .\lab6.exe .). Первый аргумент задаёт существующую папку для CSV. Полный вывод сохранён в output.txt; исходные измерения - в benchmark.csv и recursion_benchmark.csv.
