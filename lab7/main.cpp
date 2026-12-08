// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "algorithms.hpp"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
using namespace lab7;
using Clock=std::chrono::steady_clock;
// Выводим элементы контейнера в порядке обхода.
template<class T> void print(const std::vector<T>& a) {
    for(const auto& x:a) std::cout << '[' << x << "] ";
    std::cout << '\n';
}
// Сравниваем сортировки на одинаковых данных и берём медиану после прогрева.
template<class T> void benchmark(std::vector<T> input,const std::string& type,
                               std::ofstream& csv) {
    using Sort=Stats(*)(std::vector<T>&,std::less<T>);
    const Sort sorts[]={quickSort<T>,mergeSort<T>,heapSort<T>};
    const char* names[]={"quick","merge","heap"};
    auto expected=input; std::sort(expected.begin(),expected.end());
    for(int k=0;k<3;++k) {
        std::vector<double> times; Stats stats;
        for(int run=0;run<8;++run) {
            auto a=input; auto start=Clock::now();
            stats=sorts[k](a,{}); auto end=Clock::now();
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if(a!=expected) throw std::logic_error("Benchmark failed");
            if(run) times.push_back(
                std::chrono::duration<double,std::micro>(end-start).count());
        }
        std::sort(times.begin(),times.end());
        if(csv.is_open())
            csv<<type<<','<<input.size()<<','<<names[k]<<','<<times[3]<<','
               <<stats.comparisons<<','<<stats.moves<<'\n';
        std::cout<<std::left<<std::setw(15)<<type<<std::setw(7)<<input.size()
                 <<std::setw(7)<<names[k]<<std::setw(12)<<times[3]
                 <<std::setw(13)<<stats.comparisons<<stats.moves<<'\n';
    }
}
// Выполняем проверки, демонстрируем операции и выводим результаты работы.
int main(int argc,char** argv) {
    // Исключения из операций передаются соответствующему обработчику.
    try {
        // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
        if(argc>2) throw std::invalid_argument("Usage: lab7 [csv_directory]");
        runTests(); std::cout<<"All checks: PASS\n";
        std::vector<int> numbers={64,34,25,12,22,11,90,5};
        std::cout<<"Input: "; print(numbers);
        auto a=numbers; quickSort(a); std::cout<<"Quick: "; print(a);
        a=numbers; mergeSort(a); std::cout<<"Merge: "; print(a);
        a=numbers; heapSort(a); std::cout<<"Heap:  "; print(a);
        std::vector<std::string> words={"pear","Apple","apple","", "banana","apple"};
        std::cout<<"Strings before: "; print(words);
        mergeSort(words); std::cout<<"Strings merged: "; print(words);
        std::ofstream csv;
        if(argc>1) {
            csv.open(std::string(argv[1])+"/benchmark.csv");
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if(!csv) throw std::runtime_error("Cannot open benchmark.csv");
            csv<<"dataset,n,algorithm,median_us,comparisons,moves\n";
        }
        std::cout<<"\nMedian of 7 runs after warmup, microseconds, seed 807\n"
                 <<"dataset        n      sort   median_us   comparisons moves\n";
        std::mt19937 rng(807);
        for(int n:{100,1000,2000,5000,10000}) {
            std::vector<int> base(n);
            for(auto& x:base) x=int(rng()%20001)-10000;
            benchmark(base,"random",csv);
            std::sort(base.begin(),base.end()); benchmark(base,"sorted",csv);
            auto nearly=base;
            for(int i=0;i<std::max(1,n/100);++i) {
                auto x=rng()%nearly.size(),y=rng()%nearly.size();
                std::swap(nearly[x],nearly[y]);
            }
            benchmark(nearly,"nearly",csv);
            std::reverse(base.begin(),base.end()); benchmark(base,"reverse",csv);
            std::fill(base.begin(),base.end(),8); benchmark(base,"equal",csv);
            std::vector<std::string> strings(n);
            for(auto& s:strings) {
                s="word"; for(int j=0;j<12;++j) s+=char('a'+rng()%26);
            }
            benchmark(strings,"strings",csv);
        }
        if(csv.is_open()) {
            csv.flush();
            // Проверяем недопустимый случай до дальнейших вычислений или изменения состояния.
            if(!csv) throw std::runtime_error("Cannot write benchmark.csv");
        }
        return 0;
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
