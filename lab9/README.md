# Лабораторная работа №9

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 9

Бинарное дерево Обходы BST

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать бинарное дерево и четыре вида обхода, проверить вырожденность дерева. Реализовать BST со вставкой, поиском, удалением и проверкой свойства BST. Продемонстрировать работу на 20 случайных числах, визуализировать дерево и проанализировать сложность операций.

## 2 Теоретическая часть

Бинарное дерево состоит из узлов с ключом и не более чем двумя потомками. Корень не имеет родителя, лист не имеет потомков. Прямой обход посещает корень, левое и правое поддеревья; симметричный - левое поддерево, корень, правое; обратный - левое, правое, корень. Уровневый обход использует очередь и посещает узлы сверху вниз, слева направо.

BST накладывает глобальное ограничение: все ключи слева строго меньше ключа узла, все справа строго больше. Поэтому симметричный обход даёт возрастающую последовательность. Проверка только непосредственных детей недостаточна: ограничение должно сохраняться для всех потомков. Реализация передаёт допустимые нижнюю и верхнюю границы от предков.

Вырожденным считается дерево, у каждого узла которого не более одного потомка. Оно представляет цепочку, в том числе с чередованием направлений. Пустое дерево и один узел удовлетворяют принятому условию. Высота в программе измеряется числом узлов на длиннейшем пути: пустое дерево 0, лист 1. Определение через число рёбер даёт для непустого дерева на единицу меньше; здесь выбрана формула из примера методички.

## 3 Постановка задачи

Вариант 8. Часть 1: preOrder, inOrder, postOrder, levelOrder и проверка вырожденности. Часть 2: insert, search, inOrder, remove и проверка, является ли произвольное бинарное дерево BST. Часть 3: построить BST из 20 случайных чисел, вывести упорядоченную последовательность, минимум, максимум и высоту, прочитать ключ пользователя, удалить его и вывести изменённое дерево.

Ключи имеют тип int. Повторы не создают дополнительные узлы; insert возвращает false для существующего ключа. remove возвращает false при отсутствии ключа. Минимум и максимум пустого дерева представлены пустым optional. Для пустого дерева обходы возвращают пустые последовательности, проверка BST истинна. Для воспроизводимости используются mt19937, seed 908 и остаток по модулю 100. Это учебная генерация, небольшое смещение вероятностей не влияет на проверку алгоритмов.

Узлы хранят потомков в unique_ptr. При удалении узла с одним потомком владение потомком передаётся родительской ссылке. При двух потомках ключ заменяется минимумом правого поддерева, затем этот минимум удаляется. Деструктор автоматически освобождает узлы. Копирование запрещено, чтобы не дублировать владение памятью.

## 4 Листинг программы

Полные тексты исходников и проверок.

### tree.hpp

```cpp
#pragma once
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include <algorithm>
#include <memory>
#include <optional>
#include <ostream>
#include <queue>
#include <string>
#include <vector>

// Каждый узел единолично владеет потомками; копирование дерева запрещено.
struct Node {
    int key;
    std::unique_ptr<Node> left, right;
    explicit Node(int value) : key(value) {}
};

class BinaryTree {
protected:
    std::unique_ptr<Node> root_;
    // Положение записи ключа относительно обхода потомков задаёт прямой, симметричный или обратный обход.
    static void walk(const Node* n, int order, std::vector<int>& out) {
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return;
        if (order == 0) out.push_back(n->key);
        walk(n->left.get(), order, out);
        if (order == 1) out.push_back(n->key);
        walk(n->right.get(), order, out);
        if (order == 2) out.push_back(n->key);
    }
    // Высота пустого поддерева равна нулю; иначе добавляем единицу к большей высоте потомков.
    static int heightOf(const Node* n) {
        return n ? 1 + std::max(heightOf(n->left.get()),
                                heightOf(n->right.get())) : 0;
    }
    // Дерево вырождено, если ни у одного узла нет двух потомков.
    static bool chain(const Node* n) {
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return true;
        if (n->left && n->right) return false;
        // Дерево вырождено, если ни у одного узла нет двух потомков.
        return chain(n->left ? n->left.get() : n->right.get());
    }
    // Границы предков проверяются строго, без key +/- 1 и переполнения.
    static bool valid(const Node* n, std::optional<int> low,
                      std::optional<int> high) {
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return true;
        if ((low && n->key <= *low) || (high && n->key >= *high))
            return false;
        // Проверяем строгие границы ключа, унаследованные от всех предков.
        return valid(n->left.get(), low, n->key) &&
               valid(n->right.get(), n->key, high);
    }
    // Печатаем узел и рекурсивно рисуем потомков с увеличенным отступом.
    static void draw(const Node* n, std::ostream& out,
                     const std::string& indent, const std::string& label) {
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return;
        out << indent << label << n->key << '\n';
        draw(n->left.get(), out, indent + "  ", "L: ");
        draw(n->right.get(), out, indent + "  ", "R: ");
    }
public:
    explicit BinaryTree(std::unique_ptr<Node> root = nullptr)
        : root_(std::move(root)) {}
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;
    virtual ~BinaryTree() = default; // unique_ptr освобождает всё поддерево.
    // Возвращаем прямой обход: корень, левое поддерево, правое поддерево.
    std::vector<int> preOrder() const { return traversal(0); }
    // Возвращаем симметричный обход: левое поддерево, корень, правое поддерево.
    std::vector<int> inOrder() const { return traversal(1); }
    // Возвращаем обратный обход: левое поддерево, правое поддерево, корень.
    std::vector<int> postOrder() const { return traversal(2); }
    // Собираем ключи выбранным способом рекурсивного обхода.
    std::vector<int> traversal(int order) const {
        std::vector<int> out;
        walk(root_.get(), order, out);
        return out;
    }
    // Обходим дерево по уровням, храня ожидающие узлы в очереди.
    std::vector<int> levelOrder() const {
        std::vector<int> out;
        std::queue<const Node*> q;
        if (root_) q.push(root_.get());
        while (!q.empty()) {
            const Node* n = q.front(); q.pop();
            out.push_back(n->key);
            if (n->left) q.push(n->left.get());
            if (n->right) q.push(n->right.get());
        }
        return out;
    }
    // Возвращаем высоту дерева, измеренную числом узлов самого длинного пути.
    int height() const { return heightOf(root_.get()); }
    // Проверяем, образует ли дерево цепочку.
    bool isDegenerate() const { return chain(root_.get()); }
    // Проверяем порядок ключей всего дерева с учётом границ предков.
    bool isBST() const { return valid(root_.get(), {}, {}); }
    // Выводим элементы контейнера в порядке обхода.
    void print(std::ostream& out) const {
        if (!root_) out << "(empty)\n";
        // Печатаем узел и рекурсивно рисуем потомков с увеличенным отступом.
        else draw(root_.get(), out, "", "root: ");
    }
};

class BST : public BinaryTree {
    // Спускаемся по сравнению ключей; свободная позиция становится новым узлом.
    static bool add(std::unique_ptr<Node>& n, int key) {
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) { n = std::make_unique<Node>(key); return true; }
        if (key == n->key) return false; // Дубликат не создаёт узел.
        // Спускаемся по сравнению ключей; свободная позиция становится новым узлом.
        return add(key < n->key ? n->left : n->right, key);
    }
    // Исключаем узел из структуры и освобождаем принадлежащую ему память.
    static bool erase(std::unique_ptr<Node>& n, int key) {
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return false;
        if (key < n->key) return erase(n->left, key);
        if (key > n->key) return erase(n->right, key);
        if (!n->left || !n->right) {
            // Сначала отделяем потомка, затем уничтожаем прежний узел.
            auto child = std::move(n->left ? n->left : n->right);
            n = std::move(child);
        } else {
            const Node* next = n->right.get();
            // Преемник — минимальный ключ правого поддерева.
            while (next->left) next = next->left.get();
            n->key = next->key;
            erase(n->right, next->key);
        }
        return true;
    }
public:
    // Добавляем ключ или обновляем существующий; дубликат не увеличивает размер.
    bool insert(int key) { return add(root_, key); }
    // Удаляем найденный ключ и обновляем состояние контейнера.
    bool remove(int key) { return erase(root_, key); }
    // Спускаемся в левое или правое поддерево до совпадения ключа либо конца пути.
    bool search(int key) const {
        const Node* n = root_.get();
        while (n && n->key != key)
            n = key < n->key ? n->left.get() : n->right.get();
        return n != nullptr;
    }
    // Идём к самому левому узлу; пустое дерево возвращает пустой optional.
    std::optional<int> minimum() const {
        const Node* n = root_.get();
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return {};
        while (n->left) n = n->left.get();
        return n->key;
    }
    // Идём к самому правому узлу; пустое дерево возвращает пустой optional.
    std::optional<int> maximum() const {
        const Node* n = root_.get();
        // Пустое поддерево завершает текущую ветвь обхода.
        if (!n) return {};
        while (n->right) n = n->right.get();
        return n->key;
    }
};

// Создаём фиксированное дерево для демонстрации обходов и проверок.
inline std::unique_ptr<Node> sampleTree() {
    auto n = std::make_unique<Node>(10);
    n->left = std::make_unique<Node>(5);
    n->right = std::make_unique<Node>(15);
    n->left->left = std::make_unique<Node>(3);
    n->left->right = std::make_unique<Node>(7);
    n->left->right->left = std::make_unique<Node>(6);
    n->right->right = std::make_unique<Node>(20);
    n->right->right->left = std::make_unique<Node>(18);
    return n;
}
```

### tests.cpp

```cpp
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
```

### main.cpp

```cpp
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
```

### test_cli.py

```python
"""Проверка ввода ключа: python test_cli.py путь_к_lab9.exe."""
import subprocess
import sys

# Путь к проверяемой программе передаётся первым аргументом.
exe = sys.argv[1]
# Случаи задают ввод, код завершения, ожидаемый текст и необходимость повторного запроса.
cases = [
    ('existing key', '6\n', 0, 'remove 6: removed', False),
    ('absent key', '100\n', 0, 'remove 100: not found', False),
    ('spaces', '  6  \n', 0, 'remove 6: removed', False),
    ('text', 'word\n6\n', 0, 'remove 6: removed', True),
    ('suffix', '42junk\n6\n', 0, 'remove 6: removed', True),
    ('fraction', '42.5\n6\n', 0, 'remove 6: removed', True),
    ('extra field', '42 6\n6\n', 0, 'remove 6: removed', True),
    ('overflow', '999999999999999999999\n6\n', 0, 'remove 6: removed', True),
    ('empty input', '', 1, 'No integer key on input', False),
    ('invalid then EOF', 'word\n', 1, 'No integer key on input', True),
]
# Каждый случай запускается в отдельном процессе с ограничением времени.
for name, data, code, fragment, retry in cases:
    p = subprocess.run([exe], input=data, text=True, capture_output=True, timeout=15)
    # Одновременно проверяем код выхода, результат удаления и обработку неверного ввода.
    if (p.returncode != code or fragment not in p.stdout+p.stderr
            or ('Invalid integer. Try again:' in p.stdout) != retry):
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    print('PASS:', name)
print(f'CLI: {len(cases)}/{len(cases)} PASSED')
```

## 5 Результаты работы

Сборка выполнена Zig 0.13.0 c++ (Clang), Windows x64, C++17, -O2 -Wall -Wextra -Werror -pedantic. Программа завершила проверки сообщением All tests passed. На дереве методички четыре обхода совпали с ожидаемыми последовательностями. Дерево не вырожденное; цепочка 1, 2, 3, 4 вырожденная. Дерево с корнем 10, левым узлом 5 и его правым потомком 12 правильно отклонено как не BST.

![Результат работы 1](screenshots/operations.png)

Рисунок 1 - Изображение сохранённого фактического вывода частей 1 и 2.

## 6 Применение BST

Введённая последовательность содержит 20 случайных значений. Повторы не вставляются в BST, поэтому число уникальных узлов может быть меньше 20. Фактические характеристики: Unique nodes: 20; min: 0; max: 95; height (nodes): 8. Симметричный обход выводит уникальные ключи в возрастающем порядке.

![Результат работы 2](screenshots/random.png)

Рисунок 2 - Фактический вывод перед удалением пользовательского ключа.

## 7 Визуализация дерева

![Результат работы 3](screenshots/tree.png)

Рисунок 3 - BST до удаления, построенное по фактической входной последовательности. L обозначает левого, R правого потомка.

Форма зависит от порядка вставки. Ни повторы, ни симметричный обход не перестраивают дерево. В консоли корень выводится первым, потомки получают отступ и метки L или R. Такое представление сохраняет структуру даже при отсутствии одного потомка.

## 8 Удаление и проверки

Ключ вводится отдельной строкой, содержащей одно целое число и необязательные пробелы. Дроби, переполнение, дополнительные поля и суффиксы вроде `42junk` отклоняются с повторным запросом. Конец ввода до получения корректного ключа завершает программу с кодом 1. В `test_cli.py` проверяются 10 сценариев ввода и повторного запроса.

![Проверка ввода ключа](screenshots/input-tests.png)

![Результат работы 4](screenshots/deletion.png)

Рисунок 4 - Фактический вывод после удаления введённого ключа.

Отдельная демонстрация удаляет 20 как лист, 60 как узел с единственным потомком 65, затем 70 как узел с двумя потомками. Во всех случаях проверка BST остаётся истинной. Тесты также удаляют корень и последний узел, проверяют отсутствующий ключ, дубликаты и крайние значения int. 10000 случайных операций сравниваются со std::set; после каждого шага проверяются полный симметричный обход, границы BST, минимум и максимум. Для возрастающей последовательности из 100 ключей получена высота 100.

## 9 Анализ сложности

Пусть n - число узлов, h - высота, w - максимальная ширина. Поиск, вставка, удаление, минимум и максимум выполняют O(h) действий. При h = O(log n) это O(log n); для цепочки h = n и время O(n). Средняя логарифмическая оценка предполагает достаточно случайный порядок различных ключей. Автоматической балансировки нет.

Каждый обход, вычисление высоты и проверка BST требуют O(n) времени. Проверка вырожденности требует O(n) в худшем случае и может закончиться раньше при обнаружении двух потомков. Рекурсивные алгоритмы используют O(h) стека. Итеративный поиск, минимум и максимум используют O(1) дополнительной памяти. Уровневый обход хранит O(w) указателей в очереди. Возвращаемый вектор обхода занимает ещё O(n). Хранение дерева требует O(n) памяти; уничтожение - O(n) времени и O(h) стека.

Консольный вывод с отступами имеет объём O(nh) в худшем случае. Рекурсивная реализация удобна для учебных деревьев, но очень глубокая цепочка способна исчерпать стек. Для больших входов нужны итеративные обходы и освобождение памяти либо сбалансированное дерево. Вставка 20 значений может дать меньше узлов из-за повторов; показатели относятся к числу уникальных узлов.

## 10 Ответы на контрольные вопросы

1 Что такое бинарное дерево

Это иерархия узлов, каждый из которых содержит данные и ссылки не более чем на двух потомков. Выделяют корень, левые и правые поддеревья, внутренние узлы и листья.

2 Отличие дерева от BST

Обычное бинарное дерево не задаёт порядка ключей. В BST все ключи левого поддерева меньше ключа узла, правого - больше. В этой реализации дубликаты запрещены.

3 Виды обходов

Pre-order: корень, левое, правое; in-order: левое, корень, правое; post-order: левое, правое, корень. Level-order использует очередь для обхода по уровням слева направо. Все обходы посещают каждый узел один раз.

4 Отсортированный обход

Симметричный обход BST даёт возрастающие ключи, поскольку сначала посещает все меньшие значения, затем узел, затем все большие.

5 Сложность операций BST

Поиск, вставка и удаление требуют O(h). При логарифмической высоте это O(log n), для вырожденного дерева O(n). Оценка зависит от формы дерева и порядка вставки.

6 Вставка отсортированных значений

Обычное BST превращается в цепочку высоты n. Последняя вставка требует O(n), построение всех n различных ключей - O(n²).

7 Три случая удаления

Лист удаляется. Узел с одним потомком заменяется этим потомком. При двух потомках берётся минимум правого поддерева или максимум левого; его ключ переносится, а исходный узел преемника или предшественника удаляется.

8 Минимум и максимум

От корня переходят только влево для минимума и только вправо для максимума, пока потомок существует. Пустое дерево не имеет экстремумов. Время O(h).

9 Рекурсивная высота

height(nullptr) = 0; для узла height = 1 + max(height(left), height(right)). Здесь высота считается в узлах; при измерении в рёбрах высота непустого дерева на единицу меньше.

10 Наименьший общий предок

LCA - самый глубокий узел, являющийся предком обоих заданных узлов; сам узел может считаться своим предком. В BST спускаются влево или вправо, пока оба ключа находятся с одной стороны, иначе текущий узел является LCA при условии наличия обоих ключей.

11 Проверка BST

Каждому узлу передают строгие границы от всех предков. Нарушение любой границы означает false. Альтернатива - проверить строгое возрастание симметричного обхода. Проверять только двух непосредственных детей недостаточно.

12 Сбалансированное дерево

В сбалансированных структурах высота ограничивается O(log n). В AVL у каждого узла высоты поддеревьев отличаются не более чем на 1. Это предотвращает деградацию поиска, вставки и удаления до O(n).

13 Преобразование в сбалансированное BST

Получить отсортированный массив симметричным обходом, выбрать средний элемент корнем и рекурсивно построить поддеревья из левой и правой частей. Время O(n), дополнительный массив O(n), высота результата O(log n).

14 Восстановление из in-order и pre-order

Для различных ключей первый элемент pre-order задаёт корень. Его позиция в in-order разделяет левое и правое поддеревья; размеры определяют части pre-order. Рекурсия восстанавливает оба поддерева. Индексная таблица позиций позволяет получить ожидаемое O(n) времени; без неё поиск позиций может дать O(n²). С повторами однозначность в общем случае теряется.

15 Итеративный обход

Для in-order используют стек: добавляют весь левый путь, извлекают узел, посещают его и переходят вправо. Для pre-order помещают корень в стек, затем при извлечении добавляют правого и левого потомков. Для post-order можно использовать стек с признаком посещения. Level-order реализуется очередью.

## 11 Выводы

Выполнены все три части варианта 8. Реализованы четыре обхода, проверка вырожденности, вставка, поиск и все случаи удаления BST, а также проверка глобального порядка ключей. На 20 случайных числах получены отсортированный обход, минимум, максимум и высота; после пользовательского удаления свойство BST сохранено. Детерминированные и случайные проверки прошли. Эффективность операций зависит от высоты: цепочка из 100 ключей имеет высоту 100, поэтому балансировка важна для больших входов.

## 12 Репозиторий и запуск

https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab9

Сборка: g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab9. Запуск: ./lab9; в PowerShell .\lab9.exe. Для воспроизведения сохранённого результата введите ключ, указанный на рисунке 4. Исходные файлы, отчёт и изображения находятся в каталоге lab9. Консольные проверки: `python test_cli.py ./lab9` (PowerShell: `python test_cli.py .\lab9.exe`).
