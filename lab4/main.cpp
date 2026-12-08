// Встроенные проверки assert должны выполняться и в оптимизированной сборке.
#ifdef NDEBUG
#undef NDEBUG
#endif
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

// Узлами владеет только список. Копирование запрещено во избежание
// поверхностного копирования указателей и двойного delete.
template<class T> class SinglyLinkedList {
    struct Node {
        T data; Node* next;
        explicit Node(const T& x) : data(x), next(nullptr) {}
    };
    Node* head=nullptr;
    Node* tail=nullptr;
    std::size_t count=0;
public:
    SinglyLinkedList()=default;
    SinglyLinkedList(const SinglyLinkedList&)=delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&)=delete;
    ~SinglyLinkedList() { clear(); }
    // Создаём узел перед первым элементом и обновляем начало списка.
    void push_front(const T& x) {
        Node* p=new Node(x); p->next=head; head=p;
        if (!tail) tail=p;
        ++count;
    }
    // Добавляем элемент в конец, сохраняя связь с прежним последним элементом.
    void push_back(const T& x) {
        Node* p=new Node(x);
        if (tail) tail->next=p; else head=p;
        tail=p; ++count;
    }
    // Ищем ключ; при отсутствии возвращаем пустой указатель.
    const T* find(const T& x) const {
        for (auto p=head; p; p=p->next)
            if (p->data==x) return &p->data;
        return nullptr;
    }
    // Удаляется первое вхождение; prev нужен для изменения связи.
    bool remove(const T& x) {
        Node* prev=nullptr; Node* p=head;
        while (p && !(p->data==x)) { prev=p; p=p->next; }
        if (!p) return false;
        if (prev) prev->next=p->next; else head=p->next;
        if (p==tail) tail=prev;
        delete p; --count; return true;
    }
    // Удаляем элементы, удовлетворяющие предикату, сохраняя связи оставшихся узлов.
    template<class Predicate> std::size_t remove_if(Predicate pred) {
        std::size_t removed=0; Node* prev=nullptr; Node* p=head;
        while (p) {
            // Перед удалением сохраняем следующую позицию и перенастраиваем соседние связи.
            if (pred(p->data)) {
                Node* next=p->next;
                if (prev) prev->next=next; else head=next;
                if (p==tail) tail=prev;
                delete p; p=next; --count; ++removed;
            } else { prev=p; p=p->next; }
        }
        return removed;
    }
    // Освобождаем узлы и возвращаем контейнер в пустое состояние.
    void clear() noexcept {
        // Сохраняем адрес следующего узла до удаления текущего.
        while (head) { Node* p=head; head=head->next; delete p; }
        tail=nullptr; count=0;
    }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const noexcept { return count; }
    // Проверяем, что контейнер пуст.
    bool empty() const noexcept { return !head; }
    // Выводим элементы контейнера в порядке обхода.
    void print(std::ostream& os=std::cout) const {
        os<<'[';
        for (auto p=head; p; p=p->next) {
            os<<p->data; if (p->next) os<<", ";
        }
        os<<"]\n";
    }
};

template<class T> class DoublyLinkedList {
public:
    // Полученный узел принадлежит списку; клиент не меняет его связи.
    struct Node {
        T data; Node* prev=nullptr; Node* next=nullptr;
        explicit Node(const T& x) : data(x) {}
    };
private:
    Node* head=nullptr;
    Node* tail=nullptr;
    std::size_t count=0;
public:
    DoublyLinkedList()=default;
    DoublyLinkedList(const DoublyLinkedList&)=delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&)=delete;
    ~DoublyLinkedList() { clear(); }
    // Создаём узел перед первым элементом и обновляем начало списка.
    void push_front(const T& x) {
        Node* p=new Node(x); p->next=head;
        if (head) head->prev=p; else tail=p;
        head=p; ++count;
    }
    // Добавляем элемент в конец, сохраняя связь с прежним последним элементом.
    void push_back(const T& x) {
        Node* p=new Node(x); p->prev=tail;
        if (tail) tail->next=p; else head=p;
        tail=p; ++count;
    }
    // Ищем ключ; при отсутствии возвращаем пустой указатель.
    Node* find(const T& x) {
        for (auto p=head; p; p=p->next)
            if (p->data==x) return p;
        return nullptr;
    }
    // Ищем ключ; при отсутствии возвращаем пустой указатель.
    const Node* find(const T& x) const {
        for (auto p=head; p; p=p->next)
            if (p->data==x) return p;
        return nullptr;
    }
    // Предусловие: p == nullptr либо живой узел именно этого списка.
    void insert_after(Node* p,const T& x) {
        if (!p) { push_front(x); return; }
        Node* q=new Node(x); q->prev=p; q->next=p->next;
        if (p->next) p->next->prev=q; else tail=q;
        p->next=q; ++count;
    }
    // Исключаем узел из структуры и освобождаем принадлежащую ему память.
    void erase(Node* p) {
        if (!p) return;
        if (p->prev) p->prev->next=p->next; else head=p->next;
        if (p->next) p->next->prev=p->prev; else tail=p->prev;
        delete p; --count;
    }
    // Извлекаем первый элемент; обращение к пустому контейнеру отклоняется.
    void pop_front() {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (!head) throw std::underflow_error("Empty list");
        erase(head);
    }
    // Извлекаем последний элемент; обращение к пустому контейнеру отклоняется.
    void pop_back() {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (!tail) throw std::underflow_error("Empty list");
        erase(tail);
    }
    // Удаляем найденный ключ и обновляем состояние контейнера.
    bool remove(const T& x) {
        auto p=find(x); if (!p) return false;
        erase(p); return true;
    }
    // Сравниваем симметричные элементы, не изменяя список.
    bool isPalindrome() const {
        auto left=head; auto right=tail;
        for (std::size_t i=0; i<count/2; ++i) {
            if (!(left->data==right->data)) return false;
            left=left->next; right=right->prev;
        }
        return true;
    }
    // Освобождаем узлы и возвращаем контейнер в пустое состояние.
    void clear() noexcept {
        // Сохраняем адрес следующего узла до удаления текущего.
        while (head) { Node* p=head; head=head->next; delete p; }
        tail=nullptr; count=0;
    }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const noexcept { return count; }
    // Проверяем, что контейнер пуст.
    bool empty() const noexcept { return !head; }
    // Выводим элементы контейнера в порядке обхода.
    void print(std::ostream& os=std::cout) const {
        os<<'[';
        for (auto p=head; p; p=p->next) {
            os<<p->data; if (p->next) os<<", ";
        }
        os<<"]\n";
    }
    // Обходим список от хвоста к голове по обратным связям.
    void printReverse(std::ostream& os=std::cout) const {
        os<<'[';
        for (auto p=tail; p; p=p->prev) {
            os<<p->data; if (p->prev) os<<", ";
        }
        os<<"]\n";
    }
};

// Сохраняем печатное представление списка в строку для проверки результата.
template<class L> std::string text(const L& list) {
    std::ostringstream os; list.print(os); return os.str();
}
// Проверяем получение исключения при обращении к пустой структуре.
template<class F> void underflow(F f) {
    bool caught=false;
    // Исключения из операций передаются соответствующему обработчику.
    try { f(); } catch(const std::underflow_error&) { caught=true; }
    assert(caught);
}
// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main() {
    std::cout<<std::boolalpha;
    SinglyLinkedList<int> s;
    assert(s.empty() && !s.find(1) && !s.remove(1));
    for (int x:{6,5,4,2,2,1,0,-2}) s.push_front(x);
    std::cout<<"Singly original: "; s.print();
    assert(s.find(4) && !s.find(99));
    auto removed=s.remove_if([](int x){ return x%2==0; });
    assert(removed==6 && text(s)=="[1, 5]\n");
    std::cout<<"Remove even ("<<removed<<"): "; s.print();
    assert(s.remove(1) && s.remove(5) && s.empty());
    s.push_back(2); s.push_back(4);
    assert(s.remove_if([](int x){return x%2==0;})==2 && s.empty());
    s.push_back(7); assert(text(s)=="[7]\n"); s.clear(); s.clear();

    DoublyLinkedList<int> d;
    assert(d.empty() && d.isPalindrome());
    // Проверяем получение исключения при обращении к пустой структуре.
    underflow([&]{d.pop_front();}); underflow([&]{d.pop_back();});
    for (int x:{1,2,3,2,1}) d.push_back(x);
    auto before=text(d);
    std::cout<<"Doubly original: "; d.print();
    std::cout<<"Reverse traversal: "; d.printReverse();
    assert(d.isPalindrome() && text(d)==before);
    std::cout<<"Odd palindrome: "<<d.isPalindrome()<<'\n';
    d.pop_front(); d.pop_back(); assert(d.isPalindrome());
    d.insert_after(d.find(3),4); assert(!d.isPalindrome());
    std::cout<<"After insert 4: "; d.print();
    std::cout<<"Palindrome: "<<d.isPalindrome()<<'\n';
    assert(d.remove(4) && !d.remove(99));
    d.clear(); for (int x:{1,2,2,1}) d.push_back(x);
    assert(d.isPalindrome());
    std::cout<<"Even palindrome: "<<d.isPalindrome()<<'\n';
    d.clear(); d.insert_after(nullptr,9); assert(d.isPalindrome());
    d.pop_back(); assert(d.empty()); d.push_front(8); d.pop_front();
    d.push_back(1); d.insert_after(d.find(1),2);
    std::ostringstream reverse; d.printReverse(reverse);
    assert(reverse.str()=="[2, 1]\n");
    d.erase(d.find(1)); d.erase(d.find(2)); d.erase(nullptr);
    assert(d.empty() && d.size()==0);
    DoublyLinkedList<std::string> words;
    for (const auto& x:{"top","middle","top"}) words.push_back(x);
    const auto& cw=words; assert(cw.find("middle") && cw.isPalindrome());
    std::cout<<"String palindrome: "<<words.isPalindrome()<<'\n';
    std::cout<<"Empty palindrome: "<<d.isPalindrome()<<'\n';
    std::cout<<"Tests: PASS\n";
}
