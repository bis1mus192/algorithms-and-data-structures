// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "tree.hpp"
#include <climits>
#include <random>
#include <set>
#include <stdexcept>

// Проверяем ожидаемый результат; нарушение условия означает ошибку теста.
static void check(bool ok) {
    // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
    if (!ok) throw std::runtime_error("Test failed");
}
// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests() {
    BinaryTree empty;
    check(empty.preOrder().empty() && empty.inOrder().empty());
    check(empty.postOrder().empty() && empty.levelOrder().empty());
    check(empty.height() == 0 && empty.isBST() && empty.isDegenerate());
    BinaryTree sample(sampleTree());
    check(sample.preOrder() == std::vector<int>({10,5,3,7,6,15,20,18}));
    check(sample.inOrder() == std::vector<int>({3,5,6,7,10,15,18,20}));
    check(sample.postOrder() == std::vector<int>({3,6,7,5,18,20,15,10}));
    check(sample.levelOrder() == std::vector<int>({10,5,15,3,7,20,6,18}));
    check(sample.height() == 4 && !sample.isDegenerate() && sample.isBST());
    auto invalid = std::make_unique<Node>(10);
    invalid->left = std::make_unique<Node>(5);
    invalid->left->right = std::make_unique<Node>(12);
    check(!BinaryTree(std::move(invalid)).isBST()); // Нарушение предка.
    auto duplicate = std::make_unique<Node>(10);
    duplicate->left = std::make_unique<Node>(10);
    check(!BinaryTree(std::move(duplicate)).isBST());
    auto zigzag = std::make_unique<Node>(3);
    zigzag->left = std::make_unique<Node>(1);
    zigzag->left->right = std::make_unique<Node>(2);
    check(BinaryTree(std::move(zigzag)).isDegenerate());
    BST t;
    check(!t.minimum() && !t.maximum() && !t.remove(1) && !t.search(1));
    check(t.insert(INT_MIN) && t.insert(INT_MAX) && t.insert(0));
    check(t.isBST() && *t.minimum() == INT_MIN && *t.maximum() == INT_MAX);
    check(!t.insert(0));
    check(t.remove(INT_MIN) && t.remove(INT_MAX) && t.remove(0));
    check(t.height() == 0 && t.isBST());
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int key : {50,30,70,20,40,60,80,65}) check(t.insert(key));
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int key : {20,60,70,50,30,40,65,80}) {
        check(t.remove(key) && !t.search(key) && t.isBST());
    } // Лист, один потомок, два потомка, корень, последний узел.
    BST sorted;
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int i = 0; i < 100; ++i) sorted.insert(i);
    check(sorted.height() == 100 && sorted.isDegenerate());
    BST random;
    std::set<int> reference;
    std::mt19937 rng(909);
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for (int i = 0; i < 10000; ++i) {
        const int key = static_cast<int>(rng() % 101) - 50;
        const unsigned op = rng() % 3;
        if (op == 0) check(random.insert(key) == reference.insert(key).second);
        else if (op == 1) check(random.remove(key) == (reference.erase(key) != 0));
        // Проверяем ожидаемый результат; нарушение условия означает ошибку теста.
        else check(random.search(key) == (reference.count(key) != 0));
        check(random.isBST());
        check(random.inOrder() == std::vector<int>(reference.begin(), reference.end()));
        check(random.minimum() == (reference.empty() ? std::optional<int>{}
                                                     : *reference.begin()));
        check(random.maximum() == (reference.empty() ? std::optional<int>{}
                                                     : *reference.rbegin()));
    }
}
