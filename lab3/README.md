# Лабораторная работа №3

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 3

Реализация динамического массива  
Итераторы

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

Освоить управление динамической памятью в шаблонном контейнере, реализовать независимое копирование и передачу владения ресурсом, объединение векторов и обход через итераторы. Проверить корректность операций и обосновать их сложность.

## 2 Теоретическая часть

Динамический массив хранит элементы в непрерывной области памяти. Размер обозначает число логических элементов, ёмкость — число выделенных ячеек. При заполнении выделяется новый блок удвоенной ёмкости, элементы копируются, прежний блок освобождается. Указатели на элементы при перераспределении становятся недействительными.

Правило трёх объединяет деструктор, конструктор копирования и присваивание копированием. Правило пяти добавляет перемещение. Владение массивом инкапсулировано в unique_ptr&lt;T[]&gt;: он автоматически вызывает delete[] даже при исключениях. Сам массив и его операции реализованы самостоятельно без std::vector.

Итераторами служат T* и const T*. begin указывает на первый элемент, end — за последний. Интервал полуоткрытый. Обход возможен циклом range-based for, для непустого вектора также показан std::sort. Для пустого контейнера end возвращает тот же указатель без арифметики над nullptr.

## 3 Постановка задачи

Вариант 8, средний уровень: конструкторы по умолчанию и копирования, push_back, operator[], size, clear; полное правило пяти и concat(const Vector&amp; other). Метод concat выбран константным и возвращает новый контейнер, содержащий сначала элементы текущего, затем второго вектора. Оба исходных контейнера сохраняются. Дополнительно реализованы reserve, resize, pop_back и итераторы.

Ограничение учебной реализации: все ячейки ёмкости конструируются сразу, поэтому T должен быть конструируемым по умолчанию, копируемым и присваиваемым. clear и pop_back уменьшают логический размер; деструкторы резервных объектов вызываются при освобождении блока. Это отличается от времени жизни элементов в std::vector. Перемещённый контейнер пуст и пригоден для повторного использования.

## 4 Листинг программы

```cpp
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
 
// Учебная реализация: резервные ячейки также содержат объекты T.
// T должен поддерживать конструктор по умолчанию и копирование.
template<class T> class Vector {
    std::unique_ptr<T[]> data_;
    int size_ = 0, capacity_ = 0;
    static int checked(int n) {
        if (n < 0) throw std::invalid_argument("Negative size");
        return n;
    }
public:
    Vector() = default;
    explicit Vector(int n) : data_(new T[checked(n)]{}), size_(n), capacity_(n) {}
    Vector(int n, const T& value) : Vector(n) {
        for (int i=0; i<n; ++i) data_[i]=value;
    }
    Vector(const Vector& other) : Vector(other.size_) {
        for (int i=0; i<size_; ++i) data_[i]=other.data_[i];
    }
    Vector(Vector&& other) noexcept { swap(other); }
    ~Vector() = default; // unique_ptr вызывает delete[].
    Vector& operator=(const Vector& other) {
        if (this != &other) { Vector copy(other); swap(copy); }
        return *this;
    }
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) { Vector moved(std::move(other)); swap(moved); }
        return *this;
    }
    void swap(Vector& other) noexcept {
        data_.swap(other.data_);
        std::swap(size_,other.size_); std::swap(capacity_,other.capacity_);
    }
    int size() const noexcept { return size_; }
    int capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    T& operator[](int i) {
        if (i<0 || i>=size_) throw std::out_of_range("Index out of range");
        return data_[i];
    }
    const T& operator[](int i) const {
        if (i<0 || i>=size_) throw std::out_of_range("Index out of range");
        return data_[i];
    }
    void reserve(int n) {
        checked(n);
        if (n<=capacity_) return;
        std::unique_ptr<T[]> fresh(new T[n]{});
        for (int i=0; i<size_; ++i) fresh[i]=data_[i];
        data_.swap(fresh); capacity_=n;
    }
    void push_back(const T& value) {
        // Сохраняем значение до перераспределения: допустим v.push_back(v[0]).
        T saved(value);
        if (size_==capacity_) {
            if (capacity_>std::numeric_limits<int>::max()/2)
                throw std::length_error("Capacity overflow");
            reserve(capacity_ ? capacity_*2 : 1);
        }
        data_[size_]=saved; ++size_;
    }
    void pop_back() {
        if (empty()) throw std::underflow_error("Empty vector");
        --size_;
    }
    void clear() noexcept { size_=0; }
    void resize(int n, const T& value=T()) {
        checked(n);
        if (n<=size_) { size_=n; return; }
        T saved(value); reserve(n);
        for (int i=size_; i<n; ++i) data_[i]=saved;
        size_=n;
    }
    // concat возвращает новый вектор, исходные контейнеры не меняются.
    Vector concat(const Vector& other) const {
        if (other.size_>std::numeric_limits<int>::max()-size_)
            throw std::length_error("Size overflow");
        Vector result; result.reserve(size_+other.size_);
        for (const auto& x:*this) result.push_back(x);
        for (const auto& x:other) result.push_back(x);
        return result;
    }
    T* begin() noexcept { return data_.get(); }
    T* end() noexcept { return size_ ? data_.get()+size_ : data_.get(); }
    const T* begin() const noexcept { return data_.get(); }
    const T* end() const noexcept { return size_ ? data_.get()+size_ : data_.get(); }
};
 
template<class T> void print(const char* title,const Vector<T>& v) {
    std::cout<<title<<": [ "; for(const auto& x:v) std::cout<<x<<' ';
    std::cout<<"] size="<<v.size()<<" capacity="<<v.capacity()<<'\n';
}
template<class E,class F> void throws(F f) {
    bool caught=false; try { f(); } catch(const E&) { caught=true; }
    assert(caught);
}
int main() {
    Vector<int> a; assert(a.empty() && a.begin()==a.end());
    for(int x:{3,1,2}) a.push_back(x);
    print("a",a);
    Vector<int> b(a); b[0]=9; assert(a[0]==3);
    print("deep copy b",b);
    auto joined=a.concat(b); print("concat(a,b)",joined);
    assert(joined.size()==6 && joined[3]==9);
    auto self=a.concat(a); assert(self.size()==6 && a.size()==3);
    Vector<int> empty; assert(a.concat(empty).size()==3);
    assert(empty.concat(a).size()==3 && empty.concat(empty).empty());
    Vector<int> assigned; assigned=a; auto* same=&assigned; assigned=*same;
    assert(assigned[0]==3);
    Vector<int> moved(std::move(assigned)); assert(assigned.empty());
    assigned.push_back(42); assert(assigned[0]==42);
    Vector<int> target; target=std::move(moved); assert(moved.empty());
    auto* sameTarget=&target; target=std::move(*sameTarget); assert(target.size()==3);
    Vector<int> alias; alias.push_back(7); alias.push_back(alias[0]);
    assert(alias[1]==7);
    a.reserve(20); a.resize(5,8); a.pop_back(); print("resize/pop",a);
    const Vector<int>& ca=a; assert(ca[0]==3);
    std::sort(a.begin(),a.end()); print("sorted",a);
    const int cap=a.capacity(); a.clear(); assert(a.empty() && a.capacity()==cap);
    Vector<std::string> words(2,"hello");
    print("strings concat",words.concat(words));
    throws<std::out_of_range>([&]{ (void)a[0]; });
    throws<std::out_of_range>([&]{ (void)ca[-1]; });
    throws<std::underflow_error>([&]{ a.pop_back(); });
    throws<std::invalid_argument>([]{ Vector<int> bad(-1); });
    throws<std::invalid_argument>([&]{ a.resize(-1); });
    throws<std::invalid_argument>([&]{ a.reserve(-1); });
    Vector<int> zero(3); assert(zero[2]==0);
    std::cout<<"Tests: PASS\n";
    std::cout<<"Growth: "; Vector<int> growth;
    for(int i=0;i<10;++i) { growth.push_back(i); std::cout<<growth.capacity()<<' '; }
    std::cout<<'\n';
}
```

## 5 Результаты работы

```cpp
a: [ 3 1 2 ] size=3 capacity=4
deep copy b: [ 9 1 2 ] size=3 capacity=3
concat(a,b): [ 3 1 2 9 1 2 ] size=6 capacity=6
resize/pop: [ 3 1 2 8 ] size=4 capacity=20
sorted: [ 1 2 3 8 ] size=4 capacity=20
strings concat: [ hello hello hello hello ] size=4 capacity=4
Tests: PASS
Growth: 1 2 4 4 8 8 8 8 16 16 
```

![Результат работы 1](screenshots/results.png)

Изображение воспроизводит фактический вывод собранной программы. Проверки assert включены: независимость копии, оба присваивания, самоприсваивание, самоконкатенация, пустые аргументы, повторное использование после перемещения, добавление элемента самого вектора, строки и ошибочные индексы и размеры. Итог Tests: PASS означает успешное прохождение проверок.

## 6 Анализ сложности

Оценки приведены для элементарных операций над T за O(1). size, capacity, empty, operator[], begin, end, clear, pop_back и swap требуют O(1). Конструктор размера n и копирования требуют O(n) времени и памяти. Конструктор перемещения — O(1). Присваивание копированием — O(n + Cстар), перемещением — O(Cстар), поскольку освобождаются старые объекты. Деструктор — O(C), где C — ёмкость.

reserve(k) при расширении требует O(k + n) времени и O(k) дополнительной памяти: создаются все k объектов. resize при расширении с выделением — O(k + n), без него — O(k − n); уменьшение — O(1). concat для размеров n и m требует O(n + m) времени и памяти. push_back в худшем случае O(n), амортизированно O(1); дополнительная память при расширении O(n).

При n последовательных вставках ёмкость проходит 1, 2, 4, 8 и далее. Сумма перемещённых старых элементов 1 + 2 + 4 + … меньше 2n. Вместе с n записями это меньше 3n операций, а конструирование резервных ячеек также образует геометрическую сумму O(n). В выводе ёмкость после десяти добавлений: 1 2 4 4 8 8 8 8 16 16. Это даёт O(1) амортизированно, но не гарантирует постоянное время отдельной вставки.

## 7 Ответы на контрольные вопросы

1. Почему массив динамический

Память выделяется во время выполнения, и контейнер может менять размер по мере добавления элементов. Изменение ёмкости выполняется выделением другого блока.

2. Размер и ёмкость

size — число доступных логических элементов; capacity — число ячеек выделенного блока. Всегда выполняется 0 ≤ size ≤ capacity. После clear ёмкость сохраняется.

3. Зачем удваивать ёмкость

Геометрический рост ограничивает сумму копирований линейной функцией числа вставок. Рост на фиксированную величину приводит к квадратичной сумме копирований.

4. Амортизированная сложность push_back

O(1): дорогие расширения распределяются между многими дешёвыми добавлениями. Одна вставка при полном блоке требует O(n).

5. Правило трёх

Деструктор, конструктор копирования и копирующее присваивание согласованно управляют ресурсом. Если класс непосредственно владеет памятью, поверхностное копирование может привести к двойному освобождению.

6. Правило пяти

Дополняет правило трёх конструктором перемещения и перемещающим присваиванием. Эти методы передают владение вместо копирования элементов.

7. Копирование и присваивание

Конструктор создаёт новый объект на основе существующего. Присваивание заменяет состояние уже существующего объекта и должно корректно освободить его прежний ресурс.

8. Проверка самоприсваивания

Проверка адресов предотвращает удаление собственных данных перед их чтением и лишнюю работу. Copy-and-swap безопасен и без проверки, но проверка экономит копирование.

9. Итератор и указатель

Итератор предоставляет разыменование, переход и сравнение позиций. Указатель на элемент непрерывного массива подходит как итератор произвольного доступа.

10. Назначение begin и end

Они задают полуоткрытый диапазон элементов. end нельзя разыменовывать; при пустом контейнере begin равен end.

11. Поддержка range-based for

Нужно предоставить доступные begin и end, итераторы которых поддерживают сравнение, увеличение и разыменование. Константные перегрузки возвращают const T*.

12. Глубокое и поверхностное копирование

Глубокое копирование выделяет независимый блок и копирует значения. Поверхностное копирует лишь адрес, поэтому два объекта ошибочно начинают владеть одним ресурсом.

13. Семантика перемещения

Владение блоком передаётся другому объекту без покомпонентного копирования. Источник переводится в корректное пустое состояние; std::move позволяет выбрать соответствующую перегрузку.

14. Назначение noexcept

Обещает отсутствие исключений. Это позволяет стандартным контейнерам безопасно выбирать перемещение при перераспределении. Реализация обменивает лишь указатель и целые поля.

15. Освобождение памяти

Блок new T[] освобождается delete[], а не delete. Здесь unique_ptr&lt;T[]&gt; выполняет это автоматически ровно один раз; перемещение передаёт единственное владение.

## 8 Выводы

Реализован шаблонный динамический массив и объединение двух векторов. Проверки подтвердили независимость копий, корректную передачу владения и обработку ошибок. Геометрический рост ёмкости обеспечивает постоянную амортизированную стоимость добавления. Изучены RAII и различия между логическим размером и временем жизни объектов в учебной модели и std::vector.

## 9 Репозиторий

https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab3
