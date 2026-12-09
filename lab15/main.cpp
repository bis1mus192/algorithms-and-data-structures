#include "kmp.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string readLine() {
    std::string s;
    if (!std::getline(std::cin, s)) throw std::runtime_error("Unexpected EOF");
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

void process(const std::string& text, const std::string& pattern,
             const std::vector<int>& values) {
    std::cout << "Text: " << text << "\nPattern: " << pattern << "\nPrefix function:";
    for (auto x : lab15::prefixFunction(pattern)) std::cout << ' ' << x;
    std::cout << "\nPositions (0-based):";
    const auto positions = lab15::kmpSearch(text, pattern);
    for (auto x : positions) std::cout << ' ' << x;
    std::cout << "\nMatches: " << positions.size() << "\nElements:";
    for (int x : values) std::cout << ' ' << x;
    std::cout << "\nUnique elements: " << lab15::countUnique(values) << '\n';
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--demo")) {
            process("aBaBaBA", "AbA", {5, 2, 5, -1, 2, 9, -1});
        } else if (argc == 2 && std::string(argv[1]) == "--interactive") {
            std::cout << "Enter text:\n";
            const auto text = readLine();
            std::cout << "Enter pattern:\n";
            const auto pattern = readLine();
            std::cout << "Enter integer elements on one line:\n";
            std::istringstream input(readLine());
            std::vector<int> values;
            std::string token;
            while (input >> token) {
                // Проверяем весь токен: строка 12abc не должна превращаться в 12.
                std::istringstream field(token);
                int value; char extra;
                if (!(field >> value) || (field >> extra))
                    throw std::invalid_argument("Expected integer elements");
                values.push_back(value);
            }
            process(text, pattern, values);
        } else throw std::invalid_argument("Usage: lab15 [--demo|--interactive]");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
