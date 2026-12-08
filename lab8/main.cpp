// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "algorithms.hpp"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>

using namespace lab8;
volatile std::uint64_t checksumSink = 0;
template<class Lookup>
// Измеряем серии запросов, исключая прогрев из итоговой медианы.
double measure(const std::vector<int>& queries, Lookup lookup) {
    std::vector<double> times;
    for (int repeat = 0; repeat < 8; ++repeat) {
        std::uint64_t checksum = 0;
        const auto start = std::chrono::steady_clock::now();
        for (int key : queries) checksum += lookup(key);
        const auto stop = std::chrono::steady_clock::now();
        checksumSink = checksum;
        if (repeat) times.push_back(
            std::chrono::duration<double, std::micro>(stop - start).count());
    }
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}
// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main(int argc, char** argv) {
    // Исключения из операций передаются соответствующему обработчику.
    try {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if (argc > 2) throw std::invalid_argument("Usage: lab8 [csv_directory]");
        runTests();
        std::cout << "Lab 8 | Variant 8 | All tests passed\n";
        std::vector<Person> people{{"Anna", 18}, {"Boris", 21},
                                  {"Daniil", 21}, {"Elena", 35}};
        for (int age : {18, 21, 35, 99}) {
            const auto i = binarySearch(people, age);
            const auto r = binarySearchRecursive(people, age);
            std::cout << "Age " << age << ": iterative=" << i
                      << " recursive=" << r;
            if (i >= 0) std::cout << " name=" << people[i].name;
            std::cout << '\n';
        }
        HashTable demo(5);
        for (int key : {10, 20, -5})
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!demo.insert(key, std::to_string(key)))
                throw std::runtime_error("demo insertion failed");
        demo.insert(20, "twenty");
        std::cout << "Key 20 after update: " << *demo.find(20) << '\n';
        demo.remove(20);
        std::cout << "Key 20 after removal: "
                  << (demo.find(20) ? "found" : "not found") << '\n';
        std::ofstream csv;
        if (argc > 1) {
            csv.open(std::filesystem::path(argv[1]) / "benchmark.csv");
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!csv) throw std::runtime_error("cannot open benchmark.csv");
            csv << "n,queries,scenario,algorithm,median_us,load_factor\n";
        }
        std::mt19937 rng(808);
        std::cout << "10000 queries; median of 7 runs; time in us\n";
        std::cout << "N scenario iterative recursive hash load\n";
        for (int n : {1000, 10000, 100000}) {
            std::vector<Person> a;
            HashTable hash(static_cast<std::size_t>(n) * 2 + 1);
            for (int i = 0; i < n; ++i) {
                // Искусственные значения возраста позволяют измерить стоимость поиска при заданном N.
                a.push_back({"Person" + std::to_string(i), i * 2});
                // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
                if (!hash.insert(i * 2, a.back().name))
                    throw std::runtime_error("benchmark insertion failed");
            }
            for (const std::string scenario : {"hit", "miss", "mixed"}) {
                std::vector<int> queries;
                for (int i = 0; i < 10000; ++i) {
                    int key = static_cast<int>(rng() % n) * 2;
                    if (scenario == "miss" || (scenario == "mixed" && i % 2))
                        ++key;
                    queries.push_back(key);
                }
                // Проверяем каждый запрос вне измеряемого участка.
                for (int key : queries) {
                    const bool expected = key % 2 == 0;
                    if ((binarySearch(a, key) >= 0) != expected ||
                        (binarySearchRecursive(a, key) >= 0) != expected ||
                        (hash.find(key) != nullptr) != expected)
                        throw std::runtime_error("benchmark validation failed");
                }
                auto iter = [&](int k) -> std::uint64_t {
                    const auto i = binarySearch(a, k);
                    return i < 0 ? 0 : a[i].name.size();
                };
                auto recur = [&](int k) -> std::uint64_t {
                    const auto i = binarySearchRecursive(a, k);
                    return i < 0 ? 0 : a[i].name.size();
                };
                auto lookup = [&](int k) -> std::uint64_t {
                    const auto* v = hash.find(k); return v ? v->size() : 0;
                };
                const double ti = measure(queries, iter);
                const double tr = measure(queries, recur);
                const double th = measure(queries, lookup);
                const std::string names[]{"iterative", "recursive", "hash"};
                const double values[]{ti, tr, th};
                if (csv.is_open())
                    for (int j = 0; j < 3; ++j)
                        csv << n << ",10000," << scenario << ',' << names[j]
                            << ',' << std::fixed << std::setprecision(3)
                            << values[j] << ',' << hash.loadFactor() << '\n';
                std::cout << n << ' ' << scenario << ' ' << std::fixed
                          << std::setprecision(3) << ti << ' ' << tr << ' '
                          << th << ' ' << hash.loadFactor() << '\n';
            }
        }
        if (csv.is_open()) {
            csv.flush();
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if (!csv) throw std::runtime_error("CSV write failed");
            std::cout << "benchmark.csv saved. ";
        }
        std::cout << "Checksum: " << checksumSink << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
