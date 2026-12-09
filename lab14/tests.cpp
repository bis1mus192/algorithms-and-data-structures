#include "dp.hpp"
#include <iostream>
#include <random>
#include <set>
#include <string>
using namespace lab14;
void check(bool ok) { if (!ok) throw std::runtime_error("Test failed"); }
// Проверяем подпоследовательность двумя индексами, сохраняя исходный порядок.
template<class T> bool subsequence(const std::vector<T>& sub, const std::vector<T>& seq) {
    std::size_t i=0;
    for (auto v:seq) if (i<sub.size() && v==sub[i]) ++i;
    return i==sub.size();
}
int main() {
    try {
        check(knapsack({{2,3},{3,4},{4,5},{5,8}},10).value==15);
        check(knapsack({},0).value==0);
        check(knapsack({{1,5}},2).value==5); // Предмет нельзя брать повторно.
        check(knapsack({{5,9}},4).selected.empty());
        check(knapsack({{1,0}},0).value==0);
        check(lcs<int>({}, {1}).sequence.empty());
        check(lcs<int>({1,1,1}, {1,1}).sequence.size()==2);
        std::mt19937 rng(1408);
        // Перебор всех наборов предметов даёт точный эталон стоимости рюкзака.
        for (int t=0;t<300;++t) {
            int n=rng()%11, capacity=rng()%21;
            std::vector<Item> items;
            for(int i=0;i<n;++i) items.push_back({1+int(rng()%9),int(rng()%25)});
            int best=0;
            for(int mask=0;mask<(1<<n);++mask) {
                int w=0,v=0;
                for(int i=0;i<n;++i) if(mask&(1<<i)) { w+=items[i].weight; v+=items[i].value; }
                if(w<=capacity) best=std::max(best,v);
            }
            auto r=knapsack(items,capacity);
            // Восстановленный набор должен иметь оптимальную цену и не содержать повторов.
            int w=0,v=0; std::set<int> unique;
            for(int id:r.selected) { check(id>=0 && id<n); unique.insert(id); w+=items[id].weight; v+=items[id].value; }
            check(r.value==best && v==best && w<=capacity && unique.size()==r.selected.size());
            for(int i=0;i<=n;++i) for(int c=0;c<=capacity;++c) check(r.dp[i][c]>=0);
        }
        std::cout << "Knapsack: 300 exhaustive reference comparisons + boundary cases PASS\n";
        // Перебираем подпоследовательности первого массива и проверяем их во втором.
        for(int t=0;t<300;++t) {
            std::vector<int> a(rng()%11), b(rng()%11);
            for(auto& v:a) v=int(rng()%5)-2;
            for(auto& v:b) v=int(rng()%5)-2;
            std::size_t best=0;
            for(int mask=0;mask<(1<<a.size());++mask) {
                std::vector<int> s;
                for(std::size_t i=0;i<a.size();++i) if(mask&(1<<i)) s.push_back(a[i]);
                if(subsequence(s,b)) best=std::max(best,s.size());
            }
            auto r=lcs(a,b);
            check(r.sequence.size()==best && subsequence(r.sequence,a) && subsequence(r.sequence,b));
            check(r.dp.back().back()==int(best));
        }
        std::cout << "LCS: 300 exhaustive reference comparisons + boundary cases PASS\nALL TESTS PASSED\n";
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
