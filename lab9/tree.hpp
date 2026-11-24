#pragma once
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
    static void walk(const Node* n, int order, std::vector<int>& out) {
        if (!n) return;
        if (order == 0) out.push_back(n->key);
        walk(n->left.get(), order, out);
        if (order == 1) out.push_back(n->key);
        walk(n->right.get(), order, out);
        if (order == 2) out.push_back(n->key);
    }
    static int heightOf(const Node* n) {
        return n ? 1 + std::max(heightOf(n->left.get()),
                                heightOf(n->right.get())) : 0;
    }
    static bool chain(const Node* n) {
        if (!n) return true;
        if (n->left && n->right) return false;
        return chain(n->left ? n->left.get() : n->right.get());
    }
    // Границы предков проверяются строго, без key +/- 1 и переполнения.
    static bool valid(const Node* n, std::optional<int> low,
                      std::optional<int> high) {
        if (!n) return true;
        if ((low && n->key <= *low) || (high && n->key >= *high))
            return false;
        return valid(n->left.get(), low, n->key) &&
               valid(n->right.get(), n->key, high);
    }
    static void draw(const Node* n, std::ostream& out,
                     const std::string& indent, const std::string& label) {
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
    std::vector<int> preOrder() const { return traversal(0); }
    std::vector<int> inOrder() const { return traversal(1); }
    std::vector<int> postOrder() const { return traversal(2); }
    std::vector<int> traversal(int order) const {
        std::vector<int> out;
        walk(root_.get(), order, out);
        return out;
    }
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
    int height() const { return heightOf(root_.get()); }
    bool isDegenerate() const { return chain(root_.get()); }
    bool isBST() const { return valid(root_.get(), {}, {}); }
    void print(std::ostream& out) const {
        if (!root_) out << "(empty)\n";
        else draw(root_.get(), out, "", "root: ");
    }
};

class BST : public BinaryTree {
    static bool add(std::unique_ptr<Node>& n, int key) {
        if (!n) { n = std::make_unique<Node>(key); return true; }
        if (key == n->key) return false; // Дубликат не создаёт узел.
        return add(key < n->key ? n->left : n->right, key);
    }
    static bool erase(std::unique_ptr<Node>& n, int key) {
        if (!n) return false;
        if (key < n->key) return erase(n->left, key);
        if (key > n->key) return erase(n->right, key);
        if (!n->left || !n->right) {
            // Сначала отделяем потомка, затем уничтожаем прежний узел.
            auto child = std::move(n->left ? n->left : n->right);
            n = std::move(child);
        } else {
            const Node* next = n->right.get();
            while (next->left) next = next->left.get();
            n->key = next->key;
            erase(n->right, next->key);
        }
        return true;
    }
public:
    bool insert(int key) { return add(root_, key); }
    bool remove(int key) { return erase(root_, key); }
    bool search(int key) const {
        const Node* n = root_.get();
        while (n && n->key != key)
            n = key < n->key ? n->left.get() : n->right.get();
        return n != nullptr;
    }
    std::optional<int> minimum() const {
        const Node* n = root_.get();
        if (!n) return {};
        while (n->left) n = n->left.get();
        return n->key;
    }
    std::optional<int> maximum() const {
        const Node* n = root_.get();
        if (!n) return {};
        while (n->right) n = n->right.get();
        return n->key;
    }
};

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
