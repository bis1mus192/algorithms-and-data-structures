#pragma once
// Подключаем используемые алгоритмы, контейнеры и средства стандартной библиотеки.
#include <algorithm>
#include <cstdint>
#include <functional>
#include <vector>

namespace lab7 {
struct Stats { std::uint64_t comparisons=0, moves=0; };
template<class T, class Less> struct Engine {
    std::vector<T>& a; Less less; Stats s;
    // Сравниваем ключи и увеличиваем счётчик сравнений.
    bool lt(const T& x,const T& y) { ++s.comparisons; return less(x,y); }
    // Обмениваем разные позиции; учитываем три перемещения на обмен.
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
            // Области [l,low), [low,i), [high,r) содержат меньшие, равные и большие ключи.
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
    // Сортируем половины рекурсивно и устойчиво сливаем их через вспомогательный массив.
    void merge(std::size_t l,std::size_t r,std::vector<T>& b) {
        if(r-l<2) return;
        auto m=l+(r-l)/2; merge(l,m,b); merge(m,r,b);
        auto i=l,j=m,k=l;
        while(i<m && j<r) {
            // Choose left on equivalent keys: stable merge.
            b[k++]=lt(a[j],a[i]) ? a[j++] : a[i++]; ++s.moves;
        }
        while(i<m) { b[k++]=a[i++]; ++s.moves; }
        while(j<r) { b[k++]=a[j++]; ++s.moves; }
        for(k=l;k<r;++k) { a[k]=b[k]; ++s.moves; }
    }
    // Просеиваем корень к большему ребёнку, восстанавливая max-heap.
    void sift(std::size_t root,std::size_t n) {
        while(root<n/2) {
            auto child=2*root+1;
            if(child+1<n && lt(a[child],a[child+1])) ++child;
            if(!lt(a[root],a[child])) break;
            exchange(root,child); root=child;
        }
    }
    // Строим max-heap и последовательно переносим максимумы в конец массива.
    void heap() {
        for(auto i=a.size()/2;i>0;--i) sift(i-1,a.size());
        for(auto n=a.size();n>1;--n) { exchange(0,n-1); sift(0,n-1); }
    }
};
template<class T,class Less=std::less<T>>
// Запускаем быструю сортировку всего массива и возвращаем статистику.
Stats quickSort(std::vector<T>& a,Less less={}) {
    Engine<T,Less> e{a,less,{}}; e.quick(0,a.size()); return e.s;
}
template<class T,class Less=std::less<T>>
// Выделяем общий буфер слияния и возвращаем статистику сортировки.
Stats mergeSort(std::vector<T>& a,Less less={}) {
    Engine<T,Less> e{a,less,{}};
    if(a.size()>1) {
        auto buffer=a; e.s.moves+=a.size(); e.merge(0,a.size(),buffer);
    }
    return e.s;
}
template<class T,class Less=std::less<T>>
// Запускаем пирамидальную сортировку и возвращаем число сравнений и перемещений.
Stats heapSort(std::vector<T>& a,Less less={}) {
    Engine<T,Less> e{a,less,{}}; e.heap(); return e.s;
}
// Проверяем алгоритмы на граничных, фиксированных и случайных входах.
void runTests();
} // namespace lab7
