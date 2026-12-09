#pragma once
#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

namespace lab10 {
// Один набор правил сравнения для AVL и BST. Повторы не хранятся.
template<class Key, bool Balanced> class SearchTree {
    struct Node {
        Key key;
        int height = 1;
        std::unique_ptr<Node> left, right;
        explicit Node(const Key& k) : key(k) {}
    };
    using Link = std::unique_ptr<Node>;
    Link root_;
    std::size_t size_ = 0;
    // Высота пустого поддерева равна 0; лист имеет высоту 1.
    static int h(const Link& p) { return p ? p->height : 0; }
    static int bf(const Link& p) { return h(p->left) - h(p->right); }
    static void update(Link& p) { p->height = 1 + std::max(h(p->left), h(p->right)); }
    // Правый поворот сохраняет порядок ключей; высоты обновляются снизу вверх.
    static void rightRotate(Link& y) {
        auto x = std::move(y->left);
        y->left = std::move(x->right);
        update(y);
        x->right = std::move(y);
        update(x);
        y = std::move(x);
    }
    // Левый поворот симметричен правому и переносит правого потомка в корень.
    static void leftRotate(Link& x) {
        auto y = std::move(x->right);
        x->right = std::move(y->left);
        update(x);
        y->left = std::move(x);
        update(y);
        x = std::move(y);
    }
    // При модуле баланса больше 1 выбираем одиночный или двойной поворот.
    static void balance(Link& p) {
        if (!p) return;
        update(p);
        if (bf(p) > 1) {
            if (bf(p->left) < 0) leftRotate(p->left); // LR
            rightRotate(p); // LL
        } else if (bf(p) < -1) {
            if (bf(p->right) > 0) rightRotate(p->right); // RL
            leftRotate(p); // RR
        }
    }
    // После обычной вставки BST восстанавливаем баланс на обратном ходе рекурсии.
    static bool avlInsert(Link& p, const Key& key) {
        if (!p) { p = std::make_unique<Node>(key); return true; }
        bool added;
        if (key < p->key) added = avlInsert(p->left, key);
        else if (p->key < key) added = avlInsert(p->right, key);
        else return false;
        balance(p);
        return added;
    }
    static bool avlRemove(Link& p, const Key& key) {
        if (!p) return false;
        bool removed;
        if (key < p->key) removed = avlRemove(p->left, key);
        else if (p->key < key) removed = avlRemove(p->right, key);
        else {
            if (!p->left || !p->right) {
                auto child = p->left ? std::move(p->left) : std::move(p->right);
                p = std::move(child);
            } else {
                // При двух потомках заменяем ключ минимальным ключом правого поддерева.
                const Node* next = p->right.get();
                while (next->left) next = next->left.get();
                Key replacement = next->key;
                p->key = replacement;
                avlRemove(p->right, replacement);
            }
            removed = true;
        }
        balance(p); // Удаление может потребовать балансировки до корня.
        return removed;
    }
    // Одновременно проверяем границы ключей, сохранённые высоты и баланс AVL.
    static int validate(const Node* p, const Key* low, const Key* high) {
        if (!p) return 0;
        if ((low && !(*low < p->key)) || (high && !(p->key < *high))) return -1;
        int l = validate(p->left.get(), low, &p->key);
        int r = validate(p->right.get(), &p->key, high);
        if (l < 0 || r < 0 || std::abs(l-r) > 1 || p->height != 1+std::max(l,r)) return -1;
        return 1+std::max(l,r);
    }
    static void printNode(const Node* p, std::ostream& out, int depth, const char* side) {
        if (!p) return;
        out << std::string(static_cast<std::size_t>(depth)*3, ' ') << side << p->key
            << " (h=" << p->height << ", bf=" << h(p->left)-h(p->right) << ")\n";
        printNode(p->left.get(), out, depth+1, "L: ");
        printNode(p->right.get(), out, depth+1, "R: ");
    }
public:
    SearchTree() = default;
    SearchTree(const SearchTree&) = delete;
    SearchTree& operator=(const SearchTree&) = delete;
    // Освобождение даже вырожденного BST без рекурсивного стека.
    ~SearchTree() {
        while (root_) {
            if (root_->left) {
                auto left = std::move(root_->left);
                root_->left = std::move(left->right);
                left->right = std::move(root_);
                root_ = std::move(left);
            } else {
                auto right = std::move(root_->right);
                root_ = std::move(right);
            }
        }
    }
    // Параметр Balanced выбирает реализацию AVL или обычного BST при компиляции.
    bool insert(const Key& key) {
        bool added;
        if constexpr (Balanced) added = avlInsert(root_, key);
        else {
            Link* p = &root_;
            while (*p) {
                if (key < (*p)->key) p = &(*p)->left;
                else if ((*p)->key < key) p = &(*p)->right;
                else return false;
            }
            *p = std::make_unique<Node>(key);
            added = true;
        }
        if (added) ++size_;
        return added;
    }
    // На каждом шаге исключаем одно поддерево по сравнению с текущим ключом.
    bool search(const Key& key) const {
        const Node* p = root_.get();
        while (p) {
            if (key < p->key) p = p->left.get();
            else if (p->key < key) p = p->right.get();
            else return true;
        }
        return false;
    }
    bool remove(const Key& key) {
        static_assert(Balanced, "Deletion is implemented for AVL");
        bool removed = avlRemove(root_, key);
        if (removed) --size_;
        return removed;
    }
    // Общий предок найден, когда пути к двум существующим ключам расходятся.
    std::optional<Key> lca(const Key& a, const Key& b) const {
        if (!search(a) || !search(b)) return std::nullopt;
        const Node* p = root_.get();
        while (p) {
            if (a < p->key && b < p->key) p = p->left.get();
            else if (p->key < a && p->key < b) p = p->right.get();
            else return p->key;
        }
        return std::nullopt;
    }
    // Явный стек выполняет обход слева направо и выдаёт ключи по возрастанию.
    std::vector<Key> inOrder() const {
        std::vector<Key> result;
        std::vector<const Node*> stack;
        const Node* p = root_.get();
        while (p || !stack.empty()) {
            while (p) { stack.push_back(p); p = p->left.get(); }
            p = stack.back(); stack.pop_back();
            result.push_back(p->key); p = p->right.get();
        }
        return result;
    }
    // У AVL высота сохранена; у BST вычисляем её обходом с глубинами узлов.
    int height() const {
        if constexpr (Balanced) return h(root_);
        int result = 0;
        std::vector<std::pair<const Node*,int>> stack;
        if (root_) stack.push_back({root_.get(),1});
        while (!stack.empty()) {
            auto [p,depth] = stack.back(); stack.pop_back();
            result = std::max(result,depth);
            if (p->left) stack.push_back({p->left.get(),depth+1});
            if (p->right) stack.push_back({p->right.get(),depth+1});
        }
        return result;
    }
    std::size_t size() const { return size_; }
    bool valid() const {
        static_assert(Balanced, "Height validation is implemented for AVL");
        return validate(root_.get(),nullptr,nullptr) >= 0 && inOrder().size() == size_;
    }
    void print(std::ostream& out) const {
        static_assert(Balanced, "Print stored heights only for AVL");
        printNode(root_.get(),out,0,"root: ");
    }
};
template<class Key> using AVLTree = SearchTree<Key,true>;
template<class Key> using BST = SearchTree<Key,false>;
} // namespace lab10
