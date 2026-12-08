// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include "algorithms.hpp"
#include <climits>
#include <random>
#include <stdexcept>
#include <string>
namespace lab7 {
// Прерываем проверку с исключением, если условие нарушено.
void require(bool ok) { if(!ok) throw std::logic_error("Test failed"); }
// Проверяем ожидаемый результат; нарушение условия означает ошибку теста.
template<class T> void check(const std::vector<T>& input) {
    auto expected=input; std::sort(expected.begin(),expected.end());
    auto a=input; quickSort(a); require(a==expected);
    a=input; mergeSort(a); require(a==expected);
    a=input; heapSort(a); require(a==expected);
    // Выделяем общий буфер слияния и возвращаем статистику сортировки.
    a=input; mergeSort(a,std::greater<T>{});
    std::reverse(expected.begin(),expected.end()); require(a==expected);
}
// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests() {
    // Перебираем все 1093 массива длины от 0 до 6 с элементами из {-1,0,1}.
    for(int n=0,power=1;n<=6;++n,power*=3)
        // Перебираем набор случаев и сверяем результат каждой проверки.
        for(int code=0;code<power;++code) {
            std::vector<int> a(n); int value=code;
            // Перебираем набор случаев и сверяем результат каждой проверки.
            for(auto& x:a) { x=value%3-1; value/=3; } check(a);
        }
    check<int>({INT_MIN,0,INT_MAX,INT_MIN});
    check<std::string>({"pear","Apple","apple","","apple","z","aa"});
    check<double>({1.5,-2.0,0.0,1.5});
    std::mt19937 rng(807);
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for(int n:{100,1000,10000}) {
        std::vector<int> a(n); for(auto& x:a) x=int(rng()%1001)-500;
        check(a); std::sort(a.begin(),a.end()); check(a);
        std::reverse(a.begin(),a.end()); check(a);
        std::fill(a.begin(),a.end(),7); check(a);
    }
    struct Record { int key,id; };
    std::vector<Record> records;
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for(int i=0;i<1000;++i) records.push_back({int(rng()%7),i});
    // Выделяем общий буфер слияния и возвращаем статистику сортировки.
    mergeSort(records,[](const auto& x,const auto& y){return x.key<y.key;});
    // Перебираем набор случаев и сверяем результат каждой проверки.
    for(std::size_t i=1;i<records.size();++i)
        require(records[i-1].key<records[i].key ||
          (records[i-1].key==records[i].key && records[i-1].id<records[i].id));
}
}
