// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "algorithms.hpp"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>

using namespace lab6;
using Clock = std::chrono::steady_clock;
volatile U64 sink = 0;
// Выводим элементы контейнера в порядке обхода.
template<class T> void print(const std::vector<T>& a, const char* sep = " ") {
    if (a.empty()) { std::cout << "{}"; return; }
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (i) std::cout << sep;
        std::cout << a[i];
    }
}
// Печатаем ключи и исходные идентификаторы для наблюдения устойчивости.
void printRecords(const std::vector<Record>& a) {
    for (const auto& x : a) std::cout << '(' << x.key << ',' << char('A'+x.id) << ") ";
    std::cout << '\n';
}
using Sort = Stats (*)(std::vector<int>&, std::less<int>);
const Sort sorts[] = {bubbleSort<int>, insertionSort<int>, selectionSort<int>,
                      stableSelectionSort<int>};
const char* names[] = {"bubble", "insertion", "selection", "stable_selection"};
// Измеряем сортировки на нескольких типах входных массивов.
void benchmarkSorts(const std::string& directory) {
    std::ofstream csv;
    if (!directory.empty()) {
        csv.open(directory + "/benchmark.csv");
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (!csv) throw std::runtime_error("Cannot open benchmark.csv");
        csv << "dataset,n,algorithm,median_us,comparisons,moves\n";
    }
    std::cout << "\nSORT BENCHMARK: n=1500, seed=806, median of 7 runs\n";
    std::cout << "Copy and verification excluded; counters included.\n";
    std::cout << "dataset    algorithm          us      comparisons  moves\n";
    std::mt19937 rng(806);
    for (const std::string type : {"random", "sorted", "reverse", "nearly"}) {
        std::vector<int> input(1500);
        for (int& x : input) x = static_cast<int>(rng()%10001)-5000;
        if (type != "random") std::sort(input.begin(), input.end());
        if (type == "reverse") std::reverse(input.begin(), input.end());
        if (type == "nearly")
            for (int i = 0; i < 15; ++i)
                std::swap(input[rng()%input.size()], input[rng()%input.size()]);
        auto expected = input; std::sort(expected.begin(), expected.end());
        for (int k = 0; k < 4; ++k) {
            std::vector<double> times; Stats stats;
            for (int run = 0; run < 8; ++run) { // Первый запуск - прогрев.
                auto a = input;
                auto start = Clock::now(); stats = sorts[k](a, std::less<int>{});
                auto stop = Clock::now();
                // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
                if (a != expected) throw std::logic_error("Sort benchmark failed");
                sink ^= static_cast<U64>(a.front());
                if (run) times.push_back(
                    std::chrono::duration<double, std::micro>(stop-start).count());
            }
            std::sort(times.begin(), times.end()); double median = times[3];
            std::cout << std::left << std::setw(11) << type << std::setw(19) << names[k]
                      << std::right << std::setw(9) << median << std::setw(13)
                      << stats.comparisons << std::setw(10) << stats.moves << '\n';
            if (csv.is_open())
                csv << type << ",1500," << names[k] << ',' << median << ','
                    << stats.comparisons << ',' << stats.moves << '\n';
        }
    }
    if (csv.is_open()) {
        csv.flush();
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (!csv) throw std::runtime_error("Cannot write benchmark.csv");
    }
}
// Повторяем вычисление сериями и оцениваем медианное время одного вызова.
template<class F> double perCallNs(F f, int repeats) {
    std::vector<double> samples;
    for (int run = 0; run < 8; ++run) {
        auto start = Clock::now();
        for (int i = 0; i < repeats; ++i) sink ^= f();
        auto stop = Clock::now();
        if (run) samples.push_back(
            std::chrono::duration<double, std::nano>(stop-start).count()/repeats);
    }
    std::sort(samples.begin(), samples.end()); return samples[3];
}
// Сравниваем время рекурсивных и итеративных вычислений.
void benchmarkRecursion(const std::string& directory) {
    std::ofstream csv;
    if (!directory.empty()) {
        csv.open(directory + "/recursion_benchmark.csv");
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (!csv) throw std::runtime_error("Cannot open recursion_benchmark.csv");
        csv << "task,recursive_ns,iterative_ns\n";
    }
    volatile int n = 20, cn = 30, ck = 15;
    // Повторяем вычисление сериями и оцениваем медианное время одного вызова.
    double fr = perCallNs([&] { return factorialRecursive(n); }, 100000);
    // Повторяем вычисление сериями и оцениваем медианное время одного вызова.
    double fi = perCallNs([&] { return factorialIterative(n); }, 100000);
    // Повторяем вычисление сериями и оцениваем медианное время одного вызова.
    double cr = perCallNs([&] { return chooseRecursive(cn, ck); }, 1000);
    // Повторяем вычисление сериями и оцениваем медианное время одного вызова.
    double ci = perCallNs([&] { return chooseIterative(cn, ck); }, 1000);
    std::cout << "\nRECURSION VS ITERATION (median ns/call, 7 batches)\n";
    std::cout << "factorial(20): recursive=" << fr << ", iterative=" << fi << '\n';
    std::cout << "C(30,15): memo recursive=" << cr << ", iterative=" << ci << '\n';
    if (csv.is_open()) {
        csv << "factorial(20)," << fr << ',' << fi << '\n';
        csv << "choose(30;15)," << cr << ',' << ci << '\n';
        csv.flush();
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (!csv) throw std::runtime_error("Cannot write recursion_benchmark.csv");
    }
}
// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main(int argc, char** argv) {
    // Исключения из операций передаются соответствующему обработчику.
    try {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (argc > 2) throw std::invalid_argument("Usage: lab6 [csv_directory]");
        const std::string dir = argc > 1 ? argv[1] : "";
        runTests();
        std::cout << "Lab 6 / Variant 8\n";
        std::cout << "0! = " << factorialRecursive(0) << "; 5! = " << factorialRecursive(5)
                  << "; 20! = " << factorialRecursive(20) << '\n';
        std::cout << "C(5,2) = " << chooseRecursive(5,2)
                  << "; C(67,33) = " << chooseRecursive(67,33) << '\n';
        std::size_t count = 0;
        std::cout << "Partitions of 5 (positive, nondecreasing):\n";
        // Проверяем n и запускаем генерацию разбиений с минимальным слагаемым 1.
        partitions(5, [&](const auto& path) {
            print(path," + "); std::cout << '\n'; ++count;
        });
        std::cout << "Partition count: " << count << "\nSubsets of {1,2,3}:\n";
        count = 0;
        // Ограничиваем размер перебора и запускаем построение подмножеств.
        subsets(std::vector<int>{1,2,3}, [&](const auto& path) {
            print(path); std::cout << '\n'; ++count;
        });
        std::cout << "Subset count: " << count << '\n';
        std::vector<Record> original = {{2,0},{2,1},{1,2}};
        auto ordinary = original, stable = original;
        // Выбираем минимум оставшейся части и обмениваем его с текущей позицией.
        selectionSort(ordinary, ByKey{}); stableSelectionSort(stable, ByKey{});
        std::cout << "Original:         "; printRecords(original);
        std::cout << "Selection:        "; printRecords(ordinary);
        std::cout << "Stable selection: "; printRecords(stable);
        std::cout << "Tests: PASS (1093 arrays; recursion; limits; stability)\n";
        std::cout << std::fixed << std::setprecision(2);
        benchmarkSorts(dir); benchmarkRecursion(dir);
        std::cout << "All checks: PASS\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
