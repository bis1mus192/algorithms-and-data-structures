// Встроенные проверки assert должны выполняться и в оптимизированной сборке.
#ifdef NDEBUG
#undef NDEBUG
#endif
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include <cassert>
#include <numeric>
#include <set>
#include "algorithms.hpp"

namespace lab6 {
// Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
template<class F> void rejects(F f) {
    bool caught = false;
    // Исключения из операций передаются соответствующему обработчику.
    try { f(); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);
}
// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests() {
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int n = 0; n <= 20; ++n)
        assert(factorialRecursive(n) == factorialIterative(n));
    assert(factorialRecursive(0) == 1);
    assert(factorialRecursive(20) == UINT64_C(2432902008176640000));
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { factorialRecursive(-1); });
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { factorialIterative(21); });
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { factorialRecursive(21); });
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { chooseRecursive(68, 1); });
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { chooseRecursive(5, 6); });
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { chooseIterative(5, -1); });
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int n = 0; n <= 67; ++n) {
        // Перебираем набор случаев и сверяем результат каждой проверки.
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
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int n = 0; n <= 10; ++n) {
        std::set<std::vector<int>> seen; int count = 0;
        // Проверяем n и запускаем генерацию разбиений с минимальным слагаемым 1.
        partitions(n, [&](const auto& path) {
            ++count;
            assert(std::accumulate(path.begin(), path.end(), 0) == n);
            assert(std::is_sorted(path.begin(), path.end()));
            assert(std::all_of(path.begin(), path.end(), [](int x) { return x > 0; }));
            assert(seen.insert(path).second);
        });
        assert(count == known[n]);
    }
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { partitions(-1, [](const auto&) {}); });
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { partitions(31, [](const auto&) {}); });
    int partitionCount = 0;
    // Проверяем n и запускаем генерацию разбиений с минимальным слагаемым 1.
    partitions(30, [&](const auto&) { ++partitionCount; });
    assert(partitionCount == 5604);
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int n = 0; n <= 10; ++n) {
        std::vector<int> input(n); std::iota(input.begin(), input.end(), 0);
        std::set<std::vector<int>> seen;
        // Ограничиваем размер перебора и запускаем построение подмножеств.
        subsets(input, [&](const auto& path) {
            assert(std::is_sorted(path.begin(), path.end()));
            assert(seen.insert(path).second);
        });
        assert(seen.size() == (std::size_t{1} << n));
    }
    // Проверяем, что недопустимый аргумент вызывает исключение out_of_range.
    rejects([] { subsets(std::vector<int>(21), [](const auto&) {}); });
    std::size_t subsetCount = 0;
    // Ограничиваем размер перебора и запускаем построение подмножеств.
    subsets(std::vector<int>(20), [&](const auto&) { ++subsetCount; });
    assert(subsetCount == (std::size_t{1} << 20));
    // Исчерпывающая проверка всех 1093 массивов длины 0..6 над {-1,0,1}.
    // Метки исходных позиций позволяют одновременно проверить устойчивость.
    std::size_t tested = 0;
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int n = 0, variants = 1; n <= 6; ++n, variants *= 3) {
        // Перебираем набор случаев и сверяем результат каждой проверки.
        for (int mask = 0; mask < variants; ++mask) {
            int value = mask; std::vector<Record> input;
            // Перебираем набор случаев и сверяем результат каждой проверки.
            for (int i = 0; i < n; ++i) {
                input.push_back({value%3-1, i}); value /= 3;
            }
            auto expected = input;
            std::stable_sort(expected.begin(), expected.end(), ByKey{});
            // Сравниваем соседей и переносим максимум к концу; проход без обменов завершает сортировку.
            auto a = input; bubbleSort(a, ByKey{}); assert(a == expected);
            // Вставляем очередной ключ в отсортированный префикс, сдвигая большие элементы.
            a = input; insertionSort(a, ByKey{}); assert(a == expected);
            // Переносим первый минимум сдвигами, сохраняя порядок равных ключей.
            a = input; stableSelectionSort(a, ByKey{}); assert(a == expected);
            // Выбираем минимум оставшейся части и обмениваем его с текущей позицией.
            a = input; selectionSort(a, ByKey{});
            assert(std::is_sorted(a.begin(), a.end(), ByKey{}));
            auto byId = [](const Record& x, const Record& y) { return x.id < y.id; };
            std::sort(a.begin(), a.end(), byId); assert(a == input);
            ++tested;
        }
    }
    assert(tested == 1093);
    std::vector<Record> unstable = {{2,0},{2,1},{1,2}};
    // Выбираем минимум оставшейся части и обмениваем его с текущей позицией.
    selectionSort(unstable, ByKey{});
    assert((unstable == std::vector<Record>{{1,2},{2,1},{2,0}}));
    std::vector<int> ordered(100); std::iota(ordered.begin(), ordered.end(), 0);
    auto a = ordered; auto b = ordered; auto c = ordered;
    assert(bubbleSort(a).comparisons == 99);
    assert(insertionSort(b).comparisons == 99);
    assert(stableSelectionSort(c).comparisons == 4950);
}
} // пространство имён lab6
