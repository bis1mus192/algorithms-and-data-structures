// Лабораторная работа №3, вариант 8, стандарт C++17.
// Оставляем assert включённым даже при сборке с NDEBUG, чтобы встроенные тесты выполнялись.
#ifdef NDEBUG
#undef NDEBUG
#endif
// Алгоритмы, проверки, умное владение массивом, исключения и операции перемещения.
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
    // Единственный владелец массива автоматически освобождает весь блок через delete[].
    std::unique_ptr<T[]> data_;
    // size_ — доступные элементы, capacity_ — все выделенные ячейки; size_ <= capacity_.
    int size_ = 0, capacity_ = 0;
    // Проверяем размер до выделения памяти или изменения логического размера.
    static int checked(int n) {
        if (n < 0) throw std::invalid_argument("Negative size");
        return n;
    }
public:
    // Пустой контейнер создаётся без выделения массива; поля имеют нулевые значения.
    Vector() = default;
    // Создаём n элементов с инициализацией значениями по умолчанию, например нулями для int.
    explicit Vector(int n) : data_(new T[checked(n)]{}), size_(n), capacity_(n) {}
    // Делегируем выделение предыдущему конструктору, затем заполняем массив значением value.
    Vector(int n, const T& value) : Vector(n) {
        for (int i=0; i<n; ++i) data_[i]=value;
    }
    // Глубокая копия получает собственный блок памяти только для логических элементов.
    Vector(const Vector& other) : Vector(other.size_) {
        for (int i=0; i<size_; ++i) data_[i]=other.data_[i];
    }
    // Обмен с изначально пустым объектом передаёт ресурс и оставляет источник пустым.
    Vector(Vector&& other) noexcept { swap(other); }
    // Деструктор поля data_ уничтожает все объекты ёмкости и освобождает память.
    ~Vector() = default; // unique_ptr вызывает delete[].
    // Копирование с последующим обменом сначала создаёт независимую копию, затем заменяет прежнее состояние.
    Vector& operator=(const Vector& other) {
        // При самоприсваивании ничего не делаем; ошибка копирования сохраняет исходный объект.
        if (this != &other) { Vector copy(other); swap(copy); }
        return *this;
    }
    // Перемещающее присваивание забирает массив; временный объект освободит старый ресурс.
    Vector& operator=(Vector&& other) noexcept {
        // Проверка адресов также делает перемещение объекта в самого себя безопасным.
        if (this != &other) { Vector moved(std::move(other)); swap(moved); }
        return *this;
    }
    // Обмениваем указатели, размеры и ёмкости за O(1), не копируя элементы массива.
    void swap(Vector& other) noexcept {
        data_.swap(other.data_);
        std::swap(size_,other.size_); std::swap(capacity_,other.capacity_);
    }
    // Число логически доступных элементов хранится отдельно и возвращается за O(1).
    int size() const noexcept { return size_; }
    // Ёмкость показывает, сколько элементов может поместиться без нового выделения памяти.
    int capacity() const noexcept { return capacity_; }
    // Пустота определяется размером, даже если ранее выделенная память сохранена.
    bool empty() const noexcept { return size_ == 0; }
    // Неконстантная перегрузка возвращает ссылку, через которую можно изменить элемент.
    T& operator[](int i) {
        // Отклоняем отрицательный индекс и обращение за пределы логического размера.
        if (i<0 || i>=size_) throw std::out_of_range("Index out of range");
        return data_[i];
    }
    // Константная перегрузка разрешает только чтение элементов контейнера.
    const T& operator[](int i) const {
        // Проверка границ обязательна и для доступа через константную ссылку.
        if (i<0 || i>=size_) throw std::out_of_range("Index out of range");
        return data_[i];
    }
    // При необходимости увеличиваем ёмкость, сохраняя размер и значения элементов.
    void reserve(int n) {
        checked(n);
        // Уже достаточная ёмкость не требует выделения памяти и копирования.
        if (n<=capacity_) return;
        // Временный владелец освободит новый блок, если конструирование или копирование прервётся.
        std::unique_ptr<T[]> fresh(new T[n]{});
        for (int i=0; i<size_; ++i) fresh[i]=data_[i];
        // Только после успешного копирования заменяем блок; fresh освободит прежний массив.
        data_.swap(fresh); capacity_=n;
    }
    // Добавляем один элемент в конец, расширяя заполненный массив геометрически.
    void push_back(const T& value) {
        // Сохраняем значение до перераспределения: допустим v.push_back(v[0]).
        T saved(value);
        // При полном массиве удваиваем ёмкость, предварительно исключив переполнение int.
        if (size_==capacity_) {
            if (capacity_>std::numeric_limits<int>::max()/2)
                throw std::length_error("Capacity overflow");
            reserve(capacity_ ? capacity_*2 : 1);
        }
        // Сначала присваиваем значение; размер увеличиваем только после успешной записи.
        data_[size_]=saved; ++size_;
    }
    // Логически удаляем последний элемент; объект в резервной ячейке пока продолжает жить.
    void pop_back() {
        // Из пустого контейнера удалить элемент нельзя.
        if (empty()) throw std::underflow_error("Empty vector");
        --size_;
    }
    // Очищаем логический диапазон, сохраняя выделенный массив и его ёмкость.
    void clear() noexcept { size_=0; }
    // Меняем размер: при росте новые логические элементы получают значение value.
    void resize(int n, const T& value=T()) {
        checked(n);
        // Уменьшение размера не выделяет память и не уничтожает резервные объекты.
        if (n<=size_) { size_=n; return; }
        // Копия value остаётся действительной, даже если аргумент ссылается на элемент массива.
        T saved(value); reserve(n);
        // Заполняем добавляемую часть; новый размер фиксируем после успешного заполнения.
        for (int i=size_; i<n; ++i) data_[i]=saved;
        size_=n;
    }
    // concat возвращает новый вектор, исходные контейнеры не меняются.
    Vector concat(const Vector& other) const {
        // Проверяем, помещается ли суммарный размер в int, до его вычисления.
        if (other.size_>std::numeric_limits<int>::max()-size_)
            throw std::length_error("Size overflow");
        // Одно выделение вмещает оба диапазона и исключает расширения при добавлении.
        Vector result; result.reserve(size_+other.size_);
        // Сначала копируем элементы текущего вектора, затем — второго, сохраняя порядок.
        for (const auto& x:*this) result.push_back(x);
        for (const auto& x:other) result.push_back(x);
        return result;
    }
    // Изменяемый итератор начала — указатель на первую ячейку массива.
    T* begin() noexcept { return data_.get(); }
    // Конец указывает за последний элемент; для пустого массива избегаем арифметики с nullptr.
    T* end() noexcept { return size_ ? data_.get()+size_ : data_.get(); }
    // Константный итератор начала позволяет обходить контейнер только для чтения.
    const T* begin() const noexcept { return data_.get(); }
    // Константный конец вместе с begin задаёт полуоткрытый диапазон [begin, end).
    const T* end() const noexcept { return size_ ? data_.get()+size_ : data_.get(); }
};

// Печатаем элементы через range-based for, затем размер и выделенную ёмкость.
template<class T> void print(const char* title,const Vector<T>& v) {
    std::cout<<title<<": [ "; for(const auto& x:v) std::cout<<x<<' ';
    std::cout<<"] size="<<v.size()<<" capacity="<<v.capacity()<<'\n';
}
// Вспомогательный тест требует исключение типа E от переданного действия f.
template<class E,class F> void throws(F f) {
    // Другие типы исключений выходят наружу; отсутствие нужного исключения нарушает assert.
    bool caught=false; try { f(); } catch(const E&) { caught=true; }
    assert(caught);
}
// Демонстрируем операции Vector и проверяем обычные, граничные и ошибочные случаи.
int main() {
    // Новый вектор пуст, его итераторы совпадают; добавление создаёт нужную ёмкость.
    Vector<int> a; assert(a.empty() && a.begin()==a.end());
    for(int x:{3,1,2}) a.push_back(x);
    print("a",a);
    // Изменение глубокой копии не должно менять исходный массив.
    Vector<int> b(a); b[0]=9; assert(a[0]==3);
    print("deep copy b",b);
    // Объединение сохраняет порядок элементов обоих векторов.
    auto joined=a.concat(b); print("concat(a,b)",joined);
    assert(joined.size()==6 && joined[3]==9);
    // Проверяем объединение с самим собой и с пустыми контейнерами.
    auto self=a.concat(a); assert(self.size()==6 && a.size()==3);
    Vector<int> empty; assert(a.concat(empty).size()==3);
    assert(empty.concat(a).size()==3 && empty.concat(empty).empty());
    // Копирующее присваивание и присваивание самому себе сохраняют ожидаемые значения.
    Vector<int> assigned; assigned=a; auto* same=&assigned; assigned=*same;
    assert(assigned[0]==3);
    // Конструктор перемещения оставляет источник пустым и пригодным для новых вставок.
    Vector<int> moved(std::move(assigned)); assert(assigned.empty());
    assigned.push_back(42); assert(assigned[0]==42);
    // Перемещающее присваивание также опустошает источник; самоперемещение сохраняет размер.
    Vector<int> target; target=std::move(moved); assert(moved.empty());
    auto* sameTarget=&target; target=std::move(*sameTarget); assert(target.size()==3);
    // Вставка собственного элемента корректна и при перераспределении массива.
    Vector<int> alias; alias.push_back(7); alias.push_back(alias[0]);
    assert(alias[1]==7);
    // Резервируем память, увеличиваем размер с заполнением и удаляем последний элемент.
    a.reserve(20); a.resize(5,8); a.pop_back(); print("resize/pop",a);
    // Через константную ссылку используется перегрузка operator[] для чтения.
    const Vector<int>& ca=a; assert(ca[0]==3);
    // Указатели-итераторы совместимы со стандартной сортировкой непустого диапазона.
    std::sort(a.begin(),a.end()); print("sorted",a);
    // clear обнуляет размер, сохраняя ёмкость для последующих вставок.
    const int cap=a.capacity(); a.clear(); assert(a.empty() && a.capacity()==cap);
    // Специализация для строк показывает работу шаблона с нечисловыми объектами.
    Vector<std::string> words(2,"hello");
    print("strings concat",words.concat(words));
    // Проверяем выход за границы у пустого вектора и отрицательный константный индекс.
    throws<std::out_of_range>([&]{ (void)a[0]; });
    throws<std::out_of_range>([&]{ (void)ca[-1]; });
    // Удаление из пустого массива и отрицательные размеры должны выбрасывать исключения.
    throws<std::underflow_error>([&]{ a.pop_back(); });
    throws<std::invalid_argument>([]{ Vector<int> bad(-1); });
    throws<std::invalid_argument>([&]{ a.resize(-1); });
    throws<std::invalid_argument>([&]{ a.reserve(-1); });
    // Конструктор размера инициализирует элементы int нулями.
    Vector<int> zero(3); assert(zero[2]==0);
    // Сообщение печатается только после успешного выполнения всех предыдущих проверок.
    std::cout<<"Tests: PASS\n";
    // Последовательность ёмкостей на десяти вставках иллюстрирует геометрический рост.
    std::cout<<"Growth: "; Vector<int> growth;
    for(int i=0;i<10;++i) { growth.push_back(i); std::cout<<growth.capacity()<<' '; }
    std::cout<<'\n';
}
