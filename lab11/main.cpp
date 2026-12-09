#include "graph.hpp"
#include <iostream>
#include <sstream>
#include <string>

void runTests();
namespace {
void show(const std::vector<int>& values) {
    if (values.empty()) std::cout << "(none)";
    for (int v:values) std::cout << v << ' ';
    std::cout << '\n';
}
// Выводим обходы, компоненты и два пути: минимум дуг и минимум суммарного веса.
void report(const lab11::GraphMatrix& g, int start, int end) {
    g.print(std::cout);
    if (!g.size()) {
        std::cout << "Empty graph: 0 components; no start vertex or path.\n";
        return;
    }
    std::cout << "Start: " << start << "; target: " << end << '\n';
    std::cout << "DFS recursive: "; show(g.dfsRecursive(start));
    std::cout << "DFS iterative: "; show(g.dfsIterative(start));
    auto b=g.bfs(start);
    std::cout << "BFS: "; show(b.order);
    std::cout << "BFS distances (-1 = unreachable): "; show(b.distance);
    auto weak=g.weakComponents(), strong=g.strongComponents();
    std::cout << "Weak components: " << weak.size() << '\n';
    for (const auto& c:weak) show(c);
    std::cout << "Strong components: " << strong.size() << '\n';
    for (const auto& c:strong) show(c);
    std::cout << "BFS path (minimum arcs): "; show(g.shortestPath(start,end));
    std::cout << "Distance in arcs: " << b.distance[end] << '\n';
    auto w=g.dijkstra(start,end);
    if (w) {
        std::cout << "Dijkstra path (minimum weight): "; show(w->vertices);
        std::cout << "Weighted distance: " << w->distance << '\n';
    } else std::cout << "Weighted path: unreachable\n";
}
// Фиксированный граф содержит цикл, нулевой вес и отдельную компоненту.
void demo() {
    lab11::GraphMatrix g(8);
    for (auto e:std::vector<std::vector<int>>{{0,1,9},{0,2,1},{1,3,9},
            {2,4,1},{3,1,2},{4,3,1},{4,5,0},{5,2,3},{6,7,4},{7,6,4}})
        g.addEdge(e[0],e[1],e[2]);
    std::cout << "DEMO: DIRECTED WEIGHTED GRAPH\n";
    report(g,0,3);
    std::cout << "\nEDGE OPERATIONS\n";
    g.addEdge(0,1,8);
    std::cout << "Replace 0->1: " << *g.edge(0,1) << '\n';
    std::cout << "Remove 0->1: " << g.removeEdge(0,1) << '\n';
    std::cout << "Remove again: " << g.removeEdge(0,1) << '\n';
    std::cout << "Has 1->0: " << g.edge(1,0).has_value() << '\n';
    std::cout << "\nUNREACHABLE AND EMPTY GRAPH\n";
    std::cout << "Distance 0->7: " << g.distance(0,7) << '\n';
    std::cout << "Path 0->7: "; show(g.shortestPath(0,7));
    std::cout << "Distance 3->3: " << g.distance(3,3) << '\n';
    report(lab11::GraphMatrix(0),0,0);
}
// Строгий построчный ввод: лишние поля считаются ошибкой.
std::string line() {
    std::string s;
    if (!std::getline(std::cin,s)) throw std::runtime_error("Unexpected end of input");
    return s;
}
// Свёртка читает все поля строки; после них допускаются только пробелы.
template<class... T> void read(T&... values) {
    std::istringstream in(line());
    if (!(in >> ... >> values)) throw std::invalid_argument("Invalid input row");
    in >> std::ws;
    if (!in.eof()) throw std::invalid_argument("Extra input fields");
}
// Сначала читаем размер и дуги, затем начальную и конечную вершины.
void interactive() {
    int n,m;
    std::cout << "Enter V E (0<=V<=2000, 0<=E<=V*V):\n";
    read(n,m);
    lab11::GraphMatrix g(n);
    if (m<0 || static_cast<long long>(m)>static_cast<long long>(n)*n)
        throw std::invalid_argument("Invalid edge count");
    std::cout << "Enter E rows: from to weight (0<=weight<=1000000000):\n";
    for (int i=0; i<m; ++i) {
        int u,v; lab11::Weight w;
        read(u,v,w); g.addEdge(u,v,w);
    }
    if (!n) { report(g,0,0); return; }
    int start,end;
    std::cout << "Enter start target:\n";
    read(start,end);
    // Проверка обоих индексов до печати результатов.
    g.edge(start,end);
    report(g,start,end);
}
}
// Перед демонстрацией запускаем встроенные проверки корректности.
int main(int argc,char** argv) {
    try {
        std::cout << std::boolalpha;
        if (argc==2 && std::string(argv[1])=="--interactive") { interactive(); return 0; }
        if (argc!=1 && !(argc==2 && std::string(argv[1])=="--test")) {
            std::cerr << "Usage: lab11 [--test | --interactive]\n"; return 2;
        }
        runTests();
        if (argc==1) demo();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
