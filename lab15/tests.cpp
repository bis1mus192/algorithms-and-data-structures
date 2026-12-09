#include "kmp.hpp"
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>

void require(bool ok) {
    if (!ok) throw std::runtime_error("Test failed");
}

// Независимый эталон: сравниваем каждую позицию простым перебором.
std::vector<std::size_t> naive(const std::string& t, const std::string& p) {
    std::vector<std::size_t> result;
    if (p.empty() || p.size() > t.size()) return result;
    for (std::size_t i = 0; i <= t.size() - p.size(); ++i) {
        std::size_t j = 0;
        while (j < p.size() && lab15::lowerAscii(t[i+j]) == lab15::lowerAscii(p[j])) ++j;
        if (j == p.size()) result.push_back(i);
    }
    return result;
}

int main() {
    using namespace lab15;
    require(prefixFunction("aBaBaCa") == std::vector<std::size_t>({0,0,1,2,3,0,1}));
    require(prefixFunction("").empty());
    require(kmpSearch("aBaBaBA", "AbA") == std::vector<std::size_t>({0,2,4}));
    require(kmpSearch("aaaa", "AA") == std::vector<std::size_t>({0,1,2}));
    require(kmpSearch("abc", "").empty());
    require(kmpSearch("", "abc").empty());
    require(kmpSearch("ab", "abc").empty());
    require(kmpSearch("abc", "x").empty());
    require(kmpSearch("a b A B", "A B") == std::vector<std::size_t>({0,4}));
    require(countUnique({}) == 0);
    require(countUnique({5,2,5,-1,2,9,-1}) == 4);
    require(countUnique({std::numeric_limits<int>::min(), 0,
                         std::numeric_limits<int>::max(), 0}) == 3);
    std::cout << "PASS: prefix, case, overlaps, empty, absent, spaces, unique\n";
    std::mt19937 rng(15);
    const std::string alphabet = "abAB !";
    for (int test = 0; test < 3000; ++test) {
        std::string t(rng()%80, ' '), p(rng()%15, ' ');
        for (char& c : t) c = alphabet[rng()%alphabet.size()];
        for (char& c : p) c = alphabet[rng()%alphabet.size()];
        require(kmpSearch(t,p) == naive(t,p));
        // Проверяем определение префикс-функции прямым перебором длин.
        const auto pi = prefixFunction(p);
        for (std::size_t i = 0; i < p.size(); ++i) {
            std::size_t best = 0;
            for (std::size_t len = 1; len <= i; ++len) {
                bool equal = true;
                for (std::size_t j = 0; j < len; ++j)
                    equal = equal && lowerAscii(p[j]) == lowerAscii(p[i+1-len+j]);
                if (equal) best = len;
            }
            require(pi[i] == best);
        }
    }
    require(kmpSearch(std::string(100000, 'A'), std::string(999, 'a')+'b').empty());
    std::cout << "PASS: 3000 random cases against naive search and prefix definition\n"
              << "PASS: long repetitive text\nAll tests passed\n";
}
