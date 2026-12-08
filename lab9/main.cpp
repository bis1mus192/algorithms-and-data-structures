// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "tree.hpp"
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests();
// Печатаем подпись и последовательность ключей.
static void printValues(const std::string& label, const std::vector<int>& v) {
    std::cout << label;
    for (int key : v) std::cout << key << ' ';
    std::cout << '\n';
}
// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main() {
    // Исключения из операций передаются соответствующему обработчику.
    try {
        runTests();
        std::cout << "All tests passed (10000 random operations).\n\n";
        BinaryTree sample(sampleTree());
        std::cout << "PART 1: Binary tree\n";
        printValues("preOrder:   ", sample.preOrder());
        printValues("inOrder:    ", sample.inOrder());
        printValues("postOrder:  ", sample.postOrder());
        printValues("levelOrder: ", sample.levelOrder());
        std::cout << "Degenerate: " << sample.isDegenerate()
                  << "; BST: " << sample.isBST() << '\n';
        sample.print(std::cout);
        BST chain;
        for (int key : {1,2,3,4}) chain.insert(key);
        std::cout << "Chain 1,2,3,4 degenerate: " << chain.isDegenerate() << '\n';
        auto bad = std::make_unique<Node>(10);
        bad->left = std::make_unique<Node>(5);
        bad->left->right = std::make_unique<Node>(12);
        std::cout << "Tree 10 / L:5 / L-R:12 is BST: "
                  << BinaryTree(std::move(bad)).isBST() << '\n';
        std::cout << "\nPART 2: BST operations\n";
        BST demo;
        for (int key : {50,30,70,20,40,60,80,65}) demo.insert(key);
        printValues("inOrder: ", demo.inOrder());
        std::cout << "search 40: " << demo.search(40)
                  << "; search 100: " << demo.search(100) << '\n';
        for (int key : {20,60,70}) {
            demo.remove(key);
            printValues("remove " + std::to_string(key) + ": ", demo.inOrder());
            std::cout << "BST: " << demo.isBST() << '\n';
        }
        std::cout << "\nPART 3: N=20, mt19937 seed=908\n";
        BST tree;
        std::mt19937 rng(908);
        std::vector<int> input;
        // 20 случайных чисел из 0..99; повторения не создают узлы.
        for (int i = 0; i < 20; ++i) {
            const int key = static_cast<int>(rng() % 100);
            input.push_back(key); tree.insert(key);
        }
        printValues("Input:   ", input);
        printValues("inOrder: ", tree.inOrder());
        std::cout << "Unique nodes: " << tree.inOrder().size()
                  << "; min: " << *tree.minimum() << "; max: " << *tree.maximum()
                  << "; height (nodes): " << tree.height() << '\n';
        tree.print(std::cout);
        int key = 0;
        std::cout << "Enter integer key to remove: " << std::flush;
        std::string inputLine;
        while (true) {
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!std::getline(std::cin, inputLine))
                throw std::runtime_error("No integer key on input");
            std::istringstream input(inputLine);
            if (input >> key) {
                input >> std::ws;
                if (input.eof()) break;
            }
            std::cout << "Invalid integer. Try again: " << std::flush;
        }
        std::cout << "\nremove " << key << ": "
                  << (tree.remove(key) ? "removed" : "not found") << '\n';
        printValues("After: ", tree.inOrder());
        std::cout << "BST: " << tree.isBST() << "; height: " << tree.height() << '\n';
        tree.print(std::cout);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
