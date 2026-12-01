// Лабораторная работа №2, вариант 8, стандарт C++17.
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
    if (!arr || n <= 0) throw std::invalid_argument("empty array");
    T result = arr[0];
    for (int i = 1; i < n; ++i)
        if (arr[i] < result) result = arr[i];
    return result;
}

// Обе реализации используют сложение с одинаковой проверкой переполнения.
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

// Накопитель с готовой суммой: каждая операция и объём памяти имеют сложность O(1).
template<class T> class Accumulator {
    T sum_{};
    std::size_t count_ = 0;
public:
    void add(T value) {
        if (count_ == std::numeric_limits<std::size_t>::max())
            throw std::overflow_error("count overflow");
        T next = checkedAdd(sum_, value); // Изменяем состояние только после успешной проверки.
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

// Реализация для сравнения: хранит все числа и заново вычисляет сумму при каждом запросе.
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

// Чтение и запись volatile-переменных мешают оптимизатору удалить измеряемые вычисления.
volatile long double sink = 0;
volatile int inputSeed = 7;
template<class A> double sample(std::size_t n) {
    using Clock = std::chrono::steady_clock;
    auto start = Clock::now();
    A a;
    for (std::size_t i = 0; i < n; ++i) {
        a.add(static_cast<long long>((i + inputSeed) % 17) - 8);
        sink = a.getAverage(); // В обеих реализациях получаем среднее после каждого добавления.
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
            // Чередуем порядок запуска, чтобы уменьшить влияние очерёдности измерений.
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


