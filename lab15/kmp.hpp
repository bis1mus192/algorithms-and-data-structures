#pragma once
#include <string>
#include <unordered_set>
#include <vector>

namespace lab15 {
// В варианте 8 регистр меняется для латинских букв ASCII.
inline char lowerAscii(char c) {
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
}

inline std::vector<std::size_t> prefixFunction(const std::string& pattern) {
    std::vector<std::size_t> pi(pattern.size(), 0);
    for (std::size_t i = 1; i < pattern.size(); ++i) {
        std::size_t j = pi[i - 1];
        // Переходим к следующему собственному префиксу, не проверяя всё заново.
        while (j > 0 && lowerAscii(pattern[i]) != lowerAscii(pattern[j]))
            j = pi[j - 1];
        if (lowerAscii(pattern[i]) == lowerAscii(pattern[j])) ++j;
        pi[i] = j;
    }
    return pi;
}

inline std::vector<std::size_t> kmpSearch(const std::string& text,
                                          const std::string& pattern) {
    std::vector<std::size_t> positions;
    // Как в задании, пустой образец не даёт вхождений.
    if (pattern.empty() || pattern.size() > text.size()) return positions;
    const auto pi = prefixFunction(pattern);
    std::size_t j = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        while (j > 0 && lowerAscii(text[i]) != lowerAscii(pattern[j]))
            j = pi[j - 1];
        if (lowerAscii(text[i]) == lowerAscii(pattern[j])) ++j;
        if (j == pattern.size()) {
            positions.push_back(i + 1 - pattern.size());
            // Сохраняем совпавший суффикс, чтобы находить перекрывающиеся вхождения.
            j = pi[j - 1];
        }
    }
    return positions;
}

inline std::size_t countUnique(const std::vector<int>& values) {
    // Хеш-множество хранит каждое значение только один раз.
    const std::unordered_set<int> unique(values.begin(), values.end());
    return unique.size();
}
} // namespace lab15
