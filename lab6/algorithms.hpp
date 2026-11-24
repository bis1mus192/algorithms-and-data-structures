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
