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
