#include "mst.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace lab13;
void runTests();
namespace {
// Печатаем выбранные исходные рёбра, стоимость и компоненты остовного леса.
void show(const Graph& g,const Result& r,const std::string& label) {
    std::cout<<label<<" weight="<<r.weight<<" edges="<<r.chosen.size()<<'\n';
    for(int id:r.chosen) { auto e=g.edges[id]; std::cout<<e.u<<" - "<<e.v<<" : "<<e.w<<'\n'; }
    std::cout<<"Components: "<<r.components.size()<<'\n';
    for(auto c:r.components) { for(int u:c) std::cout<<u<<' '; std::cout<<'\n'; }
    if(r.components.size()>1) std::cout<<"No spanning tree: minimum spanning forest shown.\n";
    if(!g.n) std::cout<<"Empty network: no roads required.\n";
}
// Оба алгоритма обрабатывают один граф для прямого сравнения результата.
void report(const Graph& g,int start) {
    std::cout<<"V="<<g.n<<" E="<<g.edges.size()<<" Prim start="<<start<<'\n';
    show(g,prim(g,start),"PRIM"); show(g,kruskal(g),"KRUSKAL");
}
// Читаем ровно заданные поля одной строки, отклоняя лишние данные.
template<class... T> void read(T&... xs) {
    std::string line; if(!std::getline(std::cin,line)) throw std::invalid_argument("Unexpected EOF");
    std::istringstream in(line);
    if(!(in>>...>>xs)) throw std::invalid_argument("Invalid row");
    in>>std::ws; if(!in.eof()) throw std::invalid_argument("Extra fields");
}
// Проверяем размер, число рёбер и начальную вершину до запуска алгоритмов.
void interactive() {
    int n,m; read(n,m); Graph g(n);
    if(m<0 || m>2000000) throw std::invalid_argument("E must be in [0,2000000]");
    for(int i=0;i<m;++i) {int u,v; double w; read(u,v,w); g.add(u,v,w);}
    int start=0; if(n) {read(start); g.check(start);}
    report(g,start);
}
volatile double sink=0;
// Медиана семи серий уменьшает влияние случайных задержек системы.
template<class F> double measure(F f) {
    sink+=f().weight;
    std::vector<double> samples;
    for(int batch=0;batch<7;++batch) {
        auto t=std::chrono::steady_clock::now();
        for(int i=0;i<20;++i) sink+=f().weight;
        samples.push_back(std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t).count()/20);
    }
    std::sort(samples.begin(),samples.end()); return samples[3];
}
// Генерация графа и проверка равенства стоимостей выполняются вне замеров.
void benchmark() {
    std::cout<<"BENCHMARK (microseconds; median of 7 batches x 20 runs)\nV density_parameter E Prim_us Kruskal_us\n";
    for(int n:{50,100,200}) for(int density:{20,60,90}) {
        auto g=randomGraph(n,density,1308+n+density);
        auto p=prim(g,0),k=kruskal(g);
        if(std::abs(p.weight-k.weight)>1e-6) throw std::runtime_error("Benchmark mismatch");
        double pt=measure([&]{return prim(g,0);}); double kt=measure([&]{return kruskal(g);});
        std::cout<<n<<' '<<density<<' '<<g.edges.size()<<' '<<pt<<' '<<kt<<'\n';
    }
}
// Демонстрируем связную сеть, дробные веса и минимальный лес несвязного графа.
void demo() {
    std::cout<<"ROAD NETWORK: A=0 B=1 C=2 D=3 E=4 F=5\n";
    Graph g(6); for(auto e:std::vector<Edge>{{0,1,4},{0,2,3},{1,2,2},{1,3,2},{2,4,3},{3,4,5},{4,5,5}}) g.add(e.u,e.v,e.w);
    report(g,3);
    std::cout<<"\nFRACTIONAL WEIGHTS\n";
    Graph f(4); for(auto e:std::vector<Edge>{{0,1,1.25},{0,2,2.5},{1,2,0.75},{1,3,3.1},{2,3,1.2}}) f.add(e.u,e.v,e.w);
    report(f,2);
    std::cout<<"\nDISCONNECTED NETWORK\n"; Graph x(6); x.add(0,1,1.25);x.add(1,2,-0.5);x.add(3,4,2.75);report(x,4);
}
}
int main(int argc,char** argv) {
    try {
        std::cout<<std::fixed<<std::setprecision(3);
        std::string mode=argc==1 ? "--demo" : argv[1];
        if(argc>2) throw std::invalid_argument("Too many arguments");
        if(mode=="--interactive") interactive();
        else if(mode=="--test") runTests();
        else if(mode=="--benchmark") benchmark();
        else if(mode=="--demo") {runTests();demo();benchmark();}
        else throw std::invalid_argument("Unknown mode");
        return 0;
    } catch(const std::exception& e) {std::cerr<<"Error: "<<e.what()<<'\n';return 1;}
}
