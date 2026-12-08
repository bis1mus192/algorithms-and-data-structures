# Лабораторная работа №4

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 4

Односвязный и двусвязный списки  
Проверка палиндрома

Дисциплина: Алгоритмы и структуры данных  
Вариант 8  
Средний уровень

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать шаблонные связные списки, освоить изменение связей при вставке и удалении узлов, обеспечить освобождение памяти. Разработать проверку палиндрома для двусвязного списка и удаление чётных элементов для односвязного списка, проверить граничные случаи и оценить сложность операций.

## 2 Теоретическая часть

Связный список состоит из отдельно выделенных узлов. Узел хранит значение и ссылку next на следующий узел; двусвязный узел дополнительно содержит prev. Указатель head обозначает начало списка, tail - конец. У пустого списка оба равны nullptr, число элементов равно нулю. Для непустого двусвязного списка head-&gt;prev и tail-&gt;next равны nullptr, а соседние связи взаимно согласованы.

В отличие от динамического массива узлы не обязаны располагаться подряд. Доступ по индексу требует обхода за O(n). Вставка на концах выполняется за O(1), если хранится tail. Удаление с конца односвязного списка требует поиска предыдущего узла; двусвязный список получает его через prev за O(1). Цена двусвязности - дополнительный указатель в каждом узле и необходимость обновлять обе связи.

Палиндром - последовательность, совпадающая с собой при чтении в обратном порядке. Два указателя начинают с head и tail. После каждого успешного сравнения они движутся навстречу. Достаточно выполнить floor(n/2) сравнений. Пустая последовательность и один элемент считаются палиндромами; список не изменяется.

## 3 Постановка задачи

Вариант 8, средний уровень: реализовать шаблонный класс DoublyLinkedList с базовыми операциями и методом isPalindrome(). Реализованы push_front, push_back, pop_front, pop_back, find, insert_after, erase, remove, print, printReverse, clear, size и empty.

Базовая часть варианта 8: класс SinglyLinkedList с push_front, find, remove; дополнительное задание - удалить все чётные элементы. Удаление реализовано одним проходом remove_if с предикатом x % 2 == 0. remove удаляет только первое совпадение. Дополнительно предусмотрены push_back, print, clear, size и empty.

Каждый список единолично владеет своими узлами и освобождает их в clear и деструкторе. Копирование запрещено, поэтому случайное поверхностное копирование невозможно; перемещение в этой реализации не предоставлено. Новый узел полностью создаётся до включения в цепочку. Для insert_after и erase передаётся nullptr либо живой узел этого же списка; принадлежность узла не проверяется. После удаления указатель на него недействителен. Нулевой аргумент insert_after означает вставку в начало, erase(nullptr) ничего не делает. Удаление из пустого двусвязного списка вызывает underflow_error.

## 4 Листинг программы

```cpp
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
```

## 5 Результаты работы

```text
Singly original: [-2, 0, 1, 2, 2, 4, 5, 6]
Remove even (6): [1, 5]
Doubly original: [1, 2, 3, 2, 1]
Reverse traversal: [1, 2, 3, 2, 1]
Odd palindrome: true
After insert 4: [2, 3, 4, 2]
Palindrome: false
Even palindrome: true
String palindrome: true
Empty palindrome: true
Tests: PASS
```

![Результат работы 1](screenshots/results.png)

Рисунок 1 - изображение фактического вывода программы. Tests: PASS выводится только после успешного завершения встроенных проверок assert, которые включены независимо от NDEBUG. Проверены пустой список, один элемент, палиндромы чётной и нечётной длины, непалиндром, строковые значения, отсутствие изменения при проверке палиндрома, вставка в конец и обратный обход, удаление головы и хвоста, повторное использование после очистки, последовательные чётные значения, ноль, отрицательные числа и список только из чётных элементов.

## 6 Анализ сложности

Обозначения: n - число узлов. Сравнение, копирование и уничтожение одного значения T считаются O(1); для строк стоимость зависит от длины строки. Каждый контейнер занимает O(n) памяти. Узел односвязного списка содержит T и один указатель, двусвязного - T и два указателя; дополнительно возможны выравнивание и служебные данные аллокатора.

SinglyLinkedList: конструктор, size и empty - O(1); push_front и push_back - O(1) времени, O(1) дополнительной памяти на узел; find и remove - O(n) в худшем случае и O(1) вспомогательной памяти; remove_if - O(n) времени при O(1) предикате и O(1) памяти; print, clear и деструктор - O(n) времени и O(1) вспомогательной памяти. clear освобождает узлы итеративно, поэтому не расходует линейный стек.

DoublyLinkedList: конструктор, size, empty - O(1); push_front, push_back, pop_front, pop_back, insert_after, erase - O(1) при известном корректном узле. Вставка выделяет один узел. find и remove - O(n) из-за поиска; print, printReverse, clear и деструктор - O(n). Все перечисленные обходы используют O(1) вспомогательной памяти. isPalindrome выполняет не более floor(n/2) сравнений: O(n) в худшем случае, O(1) при первом несовпадении или n &lt; 2; дополнительная память O(1). Поиск узла перед insert_after или erase увеличивает суммарное время до O(n).

## 7 Ответы на контрольные вопросы

1. Чем список отличается от динамического массива

Массив хранит элементы непрерывно и обеспечивает доступ по индексу за O(1). Список связывает отдельные узлы указателями; доступ по индексу O(n), но локальные вставки не требуют сдвига остальных элементов.

2. Операции O(1) в односвязном списке

Вставка и удаление в начале, получение size при наличии счётчика, empty, вставка в конец при наличии tail. Вставка после известного узла и удаление после известного предшественника также O(1).

3. Почему удаление с конца требует O(n)

Для обновления tail нужно найти предпоследний узел. Указатель next не позволяет перейти назад, поэтому требуется обход от head.

4. Преимущества tail

Добавление в конец не требует прохода по всему списку. Можно сразу получить последний узел, но удаление из конца односвязного списка всё равно требует поиска предшественника.

5. Отличие двусвязного списка

Каждый узел содержит next и prev, поэтому обход возможен в обоих направлениях. На узел требуется больше памяти.

6. Какие операции выполняются быстрее

Удаление с конца и удаление известного узла без известного предшественника выполняются за O(1). Доступ к предыдущему узлу также O(1).

7. Что такое head и tail

Это указатели на первый и последний узлы. В пустом списке оба равны nullptr; в списке из одного узла они совпадают.

8. Удаление из середины односвязного списка

Найти предшественника, сохранить удаляемый узел, присвоить prev-&gt;next = victim-&gt;next, затем delete victim и уменьшить счётчик. При удалении последнего узла обновить tail.

9. Удаление из середины двусвязного списка

Связать предыдущий узел со следующим в обоих направлениях, затем удалить узел. Поиск предшественника не нужен, так как он доступен через prev.

10. Последствия неверного tail

tail может указывать на освобождённую память. Следующая вставка или обратный обход способны вызвать обращение к недействительной памяти и повреждение связей.

11. Реверс односвязного списка

За один проход хранить prev, current и next, разворачивать current-&gt;next в сторону prev. Старый head становится tail, последний обработанный узел - новым head. Время O(n), память O(1).

12. Обнаружение цикла

Алгоритм Флойда использует медленный и быстрый указатели с шагом один и два. Их встреча означает цикл; достижение nullptr означает отсутствие цикла. Время O(n), память O(1).

13. Когда выбирать список

Когда нужны частые локальные вставки и удаления при известных позициях, стабильные адреса остальных узлов и нет потребности в быстром доступе по индексу. При последовательной обработке массив часто выигрывает благодаря локальности памяти.

14. Дополнительная память узла

Один указатель для односвязного списка, два для двусвязного, плюс выравнивание и расходы аллокатора. На типичной 64-битной платформе сами указатели занимают 8 и 16 байт соответственно.

15. Почему доступ по индексу O(n)

Адрес i-го узла нельзя вычислить арифметически: нужно пройти цепочку ссылок. У двусвязного списка можно идти с ближайшего конца, но худшая оценка остаётся O(n).

## 8 Выводы

Реализованы два шаблонных списка с корректным обновлением крайних указателей и освобождением узлов. Проверка палиндрома использует встречный обход за O(n) времени и O(1) памяти. Удаление всех чётных элементов выполнено одним проходом. Встроенные проверки подтвердили обработку пустого списка, корректность граничных операций и работу со строковыми значениями. Двусвязный список ускоряет удаление с конца ценой дополнительной связи в узле.

## 9 Репозиторий

https://github.com/bis1mus192/algorithms-and-data-structures
