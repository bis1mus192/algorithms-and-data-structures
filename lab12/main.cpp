#include "graph.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
void runTests();
using namespace lab12;
namespace {
std::string value(Weight w) { return w==INF ? "INF" : std::to_string(w); }
void showPath(const std::vector<int>& path) {
    if (path.empty()) std::cout << "unreachable";
    for (std::size_t i=0; i<path.size(); ++i) std::cout << (i ? "->" : "") << path[i];
    std::cout << '\n';
}
// Печатаем все расстояния Флойда, эксцентриситеты и сравнение с Дейкстрой.
void report(const Graph& g, int start) {
    auto f=floydWarshall(g);
    std::cout << "V=" << g.size() << " E=" << g.edgeCount() << " start=" << start << '\n';
    std::cout << "FLOYD MATRIX (INF=unreachable; -INF=negative cycle)\n";
    const auto cell = [&](int u, int v) {
        return f.bad[u][v] ? std::string("-INF") : value(f.dist[u][v]);
    };
    int width = 6;
    for (int u=0; u<g.size(); ++u)
        for (int v=0; v<g.size(); ++v)
            width = std::max(width, static_cast<int>(cell(u,v).size())+1);
    for (int u=0; u<g.size(); ++u) {
        for (int v=0; v<g.size(); ++v)
            std::cout << std::setw(width) << cell(u,v);
        std::cout << '\n';
    }
    std::cout << "Negative cycle: " << std::boolalpha << f.hasNegativeCycle << '\n';
    std::cout << "OUTGOING ECCENTRICITIES\n";
    for (int u=0; u<g.size(); ++u) {
        std::cout << u << ": ";
        try { std::cout << value(f.eccentricity(u)); }
        catch (const std::domain_error&) { std::cout << "undefined"; }
        std::cout << '\n';
    }
    if (!g.size()) return;
    std::cout << "Floyd paths from " << start << '\n';
    for (int v=0; v<g.size(); ++v) {
        std::cout << v << ": ";
        if (f.bad[start][v]) std::cout << "undefined\n";
        else showPath(f.path(start,v));
    }
    try {
        auto d=dijkstra(g,start);
        bool same=d.dist==f.dist[start];
        std::cout << "DIJKSTRA distance/path\n";
        for (int v=0; v<g.size(); ++v) {
            std::cout << v << ": " << value(d.dist[v]) << " | "; showPath(d.path(v));
        }
        std::cout << "Dijkstra vs Floyd: " << (same ? "MATCH" : "MISMATCH") << '\n';
        if (!same) throw std::runtime_error("Distance mismatch");
    } catch (const std::invalid_argument& e) { std::cout << e.what() << '\n'; }
}
volatile Weight checksum=0; // Результат каждого замера используется.
// Время одного запуска усредняем внутри серии, затем берём медиану семи серий.
template<class F> double timing(int repeats, F action) {
    action(); // Прогрев вне измеряемого интервала.
    std::vector<double> samples;
    for (int batch=0; batch<7; ++batch) {
        auto begin=std::chrono::steady_clock::now();
        for (int i=0; i<repeats; ++i) action();
        auto end=std::chrono::steady_clock::now();
        samples.push_back(std::chrono::duration<double,std::micro>(end-begin).count()/repeats);
    }
    std::sort(samples.begin(),samples.end());
    return samples[3];
}
// Сверяем ответы до замеров; построение графа не входит во время алгоритмов.
void benchmark() {
    std::cout << "BENCHMARK: median of 7 batches; microseconds per call\n"
              << "V E start repeats_D repeats_F Dijkstra_us Floyd_us\n" << std::fixed << std::setprecision(3);
    for (int n:{10,20,50,100}) {
        auto g=denseGraph(n,1208+n);
        std::mt19937 rng(812+n); int start=static_cast<int>(rng()%n);
        auto f=floydWarshall(g);
        for (int s=0; s<n; ++s) if (dijkstra(g,s).dist!=f.dist[s])
            throw std::runtime_error("Benchmark correctness check failed");
        int rd=500, rf=(n<=20 ? 100 : 10);
        double td=timing(rd,[&]{ auto r=dijkstra(g,start); checksum+=r.dist[(start+1)%n]; });
        double tf=timing(rf,[&]{ auto r=floydWarshall(g); checksum+=r.dist[start][(start+1)%n]; });
        std::cout << n << ' ' << g.edgeCount() << ' ' << start << ' ' << rd << ' ' << rf
                  << ' ' << td << ' ' << tf << '\n';
    }
}
// Построчный ввод отклоняет недостающие значения и лишние поля.
template<class... T> void read(T&... values) {
    std::string line;
    if (!std::getline(std::cin,line)) throw std::invalid_argument("Unexpected end of input");
    std::istringstream in(line);
    if (!(in >> ... >> values)) throw std::invalid_argument("Invalid input row");
    in >> std::ws;
    if (!in.eof()) throw std::invalid_argument("Extra input fields");
}
// Пустой граф не требует начальной вершины; лишние строки считаются ошибкой.
void interactive() {
    int n,m; read(n,m); Graph g(n);
    if (m<0 || m>n*n) throw std::invalid_argument("E must be in [0,V*V]");
    for (int i=0; i<m; ++i) { int u,v; Weight w; read(u,v,w); g.addEdge(u,v,w); }
    int start=0;
    if (n) { read(start); g.check(start); }
    std::string tail;
    while (std::getline(std::cin,tail))
        if (tail.find_first_not_of(" \t\r")!=std::string::npos)
            throw std::invalid_argument("Extra input rows");
    report(g,start);
}
// Отдельные примеры показывают отрицательную дугу и отрицательный цикл.
void demo() {
    std::cout << "DENSE DIRECTED DEMO (seed=1208)\n";
    auto g=denseGraph(6,1208); report(g,0);
    std::cout << "\nCOMMON TASK: 20 VERTICES, RANDOM START (seeds=1228,812)\n";
    auto x=denseGraph(20,1228); std::mt19937 rng(812);
    int start=static_cast<int>(rng()%20); auto d=dijkstra(x,start); auto f=floydWarshall(x);
    std::cout << "V=20 E=" << x.edgeCount() << " start=" << start << "\ntarget Dijkstra Floyd\n";
    for (int v=0; v<20; ++v) std::cout << v << ' ' << d.dist[v] << ' ' << f.dist[start][v] << '\n';
    if (d.dist!=f.dist[start]) throw std::runtime_error("Comparison failed");
    std::cout << "20/20 MATCH\n\nNEGATIVE EDGE, NO NEGATIVE CYCLE\n";
    Graph negative(4); negative.addEdge(0,1,4); negative.addEdge(1,2,-2);
    negative.addEdge(0,2,7); negative.addEdge(2,3,3); report(negative,0);
    std::cout << "\nNEGATIVE CYCLE\n";
    negative.addEdge(2,1,1); report(negative,0);
}
}
int main(int argc, char** argv) {
    try {
        std::string mode=argc==1 ? "--demo" : argv[1];
        if (argc>2) { std::cerr << "Usage: lab12 [--demo|--test|--benchmark|--interactive]\n"; return 2; }
        if (mode=="--interactive") interactive();
        else if (mode=="--test") runTests();
        else if (mode=="--benchmark") benchmark();
        else if (mode=="--demo") { runTests(); demo(); benchmark(); }
        else { std::cerr << "Unknown mode\n"; return 2; }
        return 0;
    } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
