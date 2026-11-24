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
