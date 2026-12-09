# Лабораторная работа №12

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 12

Алгоритм Дейкстры. Алгоритм Флойда–Уоршелла

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Реализовать поиск кратчайших путей алгоритмами Дейкстры и Флойда–Уоршелла, восстановление маршрутов, обработку отрицательных весов и циклов. Изучить сложность и области применения алгоритмов, вычислить эксцентриситеты вершин ориентированного графа и сравнить время работы на плотных графах.

## 2 Теоретическая часть

### 2.1 Кратчайшие пути

Взвешенный ориентированный граф G=(V,E) задаёт вершины и дуги со стоимостью w(u,v). Стоимость пути равна сумме весов дуг. Направление имеет значение: существование пути u → v не гарантирует путь v → u. Недостижимому расстоянию соответствует INF. Нулевой вес допустим и отличается от отсутствия дуги.

Отрицательный цикл позволяет неограниченно уменьшать стоимость маршрута повторным обходом. Для пары (u,v) конечного минимума нет, если из u достижим такой цикл и из него достижима v. Эта пара обозначается -INF. Отрицательный цикл в другой компоненте не делает все расстояния графа неопределёнными.

### 2.2 Алгоритм Дейкстры

Начальное расстояние до старта равно нулю, до остальных вершин - INF. В минимальную priority_queue помещается пара (расстояние, вершина). Извлекается минимальная оценка, затем для каждой исходящей дуги выполняется релаксация: если `d[u]+w(u,v)<d[v]`, обновляются d[v] и parent[v], новая оценка добавляется в очередь. Запись, расстояние которой уже отличается от d[u], устарела и пропускается.

Все веса должны быть неотрицательными. Тогда при обработке актуальной минимальной оценки никакое дальнейшее продолжение маршрута не уменьшит её через ещё более далёкую вершину. Программа проверяет отрицательные веса во всём графе до запуска. Массив parent хранит предшественников. Путь восстанавливается от цели до старта и разворачивается; для недостижимой цели возвращается пустой вектор, для старта - вектор из одной вершины.

### 2.3 Алгоритм Флойда–Уоршелла

Используется динамическое программирование. Изначально d[i][i]=0, для дуги d[u][v]=w(u,v), остальные элементы равны INF. При параллельных дугах выбирается минимальный вес. Положительная петля не заменяет ноль на диагонали, отрицательная сохраняется.

На фазе k разрешается новая промежуточная вершина k. Переход: d[i][j]=min(d[i][j],d[i][k]+d[k][j]). Цикл k расположен снаружи; складываются только конечные значения. Матрица next[i][j] хранит первую вершину после i на выбранном маршруте. При улучшении next[i][j]=next[i][k]. Для восстановления последовательно переходим к next до достижения цели.

После всех фаз d[k][k]<0 свидетельствует об отрицательном цикле. Отдельная матрица bad помечает пары, для которых достижим проход через такой k. Восстановление для них отклоняется. Для защиты арифметики при многократном прохождении отрицательных циклов применяется нижняя граница -INF. Значение INF=4·10¹⁸, сумма двух хранимых конечных значений не меньше -8·10¹⁸ и помещается в long long. Для графа без отрицательных циклов конечные кратчайшие пути имеют модуль не более (V-1)·10⁹, поэтому сатурация их не затрагивает.

### 2.4 Эксцентриситет ориентированного графа

В работе используется исходящий эксцентриситет e⁺(u)=max по всем v расстояния d(u,v), включая u. После Флойда он находится как максимум строки матрицы. Если хотя бы одна вершина недостижима, e⁺(u)=INF. Если хотя бы одно исходящее расстояние зависит от отрицательного цикла, эксцентриситет не определён. Входящий эксцентриситет вычислялся бы по столбцу; в данной работе используется именно исходящий. Для единственной вершины без отрицательной петли результат равен нулю.

## 3 Постановка задачи и реализация варианта 8

1. Реализовать Дейкстру с priority_queue для плотного графа, E≈V².
2. Реализовать Флойда–Уоршелла для ориентированного графа и найти эксцентриситеты вершин.
3. Сформировать граф на 20 вершинах со случайными весами, выбрать случайный старт и сравнить расстояния обоих алгоритмов для одинаковых пар.
4. Измерить время для V=10,20,50,100: Дейкстра из одного источника, Флойд для всех пар. Построить график, дать анализ сложности, ответы на вопросы и выводы.

Граф хранится в списках смежности `vector<vector<Edge>>`. Генератор строит полный ориентированный граф без петель: E=V(V-1), плотность относительно всех возможных дуг между различными вершинами 100%. Веса равны 1+mt19937()%100. Дуга u → v генерируется независимо от v → u, симметрия не предполагается. Фиксированные seed обеспечивают повторяемость эксперимента. Для примера V=6 seed=1208; для V=20 seed графа 1228, seed выбора старта 812, получен старт 11.

Дополнительно реализованы восстановление путей обоими алгоритмами, обнаружение отрицательных циклов и ввод собственного графа. Допустимы 0≤V≤500, целые веса от -10⁹ до 10⁹. Класс поддерживает петли и параллельные дуги. Консольный режим ограничивает число входных дуг E≤V². Дейкстра отклоняет любой отрицательный вес; Флойд продолжает работу и сообщает влияние циклов.

Режим --interactive читает первую строку V E, затем E строк u v weight и строку start. Нумерация 0..V-1. Для V=0 строка start отсутствует. Каждая строка имеет строго указанное число полей; лишние непустые строки после данных считаются ошибкой. Режим предназначен для завершённого ввода; в терминале после данных требуется EOF (Ctrl+Z и Enter в Windows, Ctrl+D в Linux). Ошибочные размеры, индексы, веса, лишние поля и неполные данные завершаются кодом 1. Неизвестный параметр - код 2. Успех - код 0.

Пример ввода:

```text
3 2
0 1 0
1 2 5
0
```

Результат: путь 0 → 1 → 2 стоимости 5; эксцентриситеты 5, INF, INF.

## 4 Листинг программы с комментариями

Полные тексты исходников и проверок.

### graph.hpp

```cpp
#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <random>
#include <stdexcept>
#include <vector>

namespace lab12 {
using Weight = long long;
// INF существенно больше любого допустимого конечного расстояния.
constexpr Weight INF = 4000000000000000000LL;
struct Edge { int to; Weight weight; };
class Graph {
    std::vector<std::vector<Edge>> adj_;
    static int checked(int n) {
        if (n < 0 || n > 500) throw std::invalid_argument("V must be in [0,500]");
        return n;
    }
public:
    explicit Graph(int n) : adj_(checked(n)) {}
    int size() const { return static_cast<int>(adj_.size()); }
    void check(int v) const {
        if (v < 0 || v >= size()) throw std::out_of_range("Vertex outside [0,V)");
    }
    void addEdge(int u, int v, Weight w) {
        check(u); check(v);
        if (w < -1000000000LL || w > 1000000000LL)
            throw std::invalid_argument("Absolute weight must be <= 10^9");
        adj_[u].push_back({v,w}); // Дуга только u -> v; параллельные дуги допустимы.
    }
    const std::vector<Edge>& edges(int u) const { check(u); return adj_[u]; }
    int edgeCount() const {
        int count=0;
        for (const auto& row:adj_) count+=static_cast<int>(row.size());
        return count;
    }
};
// Для каждой вершины храним расстояние и предка кратчайшего пути.
struct DijkstraResult {
    int start;
    std::vector<Weight> dist;
    std::vector<int> parent;
    // Недостижимая вершина не имеет пути; предков читаем в обратном порядке.
    std::vector<int> path(int target) const {
        if (target<0 || target>=static_cast<int>(dist.size()))
            throw std::out_of_range("Invalid target");
        if (dist[target]==INF) return {};
        std::vector<int> p;
        for (int v=target; v!=-1; v=parent[v]) p.push_back(v);
        std::reverse(p.begin(),p.end());
        return p;
    }
};
// Минимальная очередь хранит кандидатов (расстояние, вершина).
inline DijkstraResult dijkstra(const Graph& g, int start) {
    g.check(start);
    // Проверяется весь граф, включая недостижимые из start дуги.
    for (int u=0; u<g.size(); ++u) for (auto e:g.edges(u))
        if (e.weight<0) throw std::invalid_argument("Dijkstra requires nonnegative weights");
    DijkstraResult r{start,std::vector<Weight>(g.size(),INF),std::vector<int>(g.size(),-1)};
    using Item=std::pair<Weight,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    r.dist[start]=0; q.push({0,start});
    while (!q.empty()) {
        auto [d,u]=q.top(); q.pop();
        if (d!=r.dist[u]) continue; // Пропуск устаревших записей очереди.
        for (auto e:g.edges(u)) if (d+e.weight<r.dist[e.to]) {
            r.dist[e.to]=d+e.weight; r.parent[e.to]=u;
            q.push({r.dist[e.to],e.to});
        }
    }
    return r;
}
// next восстанавливает путь, bad отмечает влияние отрицательного цикла.
struct FloydResult {
    std::vector<std::vector<Weight>> dist;
    std::vector<std::vector<int>> next;
    std::vector<std::vector<bool>> bad;
    bool hasNegativeCycle=false;
    std::vector<int> path(int u, int v) const {
        int n=static_cast<int>(dist.size());
        if (u<0 || v<0 || u>=n || v>=n) throw std::out_of_range("Invalid path endpoints");
        if (bad[u][v]) throw std::domain_error("Path affected by a negative cycle");
        if (dist[u][v]==INF) return {};
        std::vector<int> p{u};
        while (u!=v) { u=next[u][v]; p.push_back(u); }
        return p;
    }
    Weight eccentricity(int u) const {
        if (u<0 || u>=static_cast<int>(dist.size())) throw std::out_of_range("Invalid vertex");
        // Исходящий эксцентриситет; при неопределённых расстояниях не определён.
        if (std::find(bad[u].begin(),bad[u].end(),true)!=bad[u].end())
            throw std::domain_error("Eccentricity affected by a negative cycle");
        return *std::max_element(dist[u].begin(),dist[u].end());
    }
};
// На шаге k разрешаем использовать вершины 0..k как промежуточные.
inline FloydResult floydWarshall(const Graph& g) {
    int n=g.size();
    FloydResult r{std::vector<std::vector<Weight>>(n,std::vector<Weight>(n,INF)),
                  std::vector<std::vector<int>>(n,std::vector<int>(n,-1)),
                  std::vector<std::vector<bool>>(n,std::vector<bool>(n,false)),false};
    // На диагонали ноль; для параллельных дуг выбираем наименьший вес.
    for (int u=0; u<n; ++u) {
        r.dist[u][u]=0; r.next[u][u]=u;
        for (auto e:g.edges(u)) if (e.weight<r.dist[u][e.to]) {
            r.dist[u][e.to]=e.weight; r.next[u][e.to]=e.to;
        }
    }
    for (int k=0; k<n; ++k) for (int u=0; u<n; ++u) {
        if (r.dist[u][k]==INF) continue;
        for (int v=0; v<n; ++v) if (r.dist[k][v]!=INF) {
            // Сатурация защищает от роста модуля при отрицательных циклах.
            Weight candidate=std::max(-INF,r.dist[u][k]+r.dist[k][v]);
            if (candidate<r.dist[u][v]) {
                r.dist[u][v]=candidate; r.next[u][v]=r.next[u][k];
            }
        }
    }
    // Отрицательный цикл влияет на пару u,v, если он достижим из u и ведёт в v.
    for (int k=0; k<n; ++k) if (r.dist[k][k]<0) {
        r.hasNegativeCycle=true;
        for (int u=0; u<n; ++u) for (int v=0; v<n; ++v)
            if (r.dist[u][k]!=INF && r.dist[k][v]!=INF) r.bad[u][v]=true;
    }
    return r;
}
// Полный ориентированный граф без петель: E=V(V-1), плотность 100%.
// mt19937 и остаток от деления дают воспроизводимость между библиотеками.
inline Graph denseGraph(int n, unsigned seed) {
    Graph g(n); std::mt19937 rng(seed);
    for (int u=0; u<n; ++u) for (int v=0; v<n; ++v)
        if (u!=v) g.addEdge(u,v,1+rng()%100);
    return g;
}
} // namespace lab12
```

### main.cpp

```cpp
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
```

### tests.cpp

```cpp
#include "graph.hpp"
#include <iostream>
#include <string>
using namespace lab12;
namespace {
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(std::string("Test failed: ")+message);
}
template<class E, class F> void rejects(F action) {
    bool caught=false;
    try { action(); } catch (const E&) { caught=true; }
    require(caught,"expected exception");
}
// Проверяем концы пути, существование каждой дуги и сумму её минимальных весов.
void validPath(const Graph& g, const std::vector<int>& p, int s, int t, Weight expected) {
    if (expected==INF) { require(p.empty(),"unreachable path"); return; }
    require(!p.empty() && p.front()==s && p.back()==t,"path endpoints");
    require(p.size()<=static_cast<std::size_t>(g.size()),"path contains cycle");
    Weight sum=0;
    for (std::size_t i=1; i<p.size(); ++i) {
        Weight w=INF;
        for (auto e:g.edges(p[i-1])) if (e.to==p[i]) w=std::min(w,e.weight);
        require(w!=INF,"missing arc"); sum+=w;
    }
    require(sum==expected,"path weight");
}
// Независимый Беллман-Форд проверяет Флойда и влияние отрицательных циклов.
void check(const Graph& g, bool nonnegative) {
    auto f=floydWarshall(g); int n=g.size(); bool any=false;
    for (int s=0; s<n; ++s) {
        // Независимый эталон: Беллман-Форд, затем распространение влияния циклов.
        std::vector<Weight> dist(n,INF); dist[s]=0;
        for (int step=1; step<n; ++step) {
            auto next=dist;
            for (int u=0; u<n; ++u) if (dist[u]!=INF) for (auto e:g.edges(u))
                next[e.to]=std::min(next[e.to],dist[u]+e.weight);
            dist=next;
        }
        std::vector<bool> bad(n,false);
        for (int u=0; u<n; ++u) if (dist[u]!=INF) for (auto e:g.edges(u))
            if (dist[u]+e.weight<dist[e.to]) bad[e.to]=true;
        for (int step=0; step<n; ++step)
            for (int u=0; u<n; ++u) if (bad[u]) for (auto e:g.edges(u)) bad[e.to]=true;
        bool rowBad=false;
        for (int t=0; t<n; ++t) {
            require(f.bad[s][t]==bad[t],"negative cycle influence");
            if (bad[t]) {
                any=rowBad=true;
                rejects<std::domain_error>([&]{ f.path(s,t); });
            } else {
                require(f.dist[s][t]==dist[t],"Floyd vs Bellman-Ford");
                validPath(g,f.path(s,t),s,t,dist[t]);
            }
        }
        if (rowBad) rejects<std::domain_error>([&]{ f.eccentricity(s); });
        else require(f.eccentricity(s)==*std::max_element(dist.begin(),dist.end()),"eccentricity");
        if (nonnegative) {
            auto d=dijkstra(g,s); require(d.dist==dist,"Dijkstra vs Bellman-Ford");
            for (int t=0; t<n; ++t) validPath(g,d.path(t),s,t,dist[t]);
        }
    }
    require(f.hasNegativeCycle==any,"negative cycle flag");
}
}
// Проверяем границы, случайные графы и большие положительные/отрицательные суммы.
void runTests() {
    Graph empty(0); check(empty,true);
    rejects<std::out_of_range>([&]{ dijkstra(empty,0); });
    rejects<std::invalid_argument>([]{ Graph g(-1); });
    rejects<std::invalid_argument>([]{ Graph g(501); });
    Graph g(4); g.addEdge(0,1,0); g.addEdge(0,1,8); g.addEdge(1,2,1000000000);
    g.addEdge(2,2,5); check(g,true);
    require(floydWarshall(g).eccentricity(0)==INF,"unreachable eccentricity");
    rejects<std::out_of_range>([&]{ g.addEdge(-1,0,1); });
    rejects<std::out_of_range>([&]{ g.addEdge(0,4,1); });
    rejects<std::invalid_argument>([&]{ g.addEdge(0,0,1000000001LL); });
    rejects<std::out_of_range>([&]{ floydWarshall(g).path(0,4); });
    rejects<std::out_of_range>([&]{ dijkstra(g,0).path(-1); });
    Graph negative(4); negative.addEdge(2,3,-1); check(negative,false);
    rejects<std::invalid_argument>([&]{ dijkstra(negative,0); });
    negative.addEdge(3,2,0); check(negative,false);
    negative.addEdge(0,0,-1); check(negative,false);
    std::mt19937 rng(1208);
    for (int test=0; test<300; ++test) {
        int n=1+static_cast<int>(rng()%9); Graph x(n);
        bool positive=test<150;
        for (int u=0; u<n; ++u) for (int v=0; v<n; ++v)
            if (rng()%3) x.addEdge(u,v,positive ? static_cast<int>(rng()%21) : static_cast<int>(rng()%21)-10);
        check(x,positive);
    }
    for (int n:{10,20,50,100}) check(denseGraph(n,1208+n),true);
    Graph chain(500);
    for (int u=0; u<499; ++u) chain.addEdge(u,u+1,1000000000LL);
    auto f=floydWarshall(chain); auto d=dijkstra(chain,0);
    require(d.dist[499]==499000000000LL && f.dist[0][499]==d.dist[499],"large sum");
    validPath(chain,f.path(0,499),0,499,d.dist[499]);
    Graph cycle(50);
    for (int u=0; u<50; ++u) for (int v=0; v<50; ++v) cycle.addEdge(u,v,-1000000000LL);
    auto c=floydWarshall(cycle);
    require(c.hasNegativeCycle && c.bad[0][49],"saturation stress");
    std::cout << "TESTS PASSED\n"
              << "300 random graphs: Bellman-Ford distances and negative-cycle influence\n"
              << "Dense graphs V=10,20,50,100: all sources, paths, eccentricities\n"
              << "Empty/bounds/zero/parallel arcs/loops/unreachable/negative weights\n"
              << "V=500 large weights; dense negative-cycle saturation stress\n";
}
```

### test_cli.py

```python
"""Проверка консольного интерфейса: python test_cli.py путь_к_lab12.exe."""
import subprocess
import sys

exe = sys.argv[1]
# Каждый сценарий задаёт ввод, ожидаемый код завершения и фрагмент результата.
cases = [
    ('empty', '0 0\n', 0, 'V=0 E=0'),
    ('single', '1 0\n0\n', 0, '0: 0 | 0'),
    ('zero', '3 2\n0 1 0\n1 2 5\n0\n', 0, '2: 5 | 0->1->2'),
    ('negative', '2 1\n0 1 -2\n0\n', 0, 'Dijkstra requires nonnegative weights'),
    ('cycle', '2 2\n0 1 -2\n1 0 1\n0\n', 0, 'Negative cycle: true'),
    ('large distances', '3 2\n0 1 1000000000\n1 2 1000000000\n0\n', 0, 'Dijkstra vs Floyd: MATCH'),
    ('negative distance', '2 1\n0 1 -1000000000\n0\n', 0, 'Negative cycle: false'),
    ('size', '501 0\n', 1, 'V must be'),
    ('count', '2 5\n', 1, 'E must be'),
    ('index', '2 1\n0 2 1\n0\n', 1, 'Vertex outside'),
    ('weight', '2 1\n0 1 1000000001\n0\n', 1, 'Absolute weight'),
    ('missing', '2 1\n', 1, 'Unexpected end'),
    ('extra field', '2 0 x\n', 1, 'Extra input fields'),
    ('extra row', '1 0\n0\nx\n', 1, 'Extra input rows'),
    ('invalid start', '1 0\n1\n', 1, 'Vertex outside'),
    ('overflow', '99999999999999 0\n', 1, 'Invalid input row'),
]
# Запускаем программу отдельным процессом и проверяем также сообщения об ошибках.
for name, data, code, fragment in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True, capture_output=True, timeout=15)
    if p.returncode != code or fragment not in p.stdout+p.stderr:
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    if name in ('large distances', 'negative distance'):
        lines = p.stdout.splitlines()
        start = lines.index('FLOYD MATRIX (INF=unreachable; -INF=negative cycle)')+1
        n = 3 if name == 'large distances' else 2
        matrix = [line.split() for line in lines[start:start+n]]
        expected = [['0', '1000000000', '2000000000'], ['INF', '0', '1000000000'],
                    ['INF', 'INF', '0']] if n == 3 else [['0', '-1000000000'], ['INF', '0']]
        if matrix != expected:
            raise RuntimeError((name, 'Matrix columns are not separated', matrix))
    print('PASS:', name)
p = subprocess.run([exe, '--unknown'], capture_output=True, timeout=15)
if p.returncode != 2:
    raise RuntimeError('unknown mode')
print(f'CLI: {len(cases)+1}/{len(cases)+1} PASSED')
```

## 5 Результаты работы

### 5.1 Плотный граф и эксцентриситеты

Ширина столбцов консольной матрицы выбирается по максимальной длине значения, поэтому большие расстояния и обозначения INF/-INF разделены пробелами.

В демонстрации V=6, E=30, старт 0. Итоговая матрица кратчайших расстояний:

| Из / в | 0 | 1 | 2 | 3 | 4 | 5 | e⁺ |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 52 | 38 | 40 | 39 | 18 | 52 |
| 1 | 23 | 0 | 20 | 2 | 23 | 10 | 23 |
| 2 | 75 | 93 | 0 | 95 | 75 | 47 | 95 |
| 3 | 62 | 59 | 52 | 0 | 60 | 56 | 62 |
| 4 | 20 | 69 | 38 | 60 | 0 | 30 | 69 |
| 5 | 48 | 56 | 20 | 55 | 28 | 0 | 56 |

Из 0 до 2 восстановлен путь 0 → 5 → 2 стоимости 38. Оба алгоритма дают расстояния [0,52,38,40,39,18]. Отрицательных циклов нет.

![Вывод для плотного графа: матрица, эксцентриситеты и пути](screenshots/dense.png)

### 5.2 Общая часть: сравнение на 20 вершинах

Полный ориентированный граф содержит 380 дуг. При случайном старте 11 расстояния до вершин 0..19 равны [38,30,11,27,26,30,25,30,19,35,17,0,29,25,21,32,40,41,28,26]. Все 20 результатов Дейкстры совпали с соответствующей строкой Флойда–Уоршелла.

![Попарное сравнение для случайного старта 11](screenshots/comparison.png)

### 5.3 Отрицательные веса и циклы

Для дуг 0→1 (4), 1→2 (-2), 0→2 (7), 2→3 (3) отрицательного цикла нет. Флойд получает из 0 расстояния [0,4,2,5], путь до 3: 0→1→2→3. Эксцентриситеты [5,INF,INF,INF]. Дейкстра сообщает о недопустимости отрицательных весов.

После добавления 2→1 (1) цикл 1→2→1 имеет стоимость -1. Пары из {0,1,2} в {1,2,3} получают -INF, их маршруты не восстанавливаются. Эксцентриситеты 0,1,2 не определены; вершина 3 не достигает цикл и имеет e⁺=INF из-за недостижимых остальных вершин. Расстояние 0→0 остаётся равным 0.

![Вывод на графах с отрицательной дугой и отрицательным циклом](screenshots/negative.png)

### 5.4 Проверка корректности

Программа собрана Zig C++ 0.13.0 (Clang), C++17, с -O2 -Wall -Wextra -pedantic, без предупреждений. Проверены:

- 300 случайных графов, из них 150 с неотрицательными весами и 150 с весами -10..10. Независимый эталон - Беллман–Форд из каждого источника с распространением влияния отрицательных циклов.
- Плотные графы V=10,20,50,100: все источники и цели, расстояния, достижимость, стоимость восстановленных путей и эксцентриситеты.
- Пустой и одноэлементный графы, нулевые веса, петли, параллельные дуги, недостижимость, неверные индексы и веса, отрицательная дуга в недостижимой компоненте.
- Цепочка V=500 с весами 10⁹: расстояние до конца 499000000000, корректное восстановление. Плотный граф с отрицательными циклами проверяет защиту арифметики.
- 17 сценариев консольного интерфейса: допустимый ввод, отрицательные веса, цикл, ошибки размеров, числа дуг, индексов, весов, стартовой вершины, неполные данные, лишние поля и строки, переполнение целочисленного ввода, неизвестный режим. Дополнительно проверено разделение столбцов матрицы при больших положительных и отрицательных расстояниях. Все прошли с ожидаемыми кодами возврата. Проверки находятся в `test_cli.py`.

![Результаты автоматических проверок](screenshots/tests.png)

## 6 Анализ сложности

| Характеристика | Дейкстра с priority_queue | Флойд–Уоршелл |
| --- | --- | --- |
| Задача одного запуска | Один источник, все цели | Все упорядоченные пары |
| Время на простом графе | O((V+E) log V) | O(V³) |
| Время на плотном графе | O(V² log V) | O(V³) |
| Дополнительная память результата | O(V) | O(V²) |
| Очередь / вспомогательные матрицы | O(E) записей очереди | O(V²) для next и bad |
| Хранение графа | O(V+E) | O(V+E), затем матрицы O(V²) |
| Восстановление одного пути | O(V) | O(V) |
| Все эксцентриситеты после расчёта | Нужны запуски из всех источников | O(V²) |
| Отрицательные дуги | Отклоняются | Допустимы |
| Отрицательные циклы | Неприменим | Обнаружение и пометка затронутых пар |

Реализована очередь с повторными записями вместо decrease-key, поэтому в общем случае оценка времени O(V+E log(E+1)), память очереди O(E). Для простого графа E≤V², log E=O(log V), что даёт требуемую оценку. При параллельных дугах нужно пользоваться общей оценкой через E. Начальная проверка весов требует O(V+E). Дополнительная пометка влияния циклов во Флойде требует O(V³) в худшем случае и не меняет порядок сложности. Для плотных графов матричная Дейкстра O(V²) может оказаться выгоднее варианта с очередью; здесь очередь выбрана согласно варианту 8.

## 7 Сравнение производительности

Построение графа и проверка правильности выполнялись до замеров. На каждом размере использован один полный ориентированный граф, seed=1208+V; seed случайного старта 812+V. Сначала выполнялся прогрев, затем 7 серий повторов. В таблице приведена медиана среднего времени одного запуска в серии. Таймер - steady_clock, единица - микросекунда. Дейкстра запускается из одного фиксированного для серии источника; Флойд вычисляет все пары. Измерения включают выделение памяти результатов, проверку весов у Дейкстры и матрицу влияния циклов у Флойда, но исключают генерацию, тесты и печать. Результаты потребляются volatile-контрольной суммой.

Среда: Windows 10, Intel64 Family 6 Model 126 Stepping 5, GenuineIntel; Zig C++ 0.13.0, -O2. Замеры зависят от нагрузки среды и не являются универсальными константами.

| V | E | Старт | Повторов Д / Ф в серии | Дейкстра, мкс | Флойд, мкс | Ф / Д |
| --- | --- | --- | --- | --- | --- | --- |
| 10 | 90 | 2 | 500 / 100 | 0.893 | 6.214 | 6.96 |
| 20 | 380 | 17 | 500 / 100 | 2.785 | 23.953 | 8.60 |
| 50 | 2450 | 37 | 500 / 10 | 6.866 | 202.150 | 29.44 |
| 100 | 9900 | 25 | 500 / 10 | 23.319 | 1463.180 | 62.75 |

![Вывод измерений времени](screenshots/benchmark.png)

![График зависимости времени от числа вершин](screenshots/performance.png)

На исследованных размерах один запуск Дейкстры быстрее Флойда. По мере роста V разрыв увеличивается: Флойд обрабатывает все пары и выполняет кубическое число переходов. Сравнение отражает именно разные объёмы работы из задания; оно не доказывает превосходство Дейкстры при необходимости получить все пары. Для такого случая следует сравнивать Флойда с V запусками Дейкстры. На малых размерах заметны расходы выделения памяти, прогрева и таймера, поэтому экспериментальные отношения не обязаны точно повторять асимптотические степени.

## 8 Ответы на контрольные вопросы

1. **Условия корректности Дейкстры.** Неотрицательные веса всех дуг, правильная инициализация расстояний и выбор минимальной актуальной оценки. Граф может быть ориентированным и несвязным. Недостижимые вершины сохраняют INF.
2. **Почему мешают отрицательные веса?** Уже обработанная вершина может получить меньшую оценку через отрицательную дугу из более дальней вершины. Например, 0→1 (2), 0→2 (5), 2→1 (-4) дают истинное расстояние до 1 равное 1. Стандартное доказательство окончательности расстояний нарушается. Вариант с повторной обработкой без фиксации иногда исправит оценки, но гарантия сложности Дейкстры теряется, а отрицательный цикл может вызвать бесконечные улучшения.
3. **Сложность с приоритетной очередью.** Для простого графа со списками смежности и бинарной кучей O((V+E) log V). В данной реализации с ленивым удалением и произвольными параллельными дугами точнее O(V+E log(E+1)). На плотном простом графе O(V² log V).
4. **Идея Флойда–Уоршелла.** Последовательно разрешать новые промежуточные вершины; сравнивать прежний путь i→j с соединением путей i→k и k→j.
5. **Временная сложность Флойда.** O(V³) из-за трёх вложенных циклов. Инициализация O(V²+E).
6. **Обнаружение отрицательных циклов.** Проверить отрицательные элементы диагонали итоговой матрицы. Для каждой такой вершины k пометить пары (i,j), где i достигает k, а k достигает j.
7. **Когда выбирать Дейкстру?** Когда нужны расстояния от одного или нескольких источников и все веса неотрицательны. Особенно удобен на больших разреженных графах.
8. **Когда выбирать Флойда?** Для всех пар в сравнительно небольшом графе, особенно при плотных связях, отрицательных дугах, необходимости простой матричной обработки или обнаружения отрицательных циклов.
9. **Восстановление пути Дейкстры.** При строгом улучшении сохранять parent[v]=u, затем идти от цели по предшественникам и развернуть последовательность. Сначала проверить достижимость.
10. **Восстановление пути Флойда.** Хранить next[i][j], при улучшении через k копировать next[i][k]. Начав в i, переходить к next[current][j] до j. Для INF пути нет, для затронутой отрицательным циклом пары конечный кратчайший путь не существует.
11. **Релаксация.** Проверка, улучшает ли проход через некоторую вершину текущую оценку расстояния, с обновлением оценки и данных восстановления при улучшении.
12. **Оптимизация для разреженного графа.** Списки смежности, минимальная куча вместо линейного выбора вершины, пропуск устаревших записей; при поиске одной цели можно остановиться на её актуальном извлечении.
13. **Память Флойда.** O(V²) на расстояния. Восстановление и пометка отрицательных циклов требуют ещё по O(V²), порядок остаётся квадратичным.
14. **При каком V Флойд неприменим?** Универсального порога нет: важны лимиты времени и памяти. При V=1000 это около 10⁹ проверок переходов, при V=10000 - около 10¹²; одна матрица long long для V=10000 занимает около 800 МБ. Для больших разреженных графов обычно выбирают другие методы. Ограничение программы V≤500 является практическим ограничением данной реализации.
15. **Второй кратчайший путь.** Для второго строго большего по стоимости маршрута с разрешёнными повторениями можно хранить две различные лучшие оценки для каждой вершины и распространять обе через очередь. Равные стоимости не создают новую вторую оценку. Если требуется второй простой путь без повторения вершин, такая модификация не решает задачу в общем случае; применяются алгоритмы k кратчайших простых путей, например алгоритм Йена.

## 9 Выводы

Для варианта 8 реализованы Дейкстра с priority_queue на плотном ориентированном графе и Флойд–Уоршелл с исходящими эксцентриситетами. Восстановление маршрутов, недостижимость и отрицательные циклы обрабатываются явно. Независимые проверки подтвердили корректность расстояний и путей. На 20 вершинах оба алгоритма дали одинаковые результаты для всех целей случайного старта. Эксперимент для V=10,20,50,100 показывает рост времени с размером графа и более быстрый рост затрат Флойда, который решает задачу для всех пар. Выбор алгоритма зависит от допустимых весов, плотности графа и числа источников запросов.

## 10 Репозиторий и запуск

[Лабораторная работа №12 на GitHub](https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab12)

Сборка из папки lab12 компилятором с поддержкой C++17:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab12.exe
.\lab12.exe
.\lab12.exe --test
.\lab12.exe --benchmark
.\lab12.exe --interactive
```

Без аргументов (или с --demo) выполняются тесты, демонстрации и измерения. --test запускает только тесты, --benchmark - только замеры, --interactive - обработку пользовательского графа. Сторонние библиотеки и входные файлы для демонстрации не требуются. В состав сдаваемой работы входят README.md, graph.hpp, main.cpp, tests.cpp и иллюстрации в screenshots/.

Консольные проверки: `python test_cli.py .\lab12.exe` в PowerShell или `python test_cli.py ./lab12` в Linux.
