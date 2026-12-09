#include "dp.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace lab14;

// Ширина столбца учитывает и индексы, и максимальное число в таблице.
void printTable(const Table& dp) {
    int width = std::max(4, static_cast<int>(std::to_string(dp.front().size()-1).size())+1);
    for (const auto& row : dp)
        for (int value : row)
            width = std::max(width, static_cast<int>(std::to_string(value).size())+1);
    std::cout << "DP table (row / column):\n    ";
    for (std::size_t j = 0; j < dp.front().size(); ++j) std::cout << std::setw(width) << j;
    std::cout << '\n';
    for (std::size_t i = 0; i < dp.size(); ++i) {
        std::cout << std::setw(4) << i;
        for (int value : dp[i]) std::cout << std::setw(width) << value;
        std::cout << '\n';
    }
}
// Выводим оптимальную ценность, индексы, суммарный вес и полную таблицу ДП.
void printKnapsack(const std::vector<Item>& items, int capacity) {
    auto result = knapsack(items, capacity);
    std::cout << "KNAPSACK 0/1: N=" << items.size() << ", W=" << capacity << '\n';
    for (std::size_t i = 0; i < items.size(); ++i)
        std::cout << "Item " << i << ": weight=" << items[i].weight << ", value=" << items[i].value << '\n';
    std::cout << "Maximum value: " << result.value << "\nSelected indices:";
    int weight = 0;
    for (int id : result.selected) { std::cout << ' ' << id; weight += items[id].weight; }
    std::cout << "\nTotal weight: " << weight << '\n';
    printTable(result.dp);
}
template<class T>
// Показываем исходные последовательности, восстановленную LCS и таблицу длин.
void printLcs(const std::vector<T>& x, const std::vector<T>& y) {
    auto result = lcs(x, y);
    std::cout << "X: "; for (auto v : x) std::cout << v << ' ';
    std::cout << "\nY: "; for (auto v : y) std::cout << v << ' ';
    std::cout << "\nLCS length: " << result.sequence.size() << "\nLCS: ";
    for (auto v : result.sequence) std::cout << v << ' ';
    std::cout << '\n'; printTable(result.dp);
}
// getline сохраняет пробелы внутри строк, а EOF считается неполным вводом.
std::string line() {
    std::string s;
    if (!std::getline(std::cin, s)) throw std::runtime_error("Unexpected EOF");
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}
// Разбираем целые числа по токенам; пустая строка задаёт пустой массив.
std::vector<int> numbers() {
    std::istringstream input(line()); std::vector<int> result; std::string token;
    while (input >> token) {
        std::istringstream field(token); int value; char extra;
        if (!(field >> value) || (field >> extra)) throw std::runtime_error("Expected integers");
        result.push_back(value);
        if (result.size() > 100) throw std::runtime_error("Too many numbers");
    }
    return result;
}
// Обрабатываем рюкзак, затем LCS двух строк и LCS двух числовых массивов.
void interactive() {
    std::cout << "Enter N W (N<=100, W<=1000):\n";
    auto sizes = numbers();
    if (sizes.size() != 2 || sizes[0] < 0 || sizes[0] > 100 || sizes[1] < 0 || sizes[1] > 1000)
        throw std::runtime_error("Invalid N W");
    std::vector<Item> items;
    for (int i = 0; i < sizes[0]; ++i) {
        std::cout << "Item " << i << ": enter weight value:\n";
        auto pair = numbers();
        if (pair.size() != 2) throw std::runtime_error("Expected weight value");
        items.push_back({pair[0], pair[1]});
    }
    printKnapsack(items, sizes[1]);
    std::cout << "Enter string X (ASCII, <=100 characters):\n"; auto x = line();
    std::cout << "Enter string Y (ASCII, <=100 characters):\n"; auto y = line();
    for (const auto& s : {x,y}) for (unsigned char c : s)
        if (c < 32 || c > 126) throw std::runtime_error("Expected printable ASCII");
    printLcs(std::vector<char>(x.begin(),x.end()), std::vector<char>(y.begin(),y.end()));
    std::cout << "Enter integer array X (<=100 integers, one line):\n"; auto a = numbers();
    std::cout << "Enter integer array Y (<=100 integers, one line):\n"; auto b = numbers();
    printLcs(a,b);
}
int main(int argc, char** argv) {
    try {
        std::string mode = argc == 1 ? "--demo" : argv[1];
        if (argc > 2) throw std::runtime_error("Too many arguments");
        if (mode == "--interactive") interactive();
        else if (mode == "--demo") {
            printKnapsack({{2,3},{3,4},{4,5},{5,8}}, 10);
            std::cout << "\nSTRING LCS\n";
            std::string x="ABCBDAB", y="BDCABA";
            printLcs(std::vector<char>(x.begin(),x.end()), std::vector<char>(y.begin(),y.end()));
            std::cout << "\nINTEGER ARRAY LCS\n";
            printLcs<int>({1,2,3,2,4,1,2},{2,4,3,1,2,1});
        } else throw std::runtime_error("Use --demo or --interactive");
    } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
