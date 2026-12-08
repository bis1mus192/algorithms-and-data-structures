// Встроенные проверки assert должны выполняться и в оптимизированной сборке.
#ifdef NDEBUG
#undef NDEBUG
#endif
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <string>

// Собственный расширяемый массив: STL-контейнеры не используются.
// T должен быть конструируемым по умолчанию и копируемым.
template<class T> class Buffer {
    std::unique_ptr<T[]> data;
    std::size_t cap=0;
public:
    Buffer()=default;
    Buffer(const Buffer&)=delete;
    Buffer& operator=(const Buffer&)=delete;
    T& operator[](std::size_t i) { return data[i]; }
    const T& operator[](std::size_t i) const { return data[i]; }
    // Возвращаем количество выделенных ячеек.
    std::size_t capacity() const { return cap; }
    // Удваиваем буфер и переносим элементы из логического порядка в непрерывный диапазон.
    void grow(std::size_t count, std::size_t start=0) {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (cap > static_cast<std::size_t>(-1)/2)
            throw std::length_error("Capacity overflow");
        std::size_t next=cap ? cap*2 : 2;
        auto p=std::make_unique<T[]>(next);
        for (std::size_t i=0;i<count;++i) p[i]=data[(start+i)%cap];
        data=std::move(p); cap=next;
    }
};

template<class T> class Stack {
    Buffer<T> data;
    std::size_t count=0;
public:
    // Сохраняем новый элемент; при нехватке места расширяем массив.
    void push(const T& x) {
        T value=x; // Защита от ссылки на элемент при расширении.
        if (count==data.capacity()) data.grow(count);
        data[count]=value; ++count;
    }
    // Возвращаем верхний элемент и восстанавливаем состояние после удаления.
    T pop() {
        T value=top(); --count; return value;
    }
    // Читаем верхний элемент; пустой контейнер вызывает исключение.
    const T& top() const {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (isEmpty()) throw std::underflow_error("Empty stack");
        return data[count-1];
    }
    // Проверяем нулевой размер контейнера.
    bool isEmpty() const { return count==0; }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const { return count; }
    // Стабильное уплотнение сохраняет порядок от дна к вершине.
    std::size_t removeOdd() {
        std::size_t kept=0, old=count;
        for (std::size_t i=0;i<count;++i)
            if (data[i]%2==0) data[kept++]=data[i];
        count=kept; return old-kept;
    }
};

template<class T> class Queue {
    Buffer<T> data;
    std::size_t head=0, count=0;
public:
    // Добавляем значение в конец кольцевого буфера; при расширении выравниваем начало.
    void enqueue(const T& x) {
        T value=x;
        if (count==data.capacity()) { data.grow(count,head); head=0; }
        data[(head+count)%data.capacity()]=value; ++count;
    }
    // Возвращаем первый элемент и сдвигаем начало кольцевой очереди.
    T dequeue() {
        T value=front();
        head=(head+1)%data.capacity(); --count; return value;
    }
    // Читаем первый элемент после проверки непустоты.
    const T& front() const {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (isEmpty()) throw std::underflow_error("Empty queue");
        return data[head];
    }
    // Проверяем нулевой размер контейнера.
    bool isEmpty() const { return count==0; }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const { return count; }
    // Сравнение логических позиций кольцевого буфера без изменения очереди.
    bool isPalindrome() const {
        for (std::size_t i=0;i<count/2;++i)
            if (!(data[(head+i)%data.capacity()]==
                  data[(head+count-1-i)%data.capacity()])) return false;
        return true;
    }
};

template<class T> class Deque {
    struct Node {
        T value; Node* prev=nullptr; Node* next=nullptr;
        explicit Node(const T& x):value(x) {}
    };
    Node* head=nullptr;
    Node* tail=nullptr;
    std::size_t count=0;
    // Исключаем узел из структуры и освобождаем принадлежащую ему память.
    void erase(Node* p) {
        if (p->prev) p->prev->next=p->next; else head=p->next;
        if (p->next) p->next->prev=p->prev; else tail=p->prev;
        delete p; --count;
    }
public:
    Deque()=default;
    Deque(const Deque&)=delete;
    Deque& operator=(const Deque&)=delete;
    // Сохраняем адрес следующего узла до удаления текущего.
    ~Deque() { while (head) erase(head); }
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
    // Читаем первый элемент после проверки непустоты.
    const T& front() const {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (isEmpty()) throw std::underflow_error("Empty deque");
        return head->value;
    }
    // Читаем последний элемент после проверки непустоты.
    const T& back() const {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (isEmpty()) throw std::underflow_error("Empty deque");
        return tail->value;
    }
    // Извлекаем первый элемент; обращение к пустому контейнеру отклоняется.
    T pop_front() { T value=front(); erase(head); return value; }
    // Извлекаем последний элемент; обращение к пустому контейнеру отклоняется.
    T pop_back() { T value=back(); erase(tail); return value; }
    // Проверяем нулевой размер контейнера.
    bool isEmpty() const { return count==0; }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const { return count; }
    // Удаляем нечётные числа и возвращаем количество удалённых элементов.
    std::size_t removeOdd() {
        std::size_t old=count;
        for (Node* p=head;p;) {
            Node* next=p->next;
            if (p->value%2!=0) erase(p);
            p=next;
        }
        return old-count;
    }
};

template<class T> class PriorityQueue {
    Buffer<T> heap;
    std::size_t count=0;
    // Минимальная куча: значение родителя не больше значений детей.
    void heapifyUp(std::size_t i) {
        while (i>0) {
            std::size_t p=(i-1)/2;
            if (!(heap[i]<heap[p])) break;
            std::swap(heap[i],heap[p]); i=p;
        }
    }
    // Опускаем элемент к меньшему ребёнку до восстановления свойства минимальной кучи.
    void heapifyDown(std::size_t i) {
        while (i<count/2) {
            std::size_t child=2*i+1;
            if (child+1<count && heap[child+1]<heap[child]) ++child;
            if (!(heap[child]<heap[i])) break;
            std::swap(heap[i],heap[child]); i=child;
        }
    }
public:
    // Сохраняем новый элемент; при нехватке места расширяем массив.
    void push(const T& x) {
        T value=x;
        if (count==heap.capacity()) heap.grow(count);
        heap[count]=value; ++count; heapifyUp(count-1);
    }
    // Читаем верхний элемент; пустой контейнер вызывает исключение.
    const T& top() const {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (isEmpty()) throw std::underflow_error("Empty priority queue");
        return heap[0];
    }
    // Возвращаем верхний элемент и восстанавливаем состояние после удаления.
    T pop() {
        T value=top();
        if (count>1) heap[0]=heap[count-1];
        --count; if (count) heapifyDown(0); return value;
    }
    // Проверяем нулевой размер контейнера.
    bool isEmpty() const { return count==0; }
    // Возвращаем сохранённое число элементов без обхода контейнера.
    std::size_t size() const { return count; }
};

// Проверяем получение исключения при обращении к пустой структуре.
template<class F> void underflow(F f) {
    bool caught=false;
    // Исключения из операций передаются соответствующему обработчику.
    try { f(); } catch (const std::underflow_error&) { caught=true; }
    assert(caught);
}

// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main() {
    std::cout<<std::boolalpha;
    Stack<int> s;
    // Проверяем получение исключения при обращении к пустой структуре.
    underflow([&]{s.pop();}); underflow([&]{s.top();});
    assert(s.removeOdd()==0);
    for (int x:{-3,-2,-1,0,1,2,3,4}) s.push(x);
    assert(s.removeOdd()==4 && s.size()==4);
    std::cout<<"Stack without odd (top -> bottom): ";
    for (int expected:{4,2,0,-2}) {
        assert(s.top()==expected); std::cout<<s.pop()<<' ';
    }
    std::cout<<'\n'; assert(s.isEmpty());
    s.push(1); s.push(-3); assert(s.removeOdd()==2 && s.isEmpty());
    s.push(2); s.push(s.top()); assert(s.removeOdd()==0 && s.pop()==2);

    Queue<int> q;
    // Проверяем получение исключения при обращении к пустой структуре.
    underflow([&]{q.dequeue();}); underflow([&]{q.front();});
    assert(q.isPalindrome());
    q.enqueue(9); assert(q.isPalindrome()); q.dequeue();
    for (int x:{1,2,3,2,1}) q.enqueue(x);
    assert(q.isPalindrome() && q.size()==5 && q.front()==1);
    std::cout<<"Queue [1 2 3 2 1] palindrome: "<<q.isPalindrome()<<'\n';
    for (int x:{1,2,3,2,1}) assert(q.dequeue()==x);
    for (int x:{1,2,2,1}) q.enqueue(x);
    assert(q.isPalindrome()); q.dequeue(); q.enqueue(7);
    assert(!q.isPalindrome());
    std::cout<<"Queue [2 2 1 7] palindrome: "<<q.isPalindrome()<<'\n';
    while (!q.isEmpty()) q.dequeue();
    // Многократный переход через конец массива и расширение после перехода через конец кольцевого буфера.
    for (int i=0;i<1000;++i) { q.enqueue(i); assert(q.dequeue()==i); }
    for (int i=0;i<1000;++i) q.enqueue(i);
    for (int i=0;i<1000;++i) assert(q.dequeue()==i);

    Deque<int> d;
    // Проверяем получение исключения при обращении к пустой структуре.
    underflow([&]{d.pop_front();}); underflow([&]{d.pop_back();});
    // Проверяем получение исключения при обращении к пустой структуре.
    underflow([&]{d.front();}); underflow([&]{d.back();});
    assert(d.removeOdd()==0);
    for (int x:{-3,-2,-1,0,1,2,3,4}) d.push_back(x);
    assert(d.removeOdd()==4 && d.size()==4);
    assert(d.front()==-2 && d.back()==4);
    std::cout<<"Deque without odd (front -> back): ";
    for (int expected:{-2,0,2,4}) {
        assert(d.front()==expected); std::cout<<d.pop_front()<<' ';
    }
    std::cout<<'\n'; assert(d.isEmpty());
    d.push_front(3); d.push_back(-1);
    assert(d.removeOdd()==2 && d.isEmpty());
    d.push_front(2); d.push_front(0); d.push_back(4);
    assert(d.removeOdd()==0 && d.pop_back()==4);
    assert(d.pop_front()==0 && d.pop_back()==2 && d.isEmpty());
    d.push_back(9); assert(d.pop_front()==9 && d.isEmpty());

    PriorityQueue<int> pq;
    // Проверяем получение исключения при обращении к пустой структуре.
    underflow([&]{pq.pop();}); underflow([&]{pq.top();});
    for (int x:{30,10,50,20,-5,10,0}) pq.push(x);
    assert(pq.size()==7);
    std::cout<<"Min-heap pop order: ";
    for (int expected:{-5,0,10,10,20,30,50}) {
        assert(pq.top()==expected); std::cout<<pq.pop()<<' ';
    }
    std::cout<<'\n'; assert(pq.isEmpty());
    for (int i=1000;i>=0;--i) pq.push(i);
    for (int i=0;i<=1000;++i) assert(pq.pop()==i);
    for (int i=0;i<1000;++i) { pq.push(i); assert(pq.pop()==i); }
    PriorityQueue<std::string> words;
    words.push("z"); words.push("a"); assert(words.pop()=="a");
    Queue<std::string> w;
    w.enqueue("one"); w.enqueue("two"); w.enqueue("one");
    assert(w.isPalindrome());
    std::cout<<"Empty access exceptions: PASS\n";
    std::cout<<"Boundary, growth, wrap-around, order tests: PASS\n";
    std::cout<<"All tests: PASS\n";
}
