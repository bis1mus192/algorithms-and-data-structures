# Лабораторная работа №2

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 2

Анализ сложности алгоритмов  
Шаблоны классов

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

Научиться обосновывать временную и пространственную сложность алгоритмов, применять шаблоны C++ для разных типов данных и проверять теоретические оценки экспериментом. В работе реализованы поиск минимума и накопитель с постоянным временем получения суммы и среднего.

## 2 Теоретические сведения

О-нотация задаёт асимптотическую верхнюю границу роста: f(n) = O(g(n)), если существуют c &gt; 0 и n₀, для которых 0 ≤ f(n) ≤ c·g(n) при n ≥ n₀. Она позволяет сравнивать алгоритмы независимо от конкретной машины, но не определяет время в секундах. Обозначение Θ описывает точный порядок роста. Лучший, средний и худший случаи необходимо различать.

Типичные классы: O(1) - доступ к массиву по индексу; O(log n) - бинарный поиск в отсортированном массиве; O(n) - последовательный поиск минимума; O(n log n) - сортировка слиянием; O(n²) - полный перебор пар. Для арифметики фиксированной разрядности одна операция считается O(1). Для строк стоимость сравнения зависит и от их длины.

Шаблон функции описывает семейство функций: template&lt;class T&gt; T findMin(const T arr[], int n). Шаблон класса аналогично задаёт семейство типов: template&lt;class T&gt; class Accumulator. При использовании Accumulator&lt;int&gt; компилятор создаёт специализацию для int. Тип должен поддерживать операции, используемые в шаблоне. В данной работе накопитель предназначен для арифметических типов, кроме bool.

Амортизированная оценка усредняет стоимость по последовательности операций без вероятностного предположения о данных. Добавление в vector стоит O(1) амортизированно, хотя отдельное перераспределение памяти требует O(n). Накопитель хранит только сумму и число элементов, поэтому расширение ему не требуется.

## 3 Постановка задачи

Вариант 8, средний уровень. Реализовать базовую шаблонную функцию findMin, возвращающую минимальный элемент массива, и шаблонный класс Accumulator&lt;T&gt; с операциями add, getSum, getCount, getAverage. Продемонстрировать разные типы данных, оценить каждую операцию и экспериментально сравнить две реализации. Подготовить результаты и ответы на контрольные вопросы.

В таблице вариантов для Accumulator конкретная пара для сравнения не задана. Выбраны накопитель с готовой суммой и ArrayAccumulator, хранящий все значения в vector и пересчитывающий сумму при запросе. Фрагменты преподавателя не приложены; для базового анализа использованы примеры A-E из методических указаний.

## 4 Анализ фрагментов кода

A. Один цикл i от 0 до n−1: ровно n сложений, время Θ(n), дополнительная память O(1).

B. Два вложенных цикла по n итераций: n² сравнений arr[i] == arr[j], время Θ(n²), дополнительная память O(1).

C. i принимает значения 1, 2, 4, ... при i &lt; n. Для n &gt; 1 выполняется ⌈log₂ n⌉ итераций: время Θ(log n), память O(1).

D. Внешний цикл выполняется n раз; внутренний j=n, n/2, ... ,1 выполняется ⌊log₂ n⌋+1 раз при n ≥ 1. Итого n(⌊log₂ n⌋+1), время Θ(n log n), память O(1).

E. Для i = 0 и условия i² &lt; n при n &gt; 0 имеется ⌈√n⌉ итераций: время Θ(√n), память O(1).

Оценки предполагают отсутствие переполнения. В исходных учебных фрагментах удвоение i, произведение i*i и счётчики int могут переполниться на больших входах. Для реальной реализации нужны достаточный диапазон типа и безопасные условия остановки; это не меняет математического порядка роста.

## 5 Устройство программы и сложность

findMin начинает с первого элемента и выполняет n−1 сравнений. При n ≤ 0 или nullptr выбрасывается invalid_argument. Для int и double сложность Θ(n); для строк длины до L верхняя граница O(nL). Минимум показан для int, double и std::string.

Accumulator хранит сумму типа T и счётчик size_t. add сначала проверяет переполнение, затем изменяет состояние. getAverage возвращает long double, поэтому целочисленные данные не приводят к целочисленному делению. Среднее пустого набора не определено: выбрасывается domain_error. Не конечные вещественные значения отклоняются. Вещественные суммы подвержены округлению; long double не гарантирует точности для любых больших целых.

| Операция | Accumulator | ArrayAccumulator |
| --- | --- | --- |
| Конструктор | O(1) | O(1) |
| add | O(1) | O(1) аморт.; O(n) худшее |
| getSum | O(1) | Θ(n) |
| getCount | O(1) | O(1) |
| getAverage | O(1) | Θ(n) |
| Память объекта с данными | O(1) | O(n) |
| n раз add + getAverage | Θ(n) | Θ(n²) |

Оценки относятся к арифметическим типам фиксированной разрядности. Для ArrayAccumulator предел суммы проверяется при getSum, для Accumulator - при add; в эксперименте используются безопасные значения, поэтому обе реализации получают одинаковые результаты. Копирование Accumulator имеет O(1), копирование ArrayAccumulator - O(n).

## 6 Методика экспериментального сравнения

Платформа: Windows x64, компилятор Zig 0.13.0 (C++ frontend), стандарт C++17, оптимизация -O2. Таймер std::chrono::steady_clock, длительность в микросекундах с дробной частью. Подготовка файлов и консольный вывод не входят в замер; создание объекта и выделение памяти входят. Уничтожение объекта выполняется после конечной отметки времени.

На каждом шаге добавляется значение ((i + 7) % 17) − 8 и сразу запрашивается среднее. Сначала выполняется прогрев. Для n = 1000, 2000, 4000, 8000, 16000 сделано по семь запусков; показана медиана. Порядок реализации чередуется. Чтение volatile-входа и запись результата в volatile-переменную мешают удалению полезной работы оптимизатором.

Это сценарий последовательных запросов среднего, а не сравнение одного финального запроса. В нём накопитель выполняет n постоянных операций, а массив обрабатывает 1+2+...+n = n(n+1)/2 элементов. Если среднее требуется только один раз после заполнения, обе реализации выполняют Θ(n) работы, но массив занимает O(n) памяти. Результаты зависят от оборудования, фоновой нагрузки, компилятора и накладных расходов volatile.

## 7 Результаты выполнения и проверки

| n | Готовая сумма мкс | Пересчёт мкс | Отношение времён |
| --- | --- | --- | --- |
| 1000 | 8.800 | 587.300 | 66.74 |
| 2000 | 10.300 | 1680.500 | 163.16 |
| 4000 | 20.300 | 7332.800 | 361.22 |
| 8000 | 41.500 | 32249.200 | 777.09 |
| 16000 | 82.700 | 115115.000 | 1391.96 |

Все встроенные проверки завершились сообщением Tests: PASS. Проверены минимумы разных типов, массив из одного элемента, пустой массив и nullptr; пустой накопитель, отрицательные числа, дробное среднее, int и double; переполнение знакового и беззнакового типов; бесконечность; совпадение результатов двух реализаций на 1000 значениях. Неуспешный add не увеличивает счётчик.

![Результат работы 1](screenshots/results.png)

Рисунок 1 - фактический вывод программы в окне браузера

При увеличении n в 16 раз время накопителя изменилось в 9.40 раза, время пересчёта - в 196.01 раза. Теоретические множители для линейного и квадратичного роста равны 16 и 256. Конечные измерения могут отклоняться от них и сами по себе не доказывают асимптотику. Обоснование Θ(n) и Θ(n²) получено подсчётом операций.

## 8 Листинг программы с комментариями

```cpp
// Laboratory 2, variant 8, C++17.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>
 
// O(n) comparisons, O(1) additional storage. Nonempty array required.
template<class T> T findMin(const T arr[], int n) {
    if (!arr || n <= 0) throw std::invalid_argument("empty array");
    T result = arr[0];
    for (int i = 1; i < n; ++i)
        if (arr[i] < result) result = arr[i];
    return result;
}
 
// Both implementations use the same checked arithmetic.
template<class T> T checkedAdd(T a, T b) {
    static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>);
    if constexpr (std::is_integral_v<T>) {
        if constexpr (std::is_signed_v<T>) {
            if ((b > 0 && a > std::numeric_limits<T>::max() - b) ||
                (b < 0 && a < std::numeric_limits<T>::lowest() - b))
                throw std::overflow_error("sum overflow");
        } else if (a > std::numeric_limits<T>::max() - b)
            throw std::overflow_error("sum overflow");
    } else if (!std::isfinite(a) || !std::isfinite(b)) {
        throw std::invalid_argument("non-finite value");
    }
    T result = a + b;
    if constexpr (std::is_floating_point_v<T>)
        if (!std::isfinite(result)) throw std::overflow_error("sum overflow");
    return result;
}
 
// Incremental sum: each operation and storage are O(1).
template<class T> class Accumulator {
    T sum_{};
    std::size_t count_ = 0;
public:
    void add(T value) {
        if (count_ == std::numeric_limits<std::size_t>::max())
            throw std::overflow_error("count overflow");
        T next = checkedAdd(sum_, value); // Commit only after validation.
        sum_ = next;
        ++count_;
    }
    T getSum() const { return sum_; }
    std::size_t getCount() const { return count_; }
    long double getAverage() const {
        if (!count_) throw std::domain_error("empty accumulator");
        return static_cast<long double>(sum_) / count_;
    }
};
 
// Reference implementation: stores all values, recomputes sum on request.
template<class T> class ArrayAccumulator {
    std::vector<T> data_;
public:
    void add(T value) { data_.push_back(value); }
    T getSum() const {
        T sum{};
        for (T value : data_) sum = checkedAdd(sum, value);
        return sum;
    }
    std::size_t getCount() const { return data_.size(); }
    long double getAverage() const {
        if (data_.empty()) throw std::domain_error("empty accumulator");
        return static_cast<long double>(getSum()) / data_.size();
    }
};
 
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
template<class Exception, class F> void expectThrow(F f) {
    bool caught = false;
    try { f(); } catch (const Exception&) { caught = true; }
    require(caught, "expected exception missing");
}
void tests() {
    int a[]{5, -2, 7, -2};
    double b[]{3.5, -1.25, 8.0};
    std::string c[]{"pear", "apple", "orange"};
    require(findMin(a, 4) == -2, "int minimum");
    require(findMin(b, 3) == -1.25, "double minimum");
    require(findMin(c, 3) == "apple", "string minimum");
    require(findMin(a, 1) == 5, "one element");
    expectThrow<std::invalid_argument>([&]{ findMin(a, 0); });
    expectThrow<std::invalid_argument>([]{ findMin<int>(nullptr, 2); });
    Accumulator<int> x;
    require(x.getCount() == 0 && x.getSum() == 0, "initial state");
    expectThrow<std::domain_error>([&]{ x.getAverage(); });
    for (int v : {1, 2, -1}) x.add(v);
    require(x.getCount() == 3 && x.getSum() == 2, "integer sum");
    require(std::fabs(x.getAverage() - 2.0L/3) < 1e-12L, "fractional mean");
    Accumulator<double> y;
    for (double v : {1.5, 2.5, -0.5}) y.add(v);
    require(y.getSum() == 3.5 && y.getCount() == 3, "double sum");
    Accumulator<int> z;
    z.add(std::numeric_limits<int>::max());
    expectThrow<std::overflow_error>([&]{ z.add(1); });
    require(z.getCount() == 1, "overflow preserves state");
    Accumulator<unsigned> u;
    u.add(std::numeric_limits<unsigned>::max());
    expectThrow<std::overflow_error>([&]{ u.add(1); });
    expectThrow<std::invalid_argument>([&]{ y.add(std::numeric_limits<double>::infinity()); });
    ArrayAccumulator<int> reference;
    expectThrow<std::domain_error>([&]{ reference.getAverage(); });
    Accumulator<int> fast;
    for (int i = 0; i < 1000; ++i) { fast.add(i % 17 - 8); reference.add(i % 17 - 8); }
    require(fast.getSum() == reference.getSum(), "implementations differ");
    require(fast.getAverage() == reference.getAverage(), "means differ");
    std::cout << "Tests: PASS\nfindMin<int> = " << findMin(a,4)
              << "\nfindMin<double> = " << findMin(b,3)
              << "\nfindMin<string> = " << findMin(c,3)
              << "\nAccumulator<int>: sum=" << x.getSum() << ", count=" << x.getCount()
              << ", average=" << static_cast<double>(x.getAverage())
              << "\nAccumulator<double>: sum=" << y.getSum() << ", count=" << y.getCount()
              << ", average=" << static_cast<double>(y.getAverage()) << '\n';
}
 
// Volatile input/output prevents removing the measured work.
volatile long double sink = 0;
volatile int inputSeed = 7;
template<class A> double sample(std::size_t n) {
    using Clock = std::chrono::steady_clock;
    auto start = Clock::now();
    A a;
    for (std::size_t i = 0; i < n; ++i) {
        a.add(static_cast<long long>((i + inputSeed) % 17) - 8);
        sink = a.getAverage(); // Identical online workload in both versions.
    }
    auto end = Clock::now();
    sink = a.getSum();
    return std::chrono::duration<double, std::micro>(end-start).count();
}
void benchmark() {
    std::ofstream csv("benchmark.csv");
    csv << "n,incremental_us,array_us,ratio\n";
    std::cout << "\nOnline workload: add + getAverage after each element\n"
              << "Median of 7 runs, microseconds; allocation included\n"
              << "n\tincremental_us\tarray_us\tratio\n";
    sample<Accumulator<long long>>(100);
    sample<ArrayAccumulator<long long>>(100);
    for (std::size_t n : {1000, 2000, 4000, 8000, 16000}) {
        std::vector<double> fast, slow;
        for (int r = 0; r < 7; ++r) {
            // Alternate ordering to reduce systematic order bias.
            if (r % 2) { slow.push_back(sample<ArrayAccumulator<long long>>(n));
                         fast.push_back(sample<Accumulator<long long>>(n)); }
            else { fast.push_back(sample<Accumulator<long long>>(n));
                   slow.push_back(sample<ArrayAccumulator<long long>>(n)); }
        }
        std::sort(fast.begin(), fast.end()); std::sort(slow.begin(), slow.end());
        double f = fast[3], s = slow[3];
        std::cout << n << '\t' << std::fixed << std::setprecision(3)
                  << f << '\t' << s << '\t' << s/f << '\n';
        csv << n << ',' << std::fixed << std::setprecision(6)
            << f << ',' << s << ',' << s/f << '\n';
    }
}
int main() {
    try { tests(); benchmark(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
 
```

## 9 Ответы на контрольные вопросы

### 1 Что такое О нотация и зачем она нужна

О-нотация описывает верхнюю асимптотическую границу роста затрат с увеличением входа. Например, 5n+3 = O(n). Она позволяет сравнивать масштабируемость алгоритмов без привязки к частоте процессора. Следует указывать, оцениваются время или память и какой случай рассматривается; O не всегда является точной оценкой.

### 2 Сложность доступа к элементу массива по индексу

В модели памяти с произвольным доступом это O(1). Адрес вычисляется как начало массива плюс индекс, умноженный на размер элемента; число вычислений не зависит от длины массива. Индекс должен быть допустимым; обычный operator[] C++ не обязан проверять границы.

### 3 Сложность бинарного поиска

Худший случай O(log n), поскольку после каждого сравнения область поиска уменьшается примерно вдвое. После k шагов остаётся порядка n/2^k элементов. Массив должен быть отсортирован, а доступ к середине - постоянным. Лучший случай O(1), если значение сразу найдено в середине.

### 4 Что означает O n log n

Рост затрат ограничен произведением n на логарифм n с точностью до постоянного множителя. Пример - сортировка слиянием: на каждом из O(log n) уровней обрабатывается Θ(n) элементов. Дополнительная память обычной реализации для массива составляет O(n). Быстрая сортировка имеет такой порядок в среднем, но худший случай O(n²).

### 5 Амортизированный анализ

Оценивается общая стоимость последовательности операций, делённая на их количество. В динамическом массиве с геометрическим расширением отдельное добавление может копировать n элементов, но сумма копирований за m добавлений составляет O(m). Поэтому push_back имеет O(1) амортизированно. Это не то же самое, что среднее по случайным входам.

### 6 Два вложенных цикла по n итераций

Если тело каждого внутреннего шага имеет O(1), выполняется n·n шагов, время Θ(n²). Память при наличии только счётчиков O(1). Ранний выход или иной диапазон внутреннего цикла может изменить результат; сама вложенность без анализа границ недостаточна.

### 7 Рекурсивное вычисление Фибоначчи

Наивная рекурсия F(n)=F(n−1)+F(n−2) повторяет вычисления. Число вызовов имеет порядок Θ(φ^n), где φ примерно 1.618; O(2^n) - допустимая более грубая верхняя оценка. Глубина стека O(n). Мемоизация снижает время до O(n) при O(n) памяти, а итерация - до O(n) времени и O(1) дополнительной памяти для фиксированной разрядности.

### 8 Шаблоны функций и их использование

Шаблон описывает функцию через параметры типов: template&lt;class T&gt; T minimum(T a, T b) { return b &lt; a ? b : a; }. Вызов minimum(2, 5) выводит T=int; minimum&lt;double&gt;(2, 5) задаёт тип явно. Для использованного типа должны существовать нужные операции. Определение шаблона обычно доступно в заголовке.

### 9 Шаблоны классов и их использование

Шаблон класса задаёт обобщённый тип: template&lt;class T&gt; class Box { T value; public: explicit Box(T x) : value(x) {} T get() const { return value; } };. Box&lt;int&gt; b(3) создаёт объект специализации для int. Box&lt;int&gt; и Box&lt;double&gt; являются различными типами.

### 10 Преимущества перед перегрузкой

Одна реализация общего алгоритма заменяет повторяющиеся функции для int, double и других подходящих типов. Это уменьшает дублирование и облегчает согласованное исправление ошибок. Перегрузки полезны, если разные типы требуют различной логики; шаблоны также могут увеличить время компиляции и размер двоичного файла.

### 11 Как указать параметр тип

Используют typename или class: template&lt;typename T&gt; и template&lt;class T&gt; эквивалентны для параметра типа. Нетиповой параметр объявляют иначе, например template&lt;class T, std::size_t N&gt;. В зависимом имени typename может дополнительно указывать, что имя обозначает тип, например typename T::value_type.

### 12 Несколько параметров типов

Да: template&lt;class First, class Second&gt; class Pair { First first; Second second; };. Pair&lt;int, double&gt; хранит компоненты разных типов. Параметры шаблона могут иметь значения по умолчанию и сочетаться с нетиповыми параметрами; конкретные ограничения определяются реализацией шаблона.

### 13 Как измерить время выполнения

Нужно определить одинаковую задачу и вход, выполнить прогрев, получить время до и после серии операций через steady_clock и вычислить разность. Подготовку и вывод следует исключить, если они не относятся к измеряемой задаче. Требуются оптимизированная сборка, использование результата, несколько повторов и описание единиц, компилятора и размеров данных.

### 14 Почему нужны многократные операции

Одиночная короткая операция может выполняться быстрее разрешения таймера; на результат влияют планировщик, кэш и фоновые процессы. Повторения повышают длительность полезной работы, а несколько независимых серий позволяют оценить разброс. Медиана уменьшает влияние выбросов, но систематические ошибки методики сама не исправляет.

### 15 Сложность или константа

Для больших n алгоритм с меньшим порядком роста обычно выигрывает; для малых n существенны постоянные множители, кэш и стоимость выделения памяти. Выбор зависит от реальных размеров и требований. Сначала следует оценить асимптотику, затем измерить подходящие реализации на характерных данных; одного класса O недостаточно для точного прогноза времени.

## 10 Выводы

Реализованы шаблонная функция поиска минимума и класс Accumulator. Для фиксированных числовых типов все операции накопителя имеют O(1), а память не зависит от числа добавлений. На последовательности запросов среднего пересчёт по массиву требует Θ(n²), готовая сумма - Θ(n). Эксперимент демонстрирует практическое влияние выбранного способа хранения результата. Отработаны шаблоны, исключения, безопасное обновление состояния и воспроизводимое измерение производительности.

## 11 Репозиторий и материалы

Код: https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab2

Исходные материалы: методические указания «Лабораторная работа № 2. Анализ сложности алгоритмов. Шаблоны классов», 18 страниц. Номер варианта и уровень подтверждены студентом; реквизиты титульного листа перенесены из отчёта ЛР1.
