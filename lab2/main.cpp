// Лабораторная работа №2, вариант 8, стандарт C++17.
// Библиотеки для измерения времени, вычислений, файлового вывода и шаблонных контейнеров.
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

// Поиск минимума: время O(n), дополнительная память O(1). Массив должен быть непустым.
template<class T> T findMin(const T arr[], int n) {
    // Указатель должен быть действительным, а число доступных элементов — положительным.
    if (!arr || n <= 0) throw std::invalid_argument("empty array");
    // Первый элемент становится начальным минимумом, остальные сравниваются с ним.
    T result = arr[0];
    for (int i = 1; i < n; ++i)
        if (arr[i] < result) result = arr[i];
    // После обхода result содержит наименьшее значение во всём массиве.
    return result;
}

// Обе реализации используют сложение с одинаковой проверкой переполнения.
template<class T> T checkedAdd(T a, T b) {
    // На этапе компиляции допускаем только арифметические типы, исключая bool.
    static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>);
    // if constexpr оставляет только ветвь, подходящую для выбранного типа T.
    if constexpr (std::is_integral_v<T>) {
        if constexpr (std::is_signed_v<T>) {
            // Проверяем верхнюю и нижнюю границы до сложения знаковых чисел.
            if ((b > 0 && a > std::numeric_limits<T>::max() - b) ||
                (b < 0 && a < std::numeric_limits<T>::lowest() - b))
                throw std::overflow_error("sum overflow");
        } else if (a > std::numeric_limits<T>::max() - b)
            // Для беззнакового типа достаточно проверки верхней границы.
            throw std::overflow_error("sum overflow");
    } else if (!std::isfinite(a) || !std::isfinite(b)) {
        // Вещественные аргументы не должны содержать бесконечность или NaN.
        throw std::invalid_argument("non-finite value");
    }
    // Целочисленное сложение здесь уже безопасно; вещественный результат проверяем отдельно.
    T result = a + b;
    // Даже конечные вещественные аргументы могут дать бесконечность при сложении.
    if constexpr (std::is_floating_point_v<T>)
        if (!std::isfinite(result)) throw std::overflow_error("sum overflow");
    return result;
}

// Накопитель с готовой суммой: каждая операция и объём памяти имеют сложность O(1).
template<class T> class Accumulator {
    // Вместо всех значений храним только текущую сумму и число добавленных элементов.
    T sum_{};
    std::size_t count_ = 0;
public:
    // Добавление обновляет сумму и счётчик за постоянное время.
    void add(T value) {
        // Счётчик также не должен выходить за диапазон своего типа.
        if (count_ == std::numeric_limits<std::size_t>::max())
            throw std::overflow_error("count overflow");
        T next = checkedAdd(sum_, value); // Изменяем состояние только после успешной проверки.
        sum_ = next;
        ++count_;
    }
    // Готовая сумма возвращается без повторного обхода ранее добавленных чисел.
    T getSum() const { return sum_; }
    // Число элементов уже сохранено в отдельном поле.
    std::size_t getCount() const { return count_; }
    // Для среднего используем вещественное деление, даже если T — целочисленный тип.
    long double getAverage() const {
        // Среднее пустого набора не определено; проверка исключает деление на ноль.
        if (!count_) throw std::domain_error("empty accumulator");
        return static_cast<long double>(sum_) / count_;
    }
};

// Реализация для сравнения: хранит все числа и заново вычисляет сумму при каждом запросе.
template<class T> class ArrayAccumulator {
    // Все добавленные значения сохраняются в динамическом массиве: память O(n).
    std::vector<T> data_;
public:
    // Вставка имеет O(1) амортизированно и O(n) при перераспределении памяти vector.
    void add(T value) { data_.push_back(value); }
    // Каждый запрос суммы заново обходит весь массив и требует O(n) времени.
    T getSum() const {
        T sum{};
        // Проверяем переполнение на каждом шаге тем же способом, что и в Accumulator.
        for (T value : data_) sum = checkedAdd(sum, value);
        return sum;
    }
    // Размер vector доступен за O(1), поскольку контейнер хранит его отдельно.
    std::size_t getCount() const { return data_.size(); }
    // Получение среднего включает пересчёт суммы, поэтому тоже имеет сложность O(n).
    long double getAverage() const {
        // Нельзя вычислять среднее до добавления хотя бы одного значения.
        if (data_.empty()) throw std::domain_error("empty accumulator");
        return static_cast<long double>(getSum()) / data_.size();
    }
};

// Проверка условия теста: при ошибке передаём пояснение в общий обработчик исключений.
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
// Проверяем, что переданное действие выбрасывает исключение ожидаемого типа.
template<class Exception, class F> void expectThrow(F f) {
    bool caught = false;
    // Исключение другого типа не перехватывается и означает неуспешную проверку.
    try { f(); } catch (const Exception&) { caught = true; }
    require(caught, "expected exception missing");
}
// Встроенные тесты проверяют шаблоны, граничные случаи и совпадение двух реализаций.
void tests() {
    // Один алгоритм поиска работает с целыми, вещественными числами и строками.
    int a[]{5, -2, 7, -2};
    double b[]{3.5, -1.25, 8.0};
    std::string c[]{"pear", "apple", "orange"};
    require(findMin(a, 4) == -2, "int minimum");
    require(findMin(b, 3) == -1.25, "double minimum");
    require(findMin(c, 3) == "apple", "string minimum");
    // Проверяем массив из одного элемента и отклонение недопустимых входных данных.
    require(findMin(a, 1) == 5, "one element");
    expectThrow<std::invalid_argument>([&]{ findMin(a, 0); });
    expectThrow<std::invalid_argument>([]{ findMin<int>(nullptr, 2); });
    // Новый накопитель имеет нулевые сумму и счётчик; его среднее ещё не определено.
    Accumulator<int> x;
    require(x.getCount() == 0 && x.getSum() == 0, "initial state");
    expectThrow<std::domain_error>([&]{ x.getAverage(); });
    // Отрицательные числа участвуют в сумме, а среднее сохраняет дробную часть.
    for (int v : {1, 2, -1}) x.add(v);
    require(x.getCount() == 3 && x.getSum() == 2, "integer sum");
    require(std::fabs(x.getAverage() - 2.0L/3) < 1e-12L, "fractional mean");
    // Для специализации double проверяем сложение дробных значений.
    Accumulator<double> y;
    for (double v : {1.5, 2.5, -0.5}) y.add(v);
    require(y.getSum() == 3.5 && y.getCount() == 3, "double sum");
    // Добавление единицы к максимуму int должно завершиться ошибкой без роста счётчика.
    Accumulator<int> z;
    z.add(std::numeric_limits<int>::max());
    expectThrow<std::overflow_error>([&]{ z.add(1); });
    require(z.getCount() == 1, "overflow preserves state");
    // Аналогично проверяем переполнение беззнаковой суммы.
    Accumulator<unsigned> u;
    u.add(std::numeric_limits<unsigned>::max());
    expectThrow<std::overflow_error>([&]{ u.add(1); });
    // Бесконечность отклоняется как недопустимое вещественное значение.
    expectThrow<std::invalid_argument>([&]{ y.add(std::numeric_limits<double>::infinity()); });
    // У массивной реализации пустой набор также не имеет среднего.
    ArrayAccumulator<int> reference;
    expectThrow<std::domain_error>([&]{ reference.getAverage(); });
    // Наполняем обе реализации одинаковой последовательностью и сверяем результаты.
    Accumulator<int> fast;
    for (int i = 0; i < 1000; ++i) { fast.add(i % 17 - 8); reference.add(i % 17 - 8); }
    require(fast.getSum() == reference.getSum(), "implementations differ");
    require(fast.getAverage() == reference.getAverage(), "means differ");
    // После успешных проверок печатаем контрольные значения для отчёта.
    std::cout << "Tests: PASS\nfindMin<int> = " << findMin(a,4)
              << "\nfindMin<double> = " << findMin(b,3)
              << "\nfindMin<string> = " << findMin(c,3)
              << "\nAccumulator<int>: sum=" << x.getSum() << ", count=" << x.getCount()
              << ", average=" << static_cast<double>(x.getAverage())
              << "\nAccumulator<double>: sum=" << y.getSum() << ", count=" << y.getCount()
              << ", average=" << static_cast<double>(y.getAverage()) << '\n';
}

// Чтение и запись volatile-переменных мешают оптимизатору удалить измеряемые вычисления.
volatile long double sink = 0;
volatile int inputSeed = 7;
// Один замер для типа A: n добавлений с запросом среднего после каждого из них.
template<class A> double sample(std::size_t n) {
    using Clock = std::chrono::steady_clock;
    // Начинаем замер до создания накопителя, включая выделение памяти в результат.
    auto start = Clock::now();
    A a;
    // Одинаковая последовательность небольших чисел подходит обеим реализациям.
    for (std::size_t i = 0; i < n; ++i) {
        a.add(static_cast<long long>((i + inputSeed) % 17) - 8);
        sink = a.getAverage(); // В обеих реализациях получаем среднее после каждого добавления.
    }
    // Финальная сумма и уничтожение объекта находятся за пределами измеряемого интервала.
    auto end = Clock::now();
    sink = a.getSum();
    // Преобразуем длительность в микросекунды, сохраняя дробную часть.
    return std::chrono::duration<double, std::micro>(end-start).count();
}
// Сравниваем реализации на нескольких размерах; при необходимости сохраняем таблицу вне папки сдачи.
void benchmark(const std::string& directory) {
    std::ofstream csv;
    // Выгрузка включается только при передаче каталога; без аргумента файлы не создаются.
    if (!directory.empty()) {
        csv.open(directory + "/benchmark.csv");
        // Ошибка открытия прерывает выполнение, чтобы не сообщать об успешной выгрузке.
        if (!csv) throw std::runtime_error("Cannot open benchmark.csv");
        csv << "n,incremental_us,array_us,ratio\n";
    }
    // Заголовок поясняет нагрузку, число повторов и единицы измерения.
    std::cout << "\nOnline workload: add + getAverage after each element\n"
              << "Median of 7 runs, microseconds; allocation included\n"
              << "n\tincremental_us\tarray_us\tratio\n";
    // Короткий прогрев выполняется до основных измерений обеих реализаций.
    sample<Accumulator<long long>>(100);
    sample<ArrayAccumulator<long long>>(100);
    // Последовательное удвоение n позволяет наблюдать линейный и квадратичный рост.
    for (std::size_t n : {1000, 2000, 4000, 8000, 16000}) {
        std::vector<double> fast, slow;
        // Для каждого размера собираем по семь независимых измерений каждой реализации.
        for (int r = 0; r < 7; ++r) {
            // Чередуем порядок запуска, чтобы уменьшить влияние очерёдности измерений.
            if (r % 2) { slow.push_back(sample<ArrayAccumulator<long long>>(n));
                         fast.push_back(sample<Accumulator<long long>>(n)); }
            else { fast.push_back(sample<Accumulator<long long>>(n));
                   slow.push_back(sample<ArrayAccumulator<long long>>(n)); }
        }
        // После сортировки четвёртый элемент из семи является медианой.
        std::sort(fast.begin(), fast.end()); std::sort(slow.begin(), slow.end());
        double f = fast[3], s = slow[3];
        // Выводим медианы и отношение времени пересчёта к времени готовой суммы.
        std::cout << n << '\t' << std::fixed << std::setprecision(3)
                  << f << '\t' << s << '\t' << s/f << '\n';
        // Открытая выгрузка получает ту же строку с большей точностью чисел.
        if (csv.is_open())
            csv << n << ',' << std::fixed << std::setprecision(6)
                << f << ',' << s << ',' << s/f << '\n';
    }
    // Принудительно записываем буфер и проверяем возможную ошибку записи файла.
    if (csv.is_open()) {
        csv.flush();
        if (!csv) throw std::runtime_error("Cannot write benchmark.csv");
    }
}
// Точка входа: сначала проверки корректности, затем экспериментальное сравнение.
int main(int argc, char** argv) {
    try {
        // Допускается только один необязательный аргумент — каталог для CSV.
        if (argc > 2) throw std::invalid_argument("Usage: lab2 [csv_directory]");
        tests(); benchmark(argc > 1 ? argv[1] : "");
    }
    // Ошибки тестов, вычислений и файлового вывода печатаем с кодом завершения 1.
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}

