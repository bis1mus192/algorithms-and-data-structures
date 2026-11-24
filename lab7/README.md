# Лабораторная работа №7

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 7

Быстрая сортировка, сортировка слиянием, пирамидальная сортировка

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать быструю сортировку, сортировку слиянием и пирамидальную сортировку. Для варианта 8 выполнить сортировку слиянием почти упорядоченного массива и строк в лексикографическом порядке. Проверить корректность, сравнить время и оценить расход памяти.

## 2 Теоретическая часть

Быстрая сортировка делит массив относительно опорного элемента. В реализации выбирается медиана первого, среднего и последнего элементов. Трёхчастное разделение выделяет ключи меньше, равные и больше опорного. Рекурсивно обрабатывается меньшая часть, большая обрабатывается циклом. Это ограничивает стек O(log n), но худшее время остаётся O(n²).

Сортировка слиянием делит диапазон пополам, сортирует обе половины и сливает их в общий буфер. При равных ключах первой выбирается запись из левой половины, поэтому алгоритм устойчив. Буфер создаётся один раз; автоматические контейнеры освобождают память при выходе из функции и исключении.

Пирамидальная сортировка строит max-heap снизу вверх за O(n). Корень меняется местами с последним элементом активного диапазона, затем итеративное просеивание восстанавливает кучу. Извлечения дают худшую оценку O(n log n); дополнительная память O(1).

## 3 Постановка задачи

Базовый уровень, вариант 8: сортировка слиянием почти отсортированного массива. Средний уровень, вариант 8: сортировка слиянием строк лексикографически. Для общего сравнения реализованы все три алгоритма, счётчики сравнений и перемещений, замеры на пяти размерах и шести типах данных.

Строки сравниваются стандартным std::less&lt;std::string&gt; с учётом регистра. Пустая строка предшествует непустой; в ASCII заглавная A предшествует строчной a. Это порядок по кодовым единицам, а не локализованная словарная сортировка. Для русского алфавита с языковыми правилами требуется компаратор коллации.

Алгоритмы принимают std::vector и строгий компаратор. Пустой массив допустим. Слияние использует копируемые элементы, обмен и присваивание. В тестах double не содержат NaN. Библиотечные сортировки применены только для подготовки входов, выбора медианы и эталонных проверок.

## 4 Листинг программы

Полный листинг трёх исходных файлов. algorithms.hpp содержит реализации, tests.cpp - проверки, main.cpp - демонстрацию и измерения.

algorithms.hpp

```cpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <vector>
 
namespace lab7 {
struct Stats { std::uint64_t comparisons=0, moves=0; };
template<class T, class Less> struct Engine {
    std::vector<T>& a; Less less; Stats s;
    bool lt(const T& x,const T& y) { ++s.comparisons; return less(x,y); }
    void exchange(std::size_t i,std::size_t j) {
        if(i!=j) { std::swap(a[i],a[j]); s.moves+=3; }
    }
    // Median of first, middle and last; half-open interval [l,r).
    void quick(std::size_t l,std::size_t r) {
        while(r-l>1) {
            auto m=l+(r-l)/2, last=r-1;
            if(lt(a[m],a[l])) exchange(m,l);
            if(lt(a[last],a[l])) exchange(last,l);
            if(lt(a[last],a[m])) exchange(last,m);
            T pivot=a[m]; ++s.moves;
            auto low=l, i=l, high=r;
            // Three-way partition avoids degeneration on equal keys.
            while(i<high) {
                if(lt(a[i],pivot)) exchange(low++,i++);
                else if(lt(pivot,a[i])) exchange(i,--high);
                else ++i;
            }
            // Recurse only into smaller part: O(log n) call stack.
            if(low-l<r-high) { quick(l,low); l=high; }
            else { quick(high,r); r=low; }
        }
    }
    void merge(std::size_t l,std::size_t r,std::vector<T>& b) {
        if(r-l<2) return;
        auto m=l+(r-l)/2; merge(l,m,b); merge(m,r,b);
        auto i=l,j=m,k=l;
        while(i<m && j<r) {
```

algorithms.hpp продолжение

```cpp
            // Choose left on equivalent keys: stable merge.
            b[k++]=lt(a[j],a[i]) ? a[j++] : a[i++]; ++s.moves;
        }
        while(i<m) { b[k++]=a[i++]; ++s.moves; }
        while(j<r) { b[k++]=a[j++]; ++s.moves; }
        for(k=l;k<r;++k) { a[k]=b[k]; ++s.moves; }
    }
    void sift(std::size_t root,std::size_t n) {
        while(root<n/2) {
            auto child=2*root+1;
            if(child+1<n && lt(a[child],a[child+1])) ++child;
            if(!lt(a[root],a[child])) break;
            exchange(root,child); root=child;
        }
    }
    void heap() {
        for(auto i=a.size()/2;i>0;--i) sift(i-1,a.size());
        for(auto n=a.size();n>1;--n) { exchange(0,n-1); sift(0,n-1); }
    }
};
template<class T,class Less=std::less<T>>
Stats quickSort(std::vector<T>& a,Less less={}) {
    Engine<T,Less> e{a,less,{}}; e.quick(0,a.size()); return e.s;
}
template<class T,class Less=std::less<T>>
Stats mergeSort(std::vector<T>& a,Less less={}) {
    Engine<T,Less> e{a,less,{}};
    if(a.size()>1) {
        auto buffer=a; e.s.moves+=a.size(); e.merge(0,a.size(),buffer);
    }
    return e.s;
}
template<class T,class Less=std::less<T>>
Stats heapSort(std::vector<T>& a,Less less={}) {
    Engine<T,Less> e{a,less,{}}; e.heap(); return e.s;
}
void runTests();
} // namespace lab7
```

tests.cpp

```cpp
#include "algorithms.hpp"
#include <climits>
#include <random>
#include <stdexcept>
#include <string>
namespace lab7 {
void require(bool ok) { if(!ok) throw std::logic_error("Test failed"); }
template<class T> void check(const std::vector<T>& input) {
    auto expected=input; std::sort(expected.begin(),expected.end());
    auto a=input; quickSort(a); require(a==expected);
    a=input; mergeSort(a); require(a==expected);
    a=input; heapSort(a); require(a==expected);
    a=input; mergeSort(a,std::greater<T>{});
    std::reverse(expected.begin(),expected.end()); require(a==expected);
}
void runTests() {
    // Exhaust all 1093 arrays of length 0..6 over {-1,0,1}.
    for(int n=0,power=1;n<=6;++n,power*=3)
        for(int code=0;code<power;++code) {
            std::vector<int> a(n); int value=code;
            for(auto& x:a) { x=value%3-1; value/=3; } check(a);
        }
    check<int>({INT_MIN,0,INT_MAX,INT_MIN});
    check<std::string>({"pear","Apple","apple","","apple","z","aa"});
    check<double>({1.5,-2.0,0.0,1.5});
    std::mt19937 rng(807);
    for(int n:{100,1000,10000}) {
        std::vector<int> a(n); for(auto& x:a) x=int(rng()%1001)-500;
        check(a); std::sort(a.begin(),a.end()); check(a);
        std::reverse(a.begin(),a.end()); check(a);
        std::fill(a.begin(),a.end(),7); check(a);
    }
    struct Record { int key,id; };
    std::vector<Record> records;
    for(int i=0;i<1000;++i) records.push_back({int(rng()%7),i});
    mergeSort(records,[](const auto& x,const auto& y){return x.key<y.key;});
    for(std::size_t i=1;i<records.size();++i)
        require(records[i-1].key<records[i].key ||
          (records[i-1].key==records[i].key && records[i-1].id<records[i].id));
}
}
```

main.cpp

```cpp
#include "algorithms.hpp"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
using namespace lab7;
using Clock=std::chrono::steady_clock;
template<class T> void print(const std::vector<T>& a) {
    for(const auto& x:a) std::cout << '[' << x << "] ";
    std::cout << '\n';
}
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
            if(a!=expected) throw std::logic_error("Benchmark failed");
            if(run) times.push_back(
                std::chrono::duration<double,std::micro>(end-start).count());
        }
        std::sort(times.begin(),times.end());
        csv<<type<<','<<input.size()<<','<<names[k]<<','<<times[3]<<','
           <<stats.comparisons<<','<<stats.moves<<'\n';
        std::cout<<std::left<<std::setw(15)<<type<<std::setw(7)<<input.size()
                 <<std::setw(7)<<names[k]<<std::setw(12)<<times[3]
                 <<std::setw(13)<<stats.comparisons<<stats.moves<<'\n';
    }
}
int main(int argc,char** argv) {
    try {
        runTests(); std::cout<<"All checks: PASS\n";
```

main.cpp продолжение

```cpp
        std::vector<int> numbers={64,34,25,12,22,11,90,5};
        std::cout<<"Input: "; print(numbers);
        auto a=numbers; quickSort(a); std::cout<<"Quick: "; print(a);
        a=numbers; mergeSort(a); std::cout<<"Merge: "; print(a);
        a=numbers; heapSort(a); std::cout<<"Heap:  "; print(a);
        std::vector<std::string> words={"pear","Apple","apple","", "banana","apple"};
        std::cout<<"Strings before: "; print(words);
        mergeSort(words); std::cout<<"Strings merged: "; print(words);
        std::string dir=argc>1 ? argv[1] : ".";
        std::ofstream csv(dir+"/benchmark.csv");
        if(!csv) throw std::runtime_error("Cannot open benchmark.csv");
        csv<<"dataset,n,algorithm,median_us,comparisons,moves\n";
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
        if(!csv) throw std::runtime_error("Cannot write benchmark.csv");
        return 0;
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
```

## 5 Результаты работы

Все проверки завершились сообщением All checks: PASS. Числовой массив отсортирован тремя алгоритмами одинаково. Слияние строк дало последовательность: пустая строка, Apple, apple, apple, banana, pear.

![Результат работы 1](screenshots/results.png)

Рисунок 1 - Фактический вывод демонстрации и проверок.

Проверены все 1093 массива длины 0..6 над {-1,0,1}, INT_MIN и INT_MAX, строки с повторами и пустой строкой, double и массивы 100, 1000, 10000 элементов в случайном, прямом, обратном и одинаковом порядке. Результат каждой сортировки сравнивается с эталоном целиком, что проверяет порядок и сохранение элементов. На 1000 записях с метками отдельно проверена устойчивость слияния. Проверки не отключаются NDEBUG.

## 6 Анализ сложности

| Алгоритм | Лучший | Средний | Худший | Память | Устойчив |
| --- | --- | --- | --- | --- | --- |
| Quick | O(n) равные | O(n log n) | O(n²) | O(log n) | Нет |
| Merge | Θ(n log n) | Θ(n log n) | Θ(n log n) | O(n) | Да |
| Heap | O(n) равные | O(n log n) | O(n log n) | O(1) | Нет |

Оценки относятся к n &gt;= 2 и операциям сравнения и записи за O(1). Для слияния T(n) = 2T(n/2) + Θ(n): на каждом уровне сливается суммарно n элементов, уровней Θ(log n). Буфер O(n) доминирует над стеком O(log n). Пропуска уже упорядоченного слияния здесь нет, поэтому лучший случай также Θ(n log n).

В быстрой сортировке трёхчастное разделение обрабатывает одинаковые ключи за O(n). При случайном входе ожидается O(n log n), при систематически неравномерных разделениях возможно O(n²). Медиана трёх не является гарантией худшего времени. Рекурсия только меньшей части гарантирует стек O(log n).

Итеративное просеивание не требует стека. Для одинаковых элементов проверки кучи быстро завершаются, поэтому лучший случай данной реализации Heap Sort линейный. Для произвольных входов худшее время O(n log n). Для строк длины до L стоимость сравнения и копирования может быть O(L), а буфер хранит O(nL) символов. Счётчики учитывают строковые объекты, не байты.

## 7 Методика измерений

Измерения выполнены на Windows x64, Zig 0.13.0 c++ (Clang), C++17, -O2 -Wall -Wextra -Werror -pedantic. Таймер std::chrono::steady_clock. Размеры: 100, 1000, 2000, 5000, 10000. Генератор mt19937, seed 807. Целые значения лежат в [-10000,10000], возможны повторы.

Для каждого размера сформированы случайный, прямой, обратный, почти упорядоченный и одинаковый массивы, а также строки word с 12 случайными строчными латинскими буквами. Почти упорядоченный вход получен n/100 случайными обменами в прямом массиве; позиции могут совпасть. Алгоритмы получают копии одного входа.

Один запуск служит прогревом, затем берётся медиана семи измерений в микросекундах. Копирование исходного входа и проверка результата не входят во время. Выделение и заполнение внутреннего буфера слияния входят. Счётчики включены в замеры: сравнение - вызов компаратора; перемещение - логическая запись элемента, обмен разных позиций равен трём. Копия pivot и начальное заполнение буфера учитываются. Это не число машинных инструкций.

![Результат работы 2](screenshots/benchmark.png)

Рисунок 2 - Фрагмент фактического вывода замеров. Полные 90 строк сохранены в benchmark.csv и output.txt.

## 8 Сравнение производительности

| Данные | Алгоритм | Время мкс | Сравнения | Перемещения |
| --- | --- | --- | --- | --- |
| Случайные | quick | 771.4 | 218285 | 264600 |
| Случайные | merge | 591.9 | 120500 | 277232 |
| Случайные | heap | 858.8 | 235266 | 372435 |
| Прямые | quick | 1159.6 | 1108711 | 1613385 |
| Прямые | merge | 396.2 | 64608 | 277232 |
| Прямые | heap | 527.5 | 244487 | 394047 |
| Почти прямые | quick | 388.7 | 314721 | 390662 |
| Почти прямые | merge | 433.7 | 96255 | 277232 |
| Почти прямые | heap | 545.3 | 244294 | 393672 |
| Обратные | quick | 737.9 | 812416 | 1161027 |
| Обратные | merge | 362.8 | 69879 | 277232 |
| Обратные | heap | 536.4 | 226732 | 350097 |
| Одинаковые | quick | 10 | 20003 | 1 |
| Одинаковые | merge | 331.5 | 64608 | 277232 |
| Одинаковые | heap | 36.8 | 29994 | 29997 |
| Строки | quick | 2855.2 | 220149 | 250079 |
| Строки | merge | 2144.7 | 120441 | 277232 |
| Строки | heap | 2974.9 | 235346 | 372582 |

Случайные: наименьшая медиана в этом запуске у merge - 591.9 мкс.

Прямые: наименьшая медиана в этом запуске у merge - 396.2 мкс.

Почти прямые: наименьшая медиана в этом запуске у quick - 388.7 мкс.

Обратные: наименьшая медиана в этом запуске у merge - 362.8 мкс.

Одинаковые: наименьшая медиана в этом запуске у quick - 10 мкс.

Строки: наименьшая медиана в этом запуске у merge - 2144.7 мкс.

Быстрая сортировка на одинаковых ключах завершает работу после одного трёхчастного разделения. На прямом массиве медиана трёх в сочетании с перестановками внутри разделения всё ещё даёт неравномерные последующие части. Слияние сохраняет предсказуемую оценку и порядок равных записей. Измерения не устанавливают универсального победителя: важны тип данных, распределение ключей, память и конкретная реализация.

## 9 Зависимость времени от размера

![Результат работы 3](screenshots/performance.png)

Рисунок 3 - Графики по фактическим данным benchmark.csv. Различная стоимость работы с целыми и строками отражена отдельными шкалами.

Для базового варианта 8 слияние проверено на почти упорядоченных входах всех пяти размеров. Для среднего варианта 8 выполнена устойчивая лексикографическая сортировка строк. Тесты и замеры используют одну и ту же реализацию mergeSort. На больших строках копирование буфера дороже, чем для целых чисел; время нельзя объяснять одним числом вызовов компаратора.

## 10 Ответы на контрольные вопросы

1 Сложность быстрой сортировки

Для обычного двухчастного варианта лучший и средний случаи O(n log n), худший O(n²). В реализованном трёхчастном варианте одинаковые ключи дают O(n). Стек ограничен O(log n) благодаря рекурсии меньшей части.

2 Худший случай быстрой сортировки

Возникает при последовательных разделениях на крайне неравные части. Например, выбор крайнего pivot в двухчастном алгоритме на прямом массиве даёт n - 1 сравнений, затем n - 2 и так далее.

3 Защита от худшего случая

Случайный pivot или медиана трёх снижают риск. Трёхчастное разделение помогает при повторах. Гарантию O(n log n) даёт интроспективная сортировка с переходом к Heap Sort при слишком большой глубине.

4 Сложность слияния

Обычный вариант делит массив примерно пополам, а каждое слияние линейно. Получаем Θ(n log n) во всех случаях. Оптимизированные варианты могут пропускать уже упорядоченные слияния, но здесь такого пропуска нет.

5 Слияние и быстрая сортировка

Слияние устойчиво и имеет гарантированное O(n log n), подходит для последовательного доступа и внешней сортировки. Недостатки - линейный буфер и дополнительные записи. Quick Sort обычно использует меньше дополнительной памяти.

6 Пирамидальная сортировка

Строится max-heap, затем максимум переносится в конец и восстанавливается куча сокращённого диапазона. Построение O(n), извлечения O(n log n) в худшем случае, память O(1) при итеративном heapify.

7 Устойчивость

Слияние устойчиво, если при равных ключах первым берётся левый элемент. Обычные Quick Sort и Heap Sort неустойчивы: дальние обмены могут изменить исходный порядок равных ключей.

8 Дополнительная память

Слияние массива требует O(n) элементов буфера и O(log n) стека. Наша быстрая сортировка требует O(log n) стека. Пирамидальная с итеративным просеиванием требует O(1). Память самого входа не включена.

9 Почти отсортированные данные

Универсального победителя среди трёх нет. Неадаптивное слияние остаётся O(n log n), крайний pivot может ухудшить Quick Sort до O(n²). Естественное слияние использует готовые серии. Конкретный результат зависит от реализации; замеры приведены в таблице.

10 Зачем строить кучу

Свойство max-heap обеспечивает максимум в корне. После каждого извлечения достаточно восстановить один путь за O(log n), вместо повторного линейного поиска максимума.

11 Разделяй и властвуй

Задача разбивается на меньшие, они решаются, результаты объединяются. Quick Sort сначала разделяет по pivot, затем сортирует части. Merge Sort делит пополам и после рекурсии явно сливает результаты.

12 Итеративная быстрая сортировка

Да, диапазоны можно хранить в явном стеке. Обработка меньшего диапазона сразу и откладывание большего ограничивает размер стека. В нашей версии цикл устраняет рекурсию большей части.

13 Практическая скорость Quick Sort

Она часто выигрывает благодаря локальности и работе на месте, но это не гарантировано. В данной реализации трёхчастное разделение и счётчики добавляют расходы; строковые замеры показывают преимущество слияния в этом запуске.

14 Когда выгоден Heap Sort

Когда нужны гарантированное O(n log n) в худшем случае и постоянная дополнительная память, а устойчивость не требуется. Недостаток - менее локальные обращения к памяти и часто более высокие константы.

15 Встроенные системы

При ограниченной памяти и требовании гарантированного времени целесообразен итеративный Heap Sort: O(1) дополнительной памяти и O(n log n) в худшем случае. Если нужна устойчивость или малые массивы, выбор уточняется под ограничения задачи.

## 11 Выводы

Реализованы и проверены три сортировки. Выполнены базовое и среднее задания варианта 8: слияние почти упорядоченных целых и лексикографическая сортировка строк. Слияние сохраняет порядок равных ключей и гарантирует O(n log n), используя линейный буфер. Трёхчастная быстрая сортировка эффективно обрабатывает повторяющиеся ключи, но не гарантирует худшее O(n log n). Пирамидальная сортировка обходится постоянной дополнительной памятью. Фактические замеры показали зависимость скорости от входных данных и типа элементов.

## 12 Репозиторий и запуск

https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab7

Сборка: g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab7. Запуск: ./lab7 .; в PowerShell: .\lab7.exe . Первый аргумент задаёт существующий каталог CSV. Фактический вывод находится в output.txt, все измерения - в benchmark.csv.
