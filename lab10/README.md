# Лабораторная работа №10

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 10

AVL-дерево. Префиксное дерево (Trie)

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать самобалансирующееся AVL-дерево со вставкой, поиском, удалением и четырьмя случаями поворотов. Для варианта 8 найти наименьшего общего предка двух ключей. Реализовать префиксное дерево Trie со вставкой, поиском, удалением и импортом слов из файла. Сравнить вставку и поиск в AVL и BST на случайных и отсортированных данных для N = 1000, 5000, 10000; дополнительно сравнить эти структуры с Trie на строках.

## 2 Теоретическая часть

### 2.1 BST и AVL

В бинарном дереве поиска все ключи левого поддерева меньше ключа узла, все ключи правого - больше. Обычное BST не регулирует форму: вставка возрастающих ключей создаёт цепочку высоты N. Поиск и одна вставка тогда требуют O(N), построение дерева последовательными вставками - O(N²).

AVL поддерживает условие |h(left) - h(right)| ≤ 1 в каждом узле. Высота пустого поддерева равна 0, листа - 1; фактор баланса bf = h(left) - h(right). После изменения дерева высоты пересчитываются снизу вверх. Допустимы bf = -1, 0, 1. Балансировка ограничивает высоту O(log N), поэтому поиск, вставка и удаление имеют гарантированное время O(log N).

| Случай | Условие | Действие |
| --- | --- | --- |
| LL | bf > 1, bf(left) ≥ 0 | Правый поворот |
| RR | bf < -1, bf(right) ≤ 0 | Левый поворот |
| LR | bf > 1, bf(left) < 0 | Левый поворот потомка, затем правый узла |
| RL | bf < -1, bf(right) > 0 | Правый поворот потомка, затем левый узла |

Поворот сохраняет симметричный порядок ключей. Сначала обновляется высота бывшего корня, затем нового. В частности, при удалении фактор баланса тяжёлого потомка может быть нулём: в этом случае нужен малый поворот. После вставки достаточно одного места восстановления баланса (одного малого или одного двойного поворота); после удаления восстановление может потребоваться на нескольких уровнях до корня.

### 2.2 Удаление и LCA

Лист удаляется; узел с одним потомком заменяется потомком. При двух потомках ключ заменяется минимумом правого поддерева, затем узел этого минимума удаляется. На обратном пути выполняется balance. unique_ptr передаёт владение при поворотах и удалении, освобождая исключённые узлы.

LCA - самый глубокий общий предок двух узлов; узел считается предком самого себя. Сначала проверяется наличие обоих ключей. Если оба меньше текущего, спуск продолжается влево; если оба больше - вправо. Иначе текущий узел является LCA. Порядок аргументов значения не имеет. При равных существующих ключах ответом служит этот ключ, при отсутствии хотя бы одного - пустой optional. После поворотов форма и LCA могут измениться, поэтому ответ относится к текущему дереву.

### 2.3 Trie

Узел Trie хранит 26 ссылок на потомков для строчных латинских букв и маркер конца слова. Путь задаёт префикс. Поиск слова проверяет маркер, поиск префикса - наличие пути. Поэтому существующий путь «ca» ещё не означает наличие слова «ca». Удаление снимает маркер и удаляет только пустые узлы без маркера, сохраняя более длинные слова и общие префиксы. Обход потомков от a до z выдаёт слова лексикографически.

Вставка, поиск и удаление слова длины L выполняются за O(L) при фиксированном алфавите. Получение слов по префиксу требует O(P + 26V + S), где P - длина префикса, V - число посещённых узлов поддерева, S - сумма длин возвращаемых строк. Число ссылок в узлах равно 26T, где T - число различных префиксов, включая корень. T ≤ 1 + сумма длин уникальных слов. Большое число пустых ссылок является основным недостатком простой реализации.

## 3 Постановка задачи и формат данных

Вариант 8. Часть 1: вставка, балансировка, поиск, удаление AVL и LCA. Часть 2: вставка, поиск, удаление Trie и импорт из файла. Часть 3: AVL и обычное BST; время вставки и поиска для N = 1000, 5000, 10000, случайный и возрастающий порядок; таблица зависимости времени от N. Выполнено дополнительное сравнение BST, AVL и Trie на строках.

`SearchTree<Key, Balanced>` использует один тип узла и одинаковый порядок сравнения для BST и AVL. В BST вставка и поиск итеративны, сохранённые высоты не используются; фактическая высота вычисляется отдельным обходом вне измерения. BST нужен для сравнительного анализа, удаление реализовано в AVL. Освобождение обоих деревьев итеративно, поэтому цепочка из 10000 узлов не вызывает рекурсивного уничтожения. Копирование запрещено. AVL дополнительно проверяет строгие границы ключей, истинные высоты и баланс каждого узла. Повторы не создают новые узлы.

Trie принимает только ASCII a-z, длина слова до 256 символов включительно. Ограничение длины ограничивает глубину рекурсивного удаления, перечисления и уничтожения. Проверка всей строки предшествует вставке. Для некорректного ввода публичные операции выбрасывают invalid_argument. Пустая строка разрешена как слово; startsWith("") означает существование пустого пути и всегда возвращает true, даже в пустом Trie. Повторная вставка возвращает false, удаление отсутствующего слова - false.

Импорт читает разделённые пробельными символами токены из файла, допускает UTF-8 BOM в начале и окончания строк LF/CRLF. Регистровая нормализация и удаление пунктуации не выполняются. Неподходящие токены целиком пропускаются и учитываются как rejected. Повторы учитываются отдельно. Ошибка открытия или чтения сообщается исключением; уже импортированные слова при ошибке чтения сохраняются. Для проверки используется файл с содержимым:

```text
cat car dog cart catfish cat
BAD cat! apple apply
```

По умолчанию программа сама создаёт этот вход во временной папке, импортирует его через importFile и удаляет при выходе. Для собственного словаря предусмотрен параметр --import. Исходные тексты содержат весь демонстрационный вход, отдельный файл данных для запуска не требуется.

## 4 Листинг программы с комментариями

Полные тексты всех четырёх файлов. tests.cpp входит в сборку; проверки действуют и при NDEBUG. Стандартные контейнеры используются для владения, эталонной проверки и подготовки данных, структуры поиска реализованы самостоятельно.

### trees.hpp

```cpp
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
```

### trie.hpp

```cpp
#pragma once
#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab10 {
class Trie {
    // Ветви соответствуют буквам a-z, terminal отмечает конец отдельного слова.
    struct Node {
        std::array<std::unique_ptr<Node>,26> children{};
        bool terminal = false;
        bool empty() const {
            for (const auto& p : children) if (p) return false;
            return true;
        }
    };
    Node root_;
    std::size_t size_ = 0;
    static void check(const std::string& word) {
        if (word.size() > 256) throw std::invalid_argument("Word exceeds 256 characters");
        for (unsigned char ch : word)
            if (ch < 'a' || ch > 'z') throw std::invalid_argument("Expected lowercase ASCII a-z");
    }
    // Проходим по буквам; наличие пути ещё не означает наличие полного слова.
    const Node* find(const std::string& word) const {
        const Node* p = &root_;
        for (char ch : word) {
            p = p->children[static_cast<std::size_t>(ch-'a')].get();
            if (!p) return nullptr;
        }
        return p;
    }
    // Сначала снимаем признак конца слова, затем удаляем только ненужные ветви.
    static bool erase(Node& p, const std::string& word, std::size_t i) {
        if (i == word.size()) {
            if (!p.terminal) return false;
            p.terminal = false;
            return true;
        }
        auto& child = p.children[static_cast<std::size_t>(word[i]-'a')];
        if (!child || !erase(*child,word,i+1)) return false;
        if (!child->terminal && child->empty()) child.reset();
        return true;
    }
    // Обход детей по алфавиту формирует отсортированный список слов.
    static void collect(const Node& p, std::string& word, std::vector<std::string>& out) {
        if (p.terminal) out.push_back(word);
        for (std::size_t i = 0; i < 26; ++i) if (p.children[i]) {
            word.push_back(static_cast<char>('a'+i));
            collect(*p.children[i],word,out);
            word.pop_back();
        }
    }
public:
    struct ImportStats { std::size_t added=0, duplicates=0, rejected=0; };
    bool insert(const std::string& word) {
        check(word); // Проверяем всю строку до изменения дерева.
        Node* p = &root_;
        for (char ch : word) {
            auto& next = p->children[static_cast<std::size_t>(ch-'a')];
            if (!next) next = std::make_unique<Node>();
            p = next.get();
        }
        if (p->terminal) return false;
        p->terminal = true; ++size_;
        return true;
    }
    bool search(const std::string& word) const {
        check(word); const Node* p = find(word);
        return p && p->terminal;
    }
    // Для префикса достаточно существования пути, независимо от terminal.
    bool startsWith(const std::string& prefix) const {
        check(prefix); return find(prefix) != nullptr;
    }
    bool remove(const std::string& word) {
        check(word); bool removed = erase(root_,word,0);
        if (removed) --size_;
        return removed;
    }
    // Находим узел префикса и собираем только его поддерево.
    std::vector<std::string> wordsByPrefix(std::string prefix) const {
        check(prefix); std::vector<std::string> result;
        const Node* p = find(prefix);
        if (p) collect(*p,prefix,result);
        return result;
    }
    std::size_t size() const { return size_; }
    // Неверные слова учитываем отдельно; корректные слова продолжаем загружать.
    ImportStats importStream(std::istream& in) {
        ImportStats stats;
        std::string word;
        bool first = true;
        while (in >> word) {
            // UTF-8 BOM допустим только в начале файла.
            if (first && word.compare(0,3,"\xEF\xBB\xBF") == 0) word.erase(0,3);
            first = false;
            if (word.empty()) continue;
            try {
                if (insert(word)) ++stats.added; else ++stats.duplicates;
            } catch (const std::invalid_argument&) { ++stats.rejected; }
        }
        if (in.bad() || (in.fail() && !in.eof())) throw std::runtime_error("Dictionary read failed");
        return stats;
    }
    ImportStats importFile(const std::filesystem::path& path) {
        std::ifstream in(path,std::ios::binary);
        if (!in) throw std::runtime_error("Cannot open dictionary file");
        return importStream(in);
    }
};
} // namespace lab10
```

### tests.cpp

```cpp
#include "trees.hpp"
#include "trie.hpp"
#include <climits>
#include <numeric>
#include <random>
#include <set>
#include <sstream>

namespace {
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
template<class F> void invalid(F f) {
    bool caught = false;
    try { f(); } catch (const std::invalid_argument&) { caught = true; }
    require(caught,"Invalid Trie input was accepted");
}
}
// Проверяем инварианты после изменений, затем сравниваем со стандартным множеством.
void runTests() {
    using namespace lab10;
    for (const auto& keys : std::vector<std::vector<int>>{
             {30,20,10},{10,20,30},{30,10,20},{10,30,20}}) {
        AVLTree<int> t;
        for (int k : keys) { require(t.insert(k),"Rotation insert"); require(t.valid(),"Rotation invariant"); }
        require(t.height()==2 && t.lca(10,30)==20,"LL/RR/LR/RL root");
    }
    AVLTree<int> edge;
    require(!edge.remove(0) && !edge.lca(0,0) && edge.height()==0,"Empty AVL");
    for (int k : {0,INT_MIN,INT_MAX}) edge.insert(k);
    require(!edge.insert(0) && edge.size()==3,"AVL duplicate");
    require(edge.lca(INT_MIN,INT_MAX)==0 && edge.lca(0,0)==0,"LCA extremes");
    require(edge.lca(INT_MAX,INT_MIN)==0 && !edge.lca(0,17),"LCA order/missing");
    require(edge.remove(0) && edge.remove(INT_MIN) && edge.remove(INT_MAX),"Delete root/last");
    require(edge.valid() && edge.size()==0,"Empty after deletion");
    // Все 5040 порядков вставки: после каждого удаления проверяем высоты и BST.
    // Перебор перестановок покрывает все порядки вставки семи разных ключей.
    std::vector<int> perm(7); std::iota(perm.begin(),perm.end(),0);
    do {
        AVLTree<int> t;
        std::set<int> expected;
        for (int k : perm) {
            t.insert(k); expected.insert(k);
            require(t.valid(),"Exhaustive insertion");
        }
        for (int k : perm) {
            require(t.remove(k),"Exhaustive removal"); expected.erase(k);
            require(t.valid() && t.inOrder()==std::vector<int>(expected.begin(),expected.end()),"Deletion invariant");
        }
    } while (std::next_permutation(perm.begin(),perm.end()));
    // Фиксированное начальное состояние делает случайные проверки повторяемыми.
    std::mt19937 rng(1008);
    AVLTree<int> avl;
    std::set<int> expected;
    for (int i=0; i<10000; ++i) {
        int key=static_cast<int>(rng()%1000)-500;
        switch (rng()%3) {
        case 0: require(avl.insert(key)==expected.insert(key).second,"Random insert"); break;
        case 1: require(avl.remove(key)==(expected.erase(key)!=0),"Random remove"); break;
        default: require(avl.search(key)==(expected.count(key)!=0),"Random search");
        }
        require(avl.valid() && avl.inOrder()==std::vector<int>(expected.begin(),expected.end()),"Random AVL invariant");
    }
    BST<int> bst;
    for (int i=0; i<10000; ++i) bst.insert(i);
    require(bst.height()==10000 && bst.size()==10000 && bst.search(9999) && !bst.search(10000),"Skew BST");
    require(!bst.insert(9999) && bst.inOrder().size()==10000,"BST duplicate/traversal");
    Trie trie;
    require(!trie.search("") && trie.startsWith("") && !trie.remove(""),"Empty Trie");
    require(trie.insert("") && trie.search("") && trie.remove(""),"Empty word");
    for (const auto& w : {"car","cart","cat","catfish","dog"}) trie.insert(w);
    require(!trie.insert("cat") && !trie.search("ca") && trie.startsWith("ca"),"Word vs prefix");
    require(trie.wordsByPrefix("ca")==std::vector<std::string>({"car","cart","cat","catfish"}),"Prefix list");
    require(trie.remove("car") && trie.search("cart") && !trie.search("car"),"Keep longer word");
    require(trie.remove("catfish") && trie.search("cat") && !trie.startsWith("catf"),"Prune suffix");
    require(!trie.remove("missing"),"Missing Trie removal");
    invalid([&]{trie.insert("abc!");}); invalid([&]{trie.search("Cat");});
    invalid([&]{trie.remove("123");}); invalid([&]{trie.startsWith(" ");});
    invalid([&]{trie.insert(std::string(257,'a'));});
    require(!trie.startsWith("ab"),"Invalid insertion mutated Trie");
    require(trie.insert(std::string(256,'a')) && trie.remove(std::string(256,'a')),"Max word length");
    Trie imported;
    // Проверяем импорт с BOM, повторами и недопустимыми словами.
    std::istringstream in("\xEF\xBB\xBF" "cat car\r\ncat BAD cat! dog 123");
    auto stats=imported.importStream(in);
    require(stats.added==3 && stats.duplicates==1 && stats.rejected==3,"Import counters/BOM");
    std::istringstream empty;
    require(imported.importStream(empty).added==0,"Empty import");
    bool readError=false;
    std::istringstream broken; broken.setstate(std::ios::badbit);
    try { imported.importStream(broken); } catch (const std::runtime_error&) { readError=true; }
    require(readError,"Read error ignored");
    Trie randomTrie;
    std::set<std::string> words;
    for (int i=0; i<5000; ++i) {
        std::string w;
        for (unsigned j=0, n=rng()%7; j<n; ++j) w+=static_cast<char>('a'+rng()%4);
        if (rng()%2) require(randomTrie.insert(w)==words.insert(w).second,"Random Trie insert");
        else require(randomTrie.remove(w)==(words.erase(w)!=0),"Random Trie erase");
        require(randomTrie.search(w)==(words.count(w)!=0),"Random Trie search");
        require(randomTrie.wordsByPrefix("")==std::vector<std::string>(words.begin(),words.end()),"Random Trie contents");
    }
    AVLTree<std::string> strings;
    for (const auto& w : words) strings.insert(w);
    require(strings.valid() && strings.inOrder()==std::vector<std::string>(words.begin(),words.end()),"String AVL");
    require(strings.remove("") && strings.valid(),"String AVL delete");
}
```

### main.cpp

```cpp
#include "trees.hpp"
#include "trie.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <type_traits>

void runTests();
namespace {
using Clock=std::chrono::steady_clock;
volatile std::size_t checksum=0; // Результат поиска наблюдаем вне измеряемого цикла.
template<class F> double millis(F f) {
    const auto start=Clock::now(); f();
    return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
struct Result { double insert=0, search=0; int height=0; };
template<class Tree,class Key>
// Повторяем опыт пять раз на новых деревьях и берём медиану измерений.
Result measure(const std::vector<Key>& input,const std::vector<Key>& queries) {
    std::vector<double> insertion,search;
    Result result;
    for (int repeat=0; repeat<5; ++repeat) {
        Tree t;
        insertion.push_back(millis([&]{ for (const auto& k : input) t.insert(k); }));
        std::size_t found=0;
        search.push_back(millis([&]{ for (const auto& k : queries) found+=t.search(k); }));
        checksum=checksum+found;
        if (found!=input.size() || t.size()!=input.size()) throw std::runtime_error("Benchmark result mismatch");
        if constexpr (!std::is_same_v<Tree,lab10::Trie>) result.height=t.height();
    }
    std::sort(insertion.begin(),insertion.end()); std::sort(search.begin(),search.end());
    result.insert=insertion[2]; result.search=search[2];
    return result;
}
// Записываем число шестью буквами в системе счисления с основанием 26.
std::string word(int key) {
    std::string s(6,'a');
    for (int i=5; i>=0; --i) { s[static_cast<std::size_t>(i)]=static_cast<char>('a'+key%26); key/=26; }
    return s;
}
// Все структуры получают одинаковые ключи и запросы для сравнения времени.
void benchmark() {
    std::mt19937 rng(1008);
    std::cout << "\nNUMERIC BENCHMARK: median of 5, milliseconds, N inserts / 2N searches\n"
              << "order N BST_insert AVL_insert BST_search AVL_search BST_h AVL_h\n";
    for (bool sorted : {false,true}) for (int n : {1000,5000,10000}) {
        std::vector<int> input(static_cast<std::size_t>(n)),queries(static_cast<std::size_t>(2*n));
        std::iota(input.begin(),input.end(),0); std::iota(queries.begin(),queries.end(),0);
        if (!sorted) std::shuffle(input.begin(),input.end(),rng);
        std::shuffle(queries.begin(),queries.end(),rng);
        auto b=measure<lab10::BST<int>>(input,queries);
        auto a=measure<lab10::AVLTree<int>>(input,queries);
        std::cout << (sorted?"sorted ":"random ") << n << ' ' << b.insert << ' ' << a.insert
                  << ' ' << b.search << ' ' << a.search << ' ' << b.height << ' ' << a.height << '\n';
    }
    std::cout << "\nSTRING BENCHMARK: 6 lowercase letters, same method\n"
              << "order N BST_insert AVL_insert Trie_insert BST_search AVL_search Trie_search\n";
    for (bool sorted : {false,true}) for (int n : {1000,5000,10000}) {
        std::vector<std::string> input,queries;
        for (int i=0; i<n; ++i) input.push_back(word(i));
        for (int i=0; i<2*n; ++i) queries.push_back(word(i));
        if (!sorted) std::shuffle(input.begin(),input.end(),rng);
        std::shuffle(queries.begin(),queries.end(),rng);
        auto b=measure<lab10::BST<std::string>>(input,queries);
        auto a=measure<lab10::AVLTree<std::string>>(input,queries);
        auto t=measure<lab10::Trie>(input,queries);
        std::cout << (sorted?"sorted ":"random ") << n << ' ' << b.insert << ' ' << a.insert
                  << ' ' << t.insert << ' ' << b.search << ' ' << a.search << ' ' << t.search << '\n';
    }
    std::cout << "Checksum: " << checksum << '\n';
}
template<class T> void show(const std::vector<T>& values) {
    for (const auto& x : values) std::cout << x << ' ';
    std::cout << '\n';
}
// Демонстрационный вход создаётся во временной папке, затем удаляется.
// Поэтому к сдаваемой работе не нужны отдельные текстовые файлы.
class DemoFile {
public:
    std::filesystem::path path=std::filesystem::temp_directory_path()/
        ("lab10-dictionary-"+std::to_string(Clock::now().time_since_epoch().count())+".txt");
    DemoFile() {
        std::ofstream out(path,std::ios::binary);
        out << "cat car dog cart catfish cat\nBAD cat! apple apply\n";
        out.close();
        if (!out) throw std::runtime_error("Cannot create demo dictionary");
    }
    ~DemoFile() { std::error_code ec; std::filesystem::remove(path,ec); }
};
// Показываем четыре типа поворотов, операции AVL и работу словаря Trie.
void demo(const std::filesystem::path& dictionary) {
    using lab10::AVLTree;
    std::cout << "AVL ROTATIONS\n";
    const char* names[]={"LL (right)","RR (left)","LR (left-right)","RL (right-left)"};
    int i=0;
    for (const auto& keys : std::vector<std::vector<int>>{{30,20,10},{10,20,30},{30,10,20},{10,30,20}}) {
        AVLTree<int> t; for (int k : keys) t.insert(k);
        std::cout << names[i++] << ": input "; show(keys); t.print(std::cout);
    }
    std::cout << "\nAVL OPERATIONS\nInput: 10 20 30 40 50 25\n";
    AVLTree<int> t; for (int k : {10,20,30,40,50,25}) t.insert(k);
    t.print(std::cout);
    std::cout << "In-order: "; show(t.inOrder());
    std::cout << "search(25): " << t.search(25) << "; search(99): " << t.search(99)
              << "\nLCA(10,25): " << *t.lca(10,25) << "; LCA(25,50): " << *t.lca(25,50)
              << "; LCA(10,99) exists: " << t.lca(10,99).has_value() << '\n';
    for (int k : {10,40,30}) {
        std::cout << "Remove " << k << ": " << t.remove(k) << "; valid: " << t.valid() << '\n';
        t.print(std::cout);
    }
    std::cout << "\nTRIE FILE IMPORT\n";
    lab10::Trie trie; auto stats=trie.importFile(dictionary);
    std::cout << "Added: " << stats.added << "; duplicates: " << stats.duplicates
              << "; rejected: " << stats.rejected << '\n';
    std::cout << "All words: "; show(trie.wordsByPrefix(""));
    std::cout << "search(cat): " << trie.search("cat") << "; search(ca): " << trie.search("ca")
              << "; startsWith(ca): " << trie.startsWith("ca") << '\n';
    std::cout << "Prefix ca: "; show(trie.wordsByPrefix("ca"));
    std::cout << "remove(car): " << trie.remove("car") << "; search(cart): " << trie.search("cart") << '\n';
    std::cout << "remove(catfish): " << trie.remove("catfish") << "; search(cat): " << trie.search("cat") << '\n';
    std::cout << "After removal: "; show(trie.wordsByPrefix(""));
}
}
// Аргументы выбирают проверку, импорт словаря или полную демонстрацию.
int main(int argc,char** argv) {
    try {
        std::cout << std::boolalpha << std::fixed << std::setprecision(3);
        if (argc==2 && std::string(argv[1])=="--test") {
            runTests(); std::cout << "All tests passed: 4 rotations, 5040 permutations, 10000 AVL / 5000 Trie random operations.\n";
            return 0;
        }
        if (argc==3 && std::string(argv[1])=="--import") { demo(std::filesystem::u8path(argv[2])); return 0; }
        if (argc!=1) { std::cerr << "Usage: lab10 [--test | --import dictionary_path]\n"; return 2; }
        runTests(); std::cout << "All tests passed.\n";
        DemoFile file; demo(file.path); benchmark();
        return 0;
    } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
```

## 5 Результаты AVL

![Четыре случая поворотов](screenshots/rotations.png)

Рисунок 1 - Изображение фактического консольного вывода LL, RR, LR и RL. В каждом случае последовательность из трёх ключей приводит к корню 20, детям 10 и 30 и высоте 2. Метки L и R показывают направление связи; h и bf - высоту и фактор баланса.

![AVL, поиск, LCA и удаление](screenshots/avl.png)

Рисунок 2 - Фактический вывод для последовательности 10, 20, 30, 40, 50, 25, включая дерево до удаления и после каждого изменения.

Получен корень 30, левое поддерево с корнем 20 и детьми 10, 25, правое поддерево с корнем 40 и правым ребёнком 50. Симметричный обход: 10, 20, 25, 30, 40, 50. search(25) = true, search(99) = false; LCA(10,25) = 20, LCA(25,50) = 30, LCA(10,99) отсутствует. Удаляются 10 как лист, 40 как узел с одним потомком и 30 как узел с двумя потомками. После каждого удаления valid = true; остаются ключи 20, 25, 50.

## 6 Результаты Trie и импорта

![Импорт и операции Trie](screenshots/trie.png)

Рисунок 3 - Фактический вывод импорта демонстрационного файла и операций Trie.

Импорт добавил 7 уникальных слов, встретил 1 повтор cat и пропустил 2 токена BAD и cat!. Полный список: apple, apply, car, cart, cat, catfish, dog. Поиск cat успешен, поиск ca неуспешен, префикс ca существует и выдаёт car, cart, cat, catfish. После удаления car слово cart остаётся; после удаления catfish слово cat остаётся. Итоговый список: apple, apply, cart, cat, dog.

## 7 Проверка корректности

![Результат автоматических проверок](screenshots/tests.png)

Рисунок 4 - Фактический результат запуска с --test.

| Проверка | Ожидаемый результат | Результат |
| --- | --- | --- |
| LL, RR, LR, RL | Корень 20, высота 2, корректные высоты и баланс | Пройдено |
| Все 5040 перестановок 7 ключей | Баланс после каждой вставки и удаления; совпадение со std::set после каждого удаления | Пройдено |
| 10000 случайных операций AVL | Результаты insert/remove/search, полный порядок и баланс совпадают с эталоном | Пройдено |
| Пустой AVL, повтор, INT_MIN, INT_MAX | Корректные размеры, границы, удаление корня и последнего узла | Пройдено |
| LCA | Перестановка аргументов, равные ключи, отсутствующий ключ | Пройдено |
| BST из 10000 возрастающих ключей | Высота 10000, поиск, повтор и итеративное освобождение | Пройдено |
| Trie: слово и префикс | Сохранение общих путей, лексикографический список | Пройдено |
| Trie: пустая строка, предел 256 | Вставка и удаление, отклонение длины 257 | Пройдено |
| Trie: неподходящие символы | Исключение до изменения дерева | Пройдено |
| Импорт | Счётчики, BOM, CRLF, пустой поток и ошибка чтения | Пройдено |
| 5000 случайных операций Trie | Полный список и результаты операций совпадают со std::set | Пройдено |
| AVL для строк | Строгий порядок и баланс, удаление пустого ключа | Пройдено |

Сборка: Zig 0.13.0 c++ (Clang), Windows x64, C++17, -O2 -Wall -Wextra -Werror -pedantic. Программа завершила тесты без ошибок. Дополнительно проверены успешный импорт пользовательского файла, сообщение при отсутствии файла и код возврата 2 при неизвестном аргументе.

## 8 Сравнительный эксперимент

Пять повторов для каждой структуры и набора данных; в таблицах приведена медиана, единица - миллисекунда. Время вставки включает выделение узлов; создание входов, сортировка времён, вычисление высоты и уничтожение дерева находятся вне замеров. В каждом повторе создаётся пустое дерево. Для каждого N вставляются N уникальных ключей, затем выполняются 2N поисков: N успешных и N неуспешных, в перемешанном порядке. Число найденных значений проверяется после каждого замера и добавляется к наблюдаемой контрольной сумме, что препятствует удалению поискового цикла оптимизатором.

Целые ключи - от 0 до N-1; запросы - от 0 до 2N-1. Случайный порядок получается std::shuffle с mt19937, seed 1008; возрастающий порядок создаётся iota. Все сравниваемые структуры получают одни и те же входы и запросы в пределах строки таблицы. Строки - шестибуквенная запись номера по основанию 26 с буквами a-z и ведущими a. Лексикографический порядок совпадает с числовым. Это синтетический набор с общими префиксами, благоприятный для Trie; результаты нельзя переносить на любой естественный словарь. Реализация shuffle может давать разные перестановки в разных стандартных библиотеках.

### 8.1 Числовые ключи

| Порядок | N | BST вставка, мс | AVL вставка, мс | BST поиск 2N, мс | AVL поиск 2N, мс | Высота BST | Высота AVL |
| --- | --- | --- | --- | --- | --- | --- | --- |
| случайный | 1000 | 0.128 | 0.211 | 0.085 | 0.074 | 19 | 12 |
| случайный | 5000 | 0.797 | 1.383 | 0.705 | 0.437 | 30 | 15 |
| случайный | 10000 | 1.650 | 2.854 | 1.252 | 1.221 | 32 | 16 |
| возрастающий | 1000 | 1.149 | 0.141 | 3.104 | 0.065 | 1000 | 10 |
| возрастающий | 5000 | 40.985 | 1.222 | 128.073 | 0.635 | 5000 | 13 |
| возрастающий | 10000 | 181.979 | 1.838 | 574.706 | 1.107 | 10000 | 14 |

![Замеры числовых деревьев](screenshots/numeric.png)

Рисунок 5 - Фактический вывод измерений BST и AVL для целых чисел.

### 8.2 Строковые ключи

| Порядок | N | BST вставка, мс | AVL вставка, мс | Trie вставка, мс | BST поиск 2N, мс | AVL поиск 2N, мс | Trie поиск 2N, мс |
| --- | --- | --- | --- | --- | --- | --- | --- |
| случайный | 1000 | 0.157 | 0.212 | 0.089 | 0.212 | 0.225 | 0.036 |
| случайный | 5000 | 1.860 | 2.528 | 0.584 | 2.187 | 1.798 | 0.214 |
| случайный | 10000 | 4.630 | 4.495 | 1.838 | 4.737 | 4.628 | 0.574 |
| возрастающий | 1000 | 5.873 | 0.292 | 0.087 | 17.709 | 0.281 | 0.033 |
| возрастающий | 5000 | 134.735 | 1.945 | 0.885 | 444.609 | 2.683 | 0.492 |
| возрастающий | 10000 | 632.375 | 4.912 | 1.413 | 1738.926 | 3.665 | 0.599 |

![Замеры структур для строк](screenshots/strings.png)

Рисунок 6 - Фактический вывод измерений BST, AVL и Trie для строк. Контрольная сумма 800000 соответствует всем успешным поискам за пять повторов.

Для возрастающих 10000 целых ключей высота BST равна 10000, AVL - 14. В данном запуске BST затратило на вставку примерно в 99.0 раза больше времени, на пакет поиска - в 519.2 раза больше. Это согласуется с деградацией BST до цепочки. При случайном порядке различия зависят от формы и накладных расходов: поддержка высот и повороты AVL могут увеличивать стоимость вставки. Оценка по высоте дополняет замеры и не зависит от фоновой нагрузки.

Замеры коротких операций чувствительны к таймеру, кэшу, распределению памяти и фоновой нагрузке Windows. Порядок измерений фиксирован: BST, AVL, затем Trie для строк. Прогрев и доверительные интервалы отдельно не рассчитывались; медиана пяти повторов снижает влияние одиночных задержек. Это учебный эксперимент на одной системе, а не универсальное соотношение скоростей. Память здесь оценивается аналитически, без измерения рабочего набора процесса.

## 9 Анализ сложности и сравнение

Пусть N - число ключей, h - высота, L - длина строки, T - число узлов Trie, A = 26. Для целых ключей одно сравнение имеет O(1). В таблице для BST указаны средняя оценка при случайном порядке различных ключей и худшая; для AVL - гарантированная худшая. Для строк одно сравнение может требовать O(L).

| Характеристика | BST | AVL | Trie |
| --- | --- | --- | --- |
| Поиск, целые ключи | O(log N) / O(N) | O(log N) | Требуется кодирование ключа в строку |
| Вставка, целые ключи | O(log N) / O(N) | O(log N) | Требуется кодирование |
| Удаление, целые ключи | O(h), в сравнительном BST не реализовано | O(log N) | Требуется кодирование |
| Поиск, вставка, удаление строки | O(L log N) / O(LN) | O(L log N) | O(L) |
| Построение из N возрастающих целых | O(N²) | O(N log N) | Зависит от длины кодирования |
| Память структуры без ключей | O(N) | O(N), поле высоты | O(A T) ссылок |
| Хранение строковых ключей | Сумма длин ключей + O(N) | Сумма длин ключей + O(N) | Общие префиксы разделяются |
| Поиск по префиксу | Можно реализовать через упорядоченный обход | Можно реализовать через диапазон ключей | Непосредственный спуск за O(P) |
| Автодополнение | Требует дополнительных операций | Требует дополнительных операций | Обход поддерева префикса |
| Гарантия формы | Нет | h = O(log N) | Глубина ограничена длиной слова |

LCA в AVL выполняет два поиска и один спуск: O(log N) времени и O(1) дополнительной памяти. Вставка и удаление AVL используют O(log N) стека; малый поворот требует O(1) времени и памяти. Проверка valid и полный inOrder требуют O(N) времени, результат обхода занимает O(N), стек обхода O(h). Итеративный поиск и вставка BST используют O(1) дополнительной памяти. Измерение высоты BST использует O(h) стека указателей, итеративное уничтожение - O(1) дополнительной памяти и O(N) времени. Визуализация AVL печатает O(Nh) символов отступов в худшем случае.

Trie использует O(L) новых узлов при вставке совершенно нового пути; при удалении требуется O(L) стека. Фиксированный массив потомков проверяется при очистке за O(26) на уровень. Импорт файла суммарной длины S требует O(S) времени при фиксированном алфавите, не считая стоимости внешнего ввода; новые узлы занимают O(26T). Публичное ограничение длины 256 ограничивает глубину рекурсивных процедур Trie. Рекурсивный деструктор Trie освобождает O(26T) ячеек и использует стек, ограниченный максимальной длиной слова.

## 10 Ответы на контрольные вопросы

### AVL-дерево

1. **Что такое AVL и отличие от BST?** AVL - BST, в котором высоты двух поддеревьев каждого узла отличаются не более чем на 1. Обычное BST такого ограничения не имеет и может выродиться в цепочку.

2. **Что такое фактор баланса?** Разность h(left) - h(right). Здесь пустое дерево имеет высоту 0. Значения -1, 0, 1 допустимы; 2 или -2 после изменения требуют поворота.

3. **Какие существуют повороты?** Малые левый и правый, двойные левый-правый и правый-левый. Обозначения LL, RR, LR, RL описывают направление дисбаланса, а не направление малого поворота.

4. **Когда применяется правый или левый поворот?** Правый - когда bf > 1 и bf(left) ≥ 0. Левый - когда bf < -1 и bf(right) ≤ 0. Равенство нулю особенно важно после удаления.

5. **Когда применяются двойные повороты?** LR при bf > 1 и bf(left) < 0: сначала левый поворот левого потомка, затем правый корня. RL при bf < -1 и bf(right) > 0: сначала правый правого потомка, затем левый корня.

6. **Какова сложность операций AVL?** Поиск, вставка и удаление целого ключа O(log N) в худшем случае. Полный обход O(N). Для строк сравнение может добавить множитель L.

7. **Почему дерево самобалансирующееся?** После вставки и удаления алгоритм сам пересчитывает высоты и выполняет повороты, поддерживая ограничение баланса без вмешательства пользователя.

8. **Как часто происходит балансировка при вставке?** Высоты проверяются по пути к корню, O(log N) узлов. Если возник дисбаланс, достаточно исправить первый снизу несбалансированный узел одним малым или одним двойным поворотом. Не каждая вставка требует поворота.

9. **Отличие от красно-чёрного дерева?** AVL строже ограничивает разность высот, красно-чёрное дерево использует цвета и одинаковую чёрную высоту путей. Обе структуры дают O(log N); AVL часто имеет меньшую высоту, а красно-чёрное дерево может требовать меньше изменений структуры при удалении. Практическая скорость зависит от реализации и нагрузки.

10. **Когда AVL эффективнее BST?** Когда порядок вставки может быть упорядоченным или неблагоприятным и нужна гарантированная стоимость поиска. На случайном входе обычное BST тоже может иметь небольшую высоту и меньшие накладные расходы, но гарантии не даёт.

### Префиксное дерево

11. **Что такое Trie и где используется?** Дерево символов, в котором пути соответствуют префиксам, а маркеры отмечают целые слова. Используется для словарей, автодополнения, проверки слов и поиска общих префиксов.

12. **Сложность поиска и от чего зависит?** O(L) для строки длины L при O(1) доступе к потомку. В данной реализации также проверяются все символы, что сохраняет O(L). При большом алфавите и другом контейнере потомков оценка зависит от стоимости перехода.

13. **Trie или хеш-таблица для строк?** Для точного поиска хеш-таблица часто компактнее и имеет ожидаемое O(L) с учётом вычисления хеша и сравнения. Trie даёт O(L) без зависимости от коллизий и удобен для префиксных запросов. Победитель зависит от длины строк, общности префиксов, алфавита и требований к памяти.

14. **Как реализовать автодополнение?** Найти узел префикса, затем обойти его поддерево, выдавая пути с маркером конца слова. Для top-k можно остановиться после k результатов; для ранжирования по популярности нужны счётчики и соответствующая стратегия отбора.

15. **Недостатки и объём памяти Trie?** Много узлов, пустых ссылок и переходов по памяти; ограниченный алфавит простой реализации. При T узлах и A ячейках потомков память O(AT). Общие префиксы уменьшают T. Radix Tree сжимает цепочки, а разреженные контейнеры уменьшают число пустых ссылок.

## 11 Выводы

Выполнены три части варианта 8: реализованы AVL с четырьмя случаями поворотов, поиском, всеми случаями удаления и LCA; Trie с импортом слов из файла, вставкой, поиском, удалением и префиксным перечислением. Пройдены исчерпывающие и случайные проверки с эталоном std::set. Замеры на трёх размерах подтвердили влияние порядка вставки на BST: возрастающие ключи дают цепочку, AVL сохраняет логарифмическую высоту. Trie обеспечивает поиск по длине строки и удобные префиксные операции, оплачивая это массивами ссылок в каждом узле. Измерения на синтетических строках представлены отдельно от числового сравнения.

## 12 Репозиторий и запуск

[Лабораторная работа №10 на GitHub](https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab10)

Сборка из папки lab10 компилятором с поддержкой C++17:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab10.exe
.\lab10.exe
```

Полный запуск выполняет тесты, демонстрацию обеих структур и все замеры. Отдельные режимы:

```powershell
.\lab10.exe --test
.\lab10.exe --import "C:\path\dictionary.txt"
```

--import читает указанный файл и выполняет демонстрацию операций без замеров. Если ваш словарь не содержит демонстрационных слов, соответствующие поиски и удаления вернут false. Ошибка файла возвращает код 1, неверные параметры - код 2. Пустой файл допустим. Никаких сетевых запросов программа не выполняет. В каталоге работы находятся отчёт README.md, исходники и изображения в screenshots/.
