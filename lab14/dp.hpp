#pragma once
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <vector>

namespace lab14 {
using Table = std::vector<std::vector<int>>;
struct Item { int weight, value; };
struct KnapsackResult { int value; std::vector<int> selected; Table dp; };

inline KnapsackResult knapsack(const std::vector<Item>& items, int capacity) {
    if (items.size() > 100 || capacity < 0 || capacity > 1000)
        throw std::invalid_argument("Expected N<=100 and 0<=W<=1000");
    for (auto item : items)
        if (item.weight <= 0 || item.weight > 1000000 || item.value < 0 || item.value > 1000000)
            throw std::invalid_argument("Expected 1<=weight<=1000000, 0<=value<=1000000");
    int n = static_cast<int>(items.size());
    // Значение -1 отмечает невычисленное состояние; допустимые стоимости неотрицательны.
    Table memo(n + 1, std::vector<int>(capacity + 1, -1));
    // Состояние: первые i предметов и доступная вместимость w.
    std::function<int(int,int)> solve = [&](int i, int w) -> int {
        int& answer = memo[i][w];
        // Повторный запрос состояния возвращает готовое значение без новой рекурсии.
        if (answer != -1) return answer;
        if (i == 0 || w == 0) return answer = 0;
        // Сначала пропускаем предмет; затем сравниваем с вариантом взять его один раз.
        answer = solve(i - 1, w);
        const auto item = items[i - 1];
        if (item.weight <= w)
            answer = std::max(answer, solve(i - 1, w - item.weight) + item.value);
        return answer;
    };
    int best = solve(n, capacity), w = capacity;
    std::vector<int> selected;
    for (int i = n; i > 0; --i) {
        // При равенстве выбираем решение без текущего предмета.
        if (solve(i, w) != solve(i - 1, w)) {
            selected.push_back(i - 1);
            w -= items[i - 1].weight;
        }
    }
    // При восстановлении индексы получены от последнего предмета к первому.
    std::reverse(selected.begin(), selected.end());
    // Дозаполняем мемоизацию тем же рекурсивным методом для печати таблицы.
    for (int i = 0; i <= n; ++i)
        for (int c = 0; c <= capacity; ++c) solve(i, c);
    return {best, selected, memo};
}

template<class T> struct LcsResult { std::vector<T> sequence; Table dp; };
template<class T>
// Один шаблон вычисляет LCS как для символов, так и для целых чисел.
LcsResult<T> lcs(const std::vector<T>& x, const std::vector<T>& y) {
    if (x.size() > 100 || y.size() > 100)
        throw std::invalid_argument("Sequence length must be <=100");
    int m = static_cast<int>(x.size()), n = static_cast<int>(y.size());
    // Нулевая строка и столбец описывают LCS с пустым префиксом.
    Table dp(m + 1, std::vector<int>(n + 1, 0));
    // При совпадении берём диагональ плюс один, иначе максимум соседних состояний.
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            dp[i][j] = x[i - 1] == y[j - 1] ? dp[i - 1][j - 1] + 1
                         : std::max(dp[i - 1][j], dp[i][j - 1]);
    std::vector<T> sequence;
    int i = m, j = n;
    // Идём по таблице назад; при равенстве двух вариантов выбираем движение влево.
    while (i > 0 && j > 0) {
        if (x[i - 1] == y[j - 1]) {
            sequence.push_back(x[i - 1]); --i; --j;
        } else if (dp[i - 1][j] > dp[i][j - 1]) --i;
        else --j;
    }
    std::reverse(sequence.begin(), sequence.end());
    return {sequence, dp};
}
} // namespace lab14
