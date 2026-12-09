# Лабораторная работа №13

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 13

Алгоритмы Прима и Краскала. Минимальное остовное дерево

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Изучить минимальное остовное дерево, реализовать Прима с приоритетной очередью и указанной стартовой вершиной, Краскала с DSU и вещественными весами. Решить задачу соединения городов дорогами минимальной стоимости, обработать несвязную сеть и сравнить производительность алгоритмов.

## 2 Теоретическая часть

### Минимальное остовное дерево

Остовное дерево связного неориентированного графа содержит все V вершин и V−1 рёбер, не образует циклов. MST минимизирует сумму весов. Оно отличается от дерева кратчайших путей: минимизируется общий вес сети, а не расстояния от корня. Для несвязного графа единого остова нет, но существует минимальный остовный лес: дерево в каждой компоненте, всего V−C рёбер при C компонентах.

Свойство разреза: минимальное ребро, пересекающее разрез, можно включить в некоторое MST. Если оно строго легче всех остальных пересекающих рёбер, оно обязательно для любого MST. Свойство цикла: строго самое тяжёлое ребро цикла не принадлежит MST. При равных весах максимальное ребро может принадлежать некоторому MST. Различные веса всех рёбер гарантируют единственность, но не являются необходимым условием. Нулевые и отрицательные веса допустимы; петли не помогают соединению вершин.

### Прим с priority_queue

Дерево начинается с указанной вершины. В очередь помещаются рёбра разреза между уже включёнными и ещё не включёнными вершинами. Извлекается минимальный вес; если целевая вершина уже обработана, запись пропускается. Иначе вершина и ребро добавляются в дерево, её исходящие рёбра пополняют очередь. Корень помещается с фиктивным ребром −1 и нулевой стоимостью, не входящей в результат. Корректность следует из свойства разреза.

В реализации используются списки смежности и очередь всех кандидатов, а не матрица. При несвязности после исчерпания очереди выбирается следующая непосещённая вершина; первая компонента начинается строго с пользовательского старта, остальные - по возрастанию номера. Результат является минимальным остовным лесом, программа явно сообщает невозможность единого MST.

### Краскал и DSU

Индексы рёбер сортируются по весу, затем по исходному номеру. Ребро добавляется, если его концы лежат в разных компонентах DSU. DSU хранит родителя и размер множества; find сжимает путь, unite присоединяет меньшую компоненту к большей. Такая проверка предотвращает циклы. Обработка по возрастанию весов выбирает безопасные рёбра и даёт минимальный остовный лес. Разные алгоритмы при равных весах могут вернуть разные наборы рёбер одинаковой стоимости.

Вещественные веса представлены double. Принимаются только конечные значения с модулем не более 10⁹. Сортировка использует обычный строгий порядок без epsilon: сравнение с допуском внутри sort могло бы нарушить транзитивность. Допуск применяется только при проверке сумм. Ввод использует точку как десятичный разделитель. Вывод округлён до трёх знаков, вычисления выполняются с полной точностью double; для точных денежных расчётов обычно выбирают целое число минимальных денежных единиц.

## 3 Постановка задачи: вариант 8

Часть 1: Прим с priority_queue, поиск MST с указанной начальной вершиной. Часть 2: Краскал с DSU для вещественных весов. Часть 3: для N городов и M возможных дорог найти минимальную стоимость соединения, вывести выбранные дороги; при несвязности вывести компоненты. Дополнительно выполнены автоматические проверки и сравнительные замеры.

Graph хранит каждое неориентированное ребро один раз и его индекс в списках обоих концов. Допускаются петли и параллельные дороги. Result содержит сумму, номера выбранных рёбер в порядке добавления и компоненты. Поле start влияет на порядок роста Прима; минимальная стоимость связного графа от старта не зависит.

Ограничения: 0≤V≤2000, в консольном вводе 0≤E≤2000000; вершины 0..V−1. Для пустого графа результат - пустой лес стоимости 0, без стартовой вершины. Для одной вершины стоимость равна 0. Некорректный ввод и неизвестные режимы завершаются кодом 1, успех - кодом 0.

Формат --interactive: строка V E, затем E строк u v weight, затем start (если V>0). Поля строки проверяются строго; чтение завершается после заданного старта. Пример сети из PDF:

```text
6 7
0 1 4
0 2 3
1 2 2
1 3 2
2 4 3
3 4 5
4 5 5
3
```

Здесь A=0, B=1, C=2, D=3, E=4, F=5, старт Прима - город D.

## 4 Полный листинг программы с комментариями

### mst.hpp

```cpp
#pragma once
#include <algorithm>
#include <cmath>
#include <numeric>
#include <queue>
#include <random>
#include <stdexcept>
#include <tuple>
#include <vector>
namespace lab13 {
struct Edge { int u,v; double w; };
struct Graph {
    int n;
    std::vector<Edge> edges;
    std::vector<std::vector<int>> adj;
    explicit Graph(int size):n(size) {
        if(n<0 || n>2000) throw std::invalid_argument("V must be in [0,2000]");
        adj.resize(n);
    }
    void check(int v) const { if(v<0 || v>=n) throw std::out_of_range("Invalid vertex"); }
    // Ребро хранится один раз, а его индекс добавляется в списки смежности концов.
    void add(int u,int v,double w) {
        check(u); check(v);
        if(!std::isfinite(w) || std::abs(w)>1e9) throw std::invalid_argument("Invalid weight");
        int id=static_cast<int>(edges.size()); edges.push_back({u,v,w});
        adj[u].push_back(id); adj[v].push_back(id);
    }
};
// Сжатие пути и объединение по размеру.
// Система непересекающихся множеств проверяет, соединяет ли ребро разные компоненты.
class DSU {
    std::vector<int> p,s;
public:
    explicit DSU(int n):p(n),s(n,1) { std::iota(p.begin(),p.end(),0); }
    // Сжатие пути направляет каждую посещённую вершину сразу к представителю.
    int find(int v) { return p[v]==v ? v : p[v]=find(p[v]); }
    // Присоединяем меньшее множество к большему; false означает уже общую компоненту.
    bool unite(int u,int v) {
        u=find(u); v=find(v); if(u==v) return false;
        if(s[u]<s[v]) std::swap(u,v);
        p[v]=u; s[u]+=s[v]; return true;
    }
};
struct Result {
    double weight=0;
    std::vector<int> chosen;
    std::vector<std::vector<int>> components;
};
// Восстанавливаем компоненты остовного леса по выбранным рёбрам.
inline void finish(const Graph& g,Result& r) {
    DSU d(g.n);
    for(int id:r.chosen) { auto e=g.edges[id]; d.unite(e.u,e.v); }
    std::vector<std::vector<int>> groups(g.n);
    for(int u=0;u<g.n;++u) groups[d.find(u)].push_back(u);
    for(auto& c:groups) if(!c.empty()) r.components.push_back(c);
    std::sort(r.components.begin(),r.components.end());
}
// Очередь выбирает самое лёгкое ребро, ведущее в ещё не включённую вершину.
inline Result prim(const Graph& g,int start) {
    if(g.n==0) return {};
    g.check(start); Result r;
    std::vector<bool> used(g.n,false);
    // Вес, номер ребра и вершина задают однозначный порядок при равенстве весов.
    using Item=std::tuple<double,int,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    std::vector<int> roots{start};
    for(int v=0;v<g.n;++v) if(v!=start) roots.push_back(v);
    for(int root:roots) {
        if(used[root]) continue;
        q.push({0,-1,root}); // Новая компонента минимального остовного леса.
        while(!q.empty()) {
            auto [w,id,u]=q.top(); q.pop();
            // Устаревшее ребро к уже включённой вершине не должно создавать цикл.
            if(used[u]) continue;
            used[u]=true;
            if(id!=-1) { r.chosen.push_back(id); r.weight+=w; }
            for(int next:g.adj[u]) {
                auto e=g.edges[next]; int v=e.u==u ? e.v : e.u;
                if(!used[v]) q.push({e.w,next,v});
            }
        }
    }
    finish(g,r); return r;
}
// Рассматриваем рёбра от лёгких к тяжёлым и добавляем только соединяющие компоненты.
inline Result kruskal(const Graph& g) {
    std::vector<int> ids(g.edges.size()); std::iota(ids.begin(),ids.end(),0);
    // Сортируем индексы, сохраняя исходный граф и идентичность параллельных рёбер.
    std::sort(ids.begin(),ids.end(),[&](int a,int b) {
        return std::tie(g.edges[a].w,a)<std::tie(g.edges[b].w,b);
    });
    DSU d(g.n); Result r;
    for(int id:ids) { auto e=g.edges[id]; if(d.unite(e.u,e.v)) {
        r.chosen.push_back(id); r.weight+=e.w;
    }}
    finish(g,r); return r;
}
inline Graph randomGraph(int n,int percent,unsigned seed) {
    Graph g(n); std::mt19937 rng(seed);
    // Цепь гарантирует связность; остальные пары добавляются с данной вероятностью.
    for(int u=0;u<n;++u) for(int v=u+1;v<n;++v)
        if(v==u+1 || rng()%100<static_cast<unsigned>(percent))
            g.add(u,v,(1+rng()%10000)/100.0);
    return g;
}
}
```

### main.cpp

```cpp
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
```

### tests.cpp

```cpp
#include "mst.hpp"
#include <iostream>
#include <limits>
using namespace lab13;
namespace {
void require(bool ok) {if(!ok) throw std::runtime_error("Test failed");}
// Независимая проверка минимальности: каждое нетривиальное ребро графа
// не легче максимального ребра на пути в построенном лесу (свойство цикла).
void verify(const Graph& g,const Result& r) {
    std::vector<std::vector<std::pair<int,double>>> tree(g.n);
    DSU d(g.n); double sum=0;
    for(int id:r.chosen) {
        require(id>=0 && id<static_cast<int>(g.edges.size()));auto e=g.edges[id];
        require(d.unite(e.u,e.v));sum+=e.w;
        tree[e.u].push_back({e.v,e.w});tree[e.v].push_back({e.u,e.w});
    }
    require(std::abs(sum-r.weight)<1e-6);
    require(r.chosen.size()+r.components.size()==static_cast<std::size_t>(g.n));
    std::vector<bool> seen(g.n,false);
    for(auto c:r.components) {require(!c.empty()); for(int u:c) {
        require(u>=0 && u<g.n && !seen[u]);seen[u]=true; require(d.find(u)==d.find(c[0]));
    }}
    for(bool b:seen) require(b);
    for(int s=0;s<g.n;++s) {
        std::vector<bool> visited(g.n,false);
        std::vector<double> mx(g.n,-std::numeric_limits<double>::infinity());
        std::vector<int> stack{s};visited[s]=true;
        while(!stack.empty()) {int u=stack.back();stack.pop_back();for(auto [v,w]:tree[u]) if(!visited[v]) {
            visited[v]=true;mx[v]=std::max(mx[u],w);stack.push_back(v);
        }}
        for(auto e:g.edges) if(e.u==s && e.v!=s) require(visited[e.v] && e.w+1e-9>=mx[e.v]);
    }
}
// Для маленьких графов перебираем все подмножества рёбер как независимый эталон.
double brute(const Graph& g) {
    double best=std::numeric_limits<double>::infinity();
    for(unsigned mask=0;mask<(1U<<g.edges.size());++mask) {
        DSU d(g.n);int count=0;double sum=0;bool valid=true;
        for(unsigned i=0;i<g.edges.size();++i) if(mask&(1U<<i)) {
            auto e=g.edges[i];if(!d.unite(e.u,e.v)) {valid=false;break;}++count;sum+=e.w;
        }
        if(valid && count==g.n-1) best=std::min(best,sum);
    }
    return best;
}
template<class F> void rejects(F action) {bool caught=false;try{action();}catch(const std::exception&){caught=true;}require(caught);}
}
// Сравниваем все старты Прима с Краскалом и точным перебором.
void runTests() {
    Graph empty(0);verify(empty,prim(empty,0));verify(empty,kruskal(empty));
    Graph one(1);one.add(0,0,-5);verify(one,prim(one,0));verify(one,kruskal(one));
    rejects([]{Graph bad(-1);});rejects([]{Graph bad(2001);});
    rejects([&]{one.add(0,1,1);});rejects([&]{one.add(0,0,std::numeric_limits<double>::infinity());});
    rejects([&]{prim(one,1);});
    std::mt19937 rng(1308);
    for(int test=0;test<200;++test) {
        int n=1+rng()%5;Graph g(n);
        for(int i=0;i<9;++i) g.add(rng()%n,rng()%n,(static_cast<int>(rng()%81)-40)/4.0);
        auto k=kruskal(g);verify(g,k);
        for(int s=0;s<n;++s) {auto p=prim(g,s);verify(g,p);require(std::abs(p.weight-k.weight)<1e-8);}
        double best=brute(g);
        if(k.components.size()==1) require(std::abs(k.weight-best)<1e-8);
        else require(std::isinf(best));
    }
    // На больших графах проверяем сертификат минимальности по свойству цикла.
    for(int n:{50,100,200}) for(int den:{20,60,90}) {
        auto g=randomGraph(n,den,1308+n+den);verify(g,prim(g,n-1));verify(g,kruskal(g));
    }
    Graph large(2000);for(int u=0;u<1999;++u) large.add(u,u+1,1e9);
    require(prim(large,1999).weight==1999000000000.0);require(kruskal(large).weight==1999000000000.0);
    std::cout<<"TESTS PASSED: 200 random multigraphs, all Prim starts, exhaustive subsets\n"
             <<"Cycle-property certificates; 9 larger graphs; V=2000 large sums\n"
             <<"Empty/single/loops/parallel/zero/negative/fractional/disconnected/bounds\n";
}
```

### test_cli.py

```python
"""Проверка консольного интерфейса: python test_cli.py путь_к_программе."""
import subprocess
import sys

exe = sys.argv[1]
# Каждый сценарий задаёт ввод, ожидаемый код завершения и фрагмент результата.
cases = [
    ('empty', '0 0\n', 0, 'Empty network'),
    ('single', '1 0\n0\n', 0, 'Components: 1'),
    ('fractional', '3 2\n0 1 1.25\n1 2 0.75\n2\n', 0, 'weight=2.000'),
    ('disconnected', '3 1\n0 1 2\n0\n', 0, 'Components: 2'),
    ('zero negative', '3 2\n0 1 0\n1 2 -2.5\n0\n', 0, 'weight=-2.500'),
    ('size', '-1 0\n', 1, 'V must be'),
    ('count', '2 -1\n', 1, 'E must be'),
    ('index', '2 1\n0 2 1\n0\n', 1, 'Invalid vertex'),
    ('weight', '2 1\n0 1 1000000001\n0\n', 1, 'Invalid weight'),
    ('nonfinite', '2 1\n0 1 nan\n0\n', 1, 'Error:'),
    ('start', '1 0\n1\n', 1, 'Invalid vertex'),
    ('missing', '2 1\n', 1, 'Unexpected EOF'),
    ('extra field', '2 0 x\n', 1, 'Extra fields'),
]
# Запускаем программу отдельным процессом и проверяем также сообщения об ошибках.
for name, data, code, fragment in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True, capture_output=True)
    if p.returncode != code or fragment not in p.stdout+p.stderr:
        raise RuntimeError((name, p.returncode, p.stdout, p.stderr))
    print('PASS:', name)
p = subprocess.run([exe, '--unknown'], capture_output=True)
if p.returncode != 1:
    raise RuntimeError('unknown mode')
print('CLI: 14/14 PASSED')
```

## 5 Результаты работы

### Соединение городов

| Дорога | Стоимость |
| --- | --- |
| B−C | 2 |
| B−D | 2 |
| A−C | 3 |
| C−E | 3 |
| E−F | 5 |
| **Итого** | **15** |

Прим со стартом D добавляет B−D, B−C, A−C, C−E, E−F. Краскал начинает с B−C, B−D. Оба алгоритма выбрали пять дорог и связали шесть городов с весом 15. В примере методических указаний указан итог 16, однако сумма перечисленных там же рёбер равна 15. Программа использует правильную сумму.

![Вывод задачи о дорогах](screenshots/network.png)

### Вещественные веса

Для рёбер 0−1 (1.25), 0−2 (2.50), 1−2 (0.75), 1−3 (3.10), 2−3 (1.20), старт 2, оба алгоритма выбирают 1−2, 2−3, 0−1. Стоимость 0.75+1.20+1.25=3.20.

![Остов с дробными весами](screenshots/fractional.png)

### Несвязный граф

В сети из шести городов есть дороги 0−1 (1.25), 1−2 (−0.50), 3−4 (2.75). Получены компоненты {0,1,2}, {3,4}, {5}. Соединить все города имеющимися дорогами невозможно. Минимальный лес содержит три ребра стоимости 3.50; изолированный город 5 также выводится. Отрицательный вес допустим для алгоритмов MST.

![Компоненты и минимальный лес](screenshots/disconnected.png)

### Проверки

Сборка Zig C++ 0.13.0 (Clang), C++17, -O2 -Wall -Wextra -pedantic завершилась без предупреждений. Проверены 200 случайных мультиграфов на 1..5 вершинах с девятью рёбрами и весами, кратными 0.25, от −10 до 10. Для каждого графа перебраны все 512 наборов рёбер, а Прим запущен из каждой вершины. Проверяется стоимость MST или отсутствие связного остова, совпадение весов лесов обоих алгоритмов.

Дополнительный сертификат проверяет отсутствие циклов, сумму выбранных рёбер, покрытие всех вершин и свойство минимальности: любое ребро исходного графа не легче самого тяжёлого ребра пути между его концами в выбранном лесу. Проверены девять больших графов (V=50,100,200), цепь V=2000 с весом 1999000000000, петли, параллельные дороги, нулевые, отрицательные и дробные веса, пустой граф и неверные аргументы. Консольные тесты содержат 14 сценариев, все прошли. Проверки не отключаются при NDEBUG.

![Результаты тестов](screenshots/tests.png)

## 6 Анализ сложности

| Операция | Время | Дополнительная память |
| --- | --- | --- |
| Прим, очередь всех кандидатов | O(V+E log(E+1)) | O(V+E) |
| Прим на простом графе | O((V+E) log V) | O(V+E) |
| Краскал | O(V+E log(E+1)) | O(V+E) |
| Операция DSU, амортизированно | O(α(V)) | O(V) на структуру |
| Вывод компонент через finish | O((V+E) α(V)+V log V), верхняя оценка | O(V) |
| Хранение графа | — | O(V+E) |

Очередь Прима может содержать O(E) записей; для простого графа E≤V(V−1)/2 и log E=O(log V), что даёт требуемую оценку. При произвольном числе параллельных рёбер корректнее писать оценку через log E. finish объединяет только выбранные рёбра (не более V−1); сортировка компонент добавляет не более O(V log V). С учётом finish верхняя оценка полного вызова O(V log V+E log(E+1)); для связного графа это не меняет привычные оценки. Матричный Прим требует O(V²) времени и O(V²) памяти графа, поэтому на плотных графах может быть выгоднее реализованного варианта с очередью.

## 7 Сравнение производительности

Среда: Windows x64, Zig C++ 0.13.0, оптимизация -O2. Для V=50,100,200 рассмотрены параметры вероятности дополнительных рёбер 20%, 60%, 90%. Цепь соседних вершин всегда включается для связности, поэтому фактическая плотность немного отличается от параметра. Для каждой другой пары используется mt19937()%100, веса (1+mt19937()%10000)/100, seed=1308+V+параметр. Генерация исключена из замера.

steady_clock измеряет микросекунды. После прогрева выполнены семь серий по 20 запусков, приведена медиана среднего времени запуска в серии. Измеряется полный вызов с выделением памяти, сортировкой у Краскала, построением списка рёбер и компонент, без печати и тестирования. Результат потребляется volatile-переменной. На обоих алгоритмах используется один и тот же неизменяемый граф; старт Прима 0. До измерения проверяется совпадение весов.

| V | Параметр, % | E | Фактическая плотность, % | Прим, мкс | Краскал, мкс |
| --- | --- | --- | --- | --- | --- |
| 50 | 20 | 283 | 23.10 | 9.265 | 7.250 |
| 50 | 60 | 712 | 58.12 | 29.680 | 23.865 |
| 50 | 90 | 1113 | 90.86 | 62.730 | 54.280 |
| 100 | 20 | 1091 | 22.04 | 61.960 | 54.325 |
| 100 | 60 | 3061 | 61.84 | 346.210 | 223.560 |
| 100 | 90 | 4432 | 89.54 | 610.680 | 395.915 |
| 200 | 20 | 4141 | 20.81 | 477.545 | 351.875 |
| 200 | 60 | 12121 | 60.91 | 2164.710 | 1399.345 |
| 200 | 90 | 17921 | 90.06 | 2780.600 | 2049.160 |

![Вывод измерений](screenshots/benchmark.png)

В этом эксперименте Краскал быстрее реализованного Прима на всех девяти наборах. Прим помещает в очередь множество конкурирующих рёбер, большая часть которых позднее отбрасывается, а Краскал сортирует компактный массив индексов. Оба варианта замедляются с увеличением числа вершин и плотности. Это результат конкретных реализаций и среды, а не универсальное превосходство Краскала: Прим с матрицей или с уменьшением ключа имеет другие накладные расходы. Указанные 20% при растущем V всё ещё означают E=Θ(V²), а не асимптотически разреженный класс E=O(V).

## 8 Ответы на контрольные вопросы

1. **Что такое MST?** Остовное дерево связного неориентированного графа с минимальной суммой весов рёбер.
2. **Свойства MST.** Все вершины, V−1 рёбер, связность, отсутствие циклов, минимальный вес. Различные веса гарантируют единственность. Применяются свойства разреза и цикла с оговоркой о равных весах.
3. **Идея Прима.** Наращивать дерево, добавляя минимальное ребро из дерева к новой вершине.
4. **Прим на матрице.** O(V²) времени: V раз ищется минимум и просматривается строка.
5. **Прим с очередью.** На простом графе O((V+E) log V). В данной реализации с очередью рёбер и мультиграфом O(V+E log(E+1)) для основного поиска.
6. **Идея Краскала.** Перебирать рёбра в порядке возрастания веса и добавлять те, которые соединяют разные компоненты.
7. **DSU.** Система непересекающихся множеств. find определяет компоненту, unite объединяет компоненты, тем самым позволяет обнаруживать замыкание цикла.
8. **Сложность Краскала.** O(E log E) на сортировку при E≥2, плюс O(V+E α(V)) на DSU. Полная верхняя оценка с формированием вывода компонент приведена в разделе 6.
9. **Когда Прим эффективнее?** Матричная версия удобна на плотном графе: O(V²), без сортировки всех рёбер. На графах, заданных списками, очередь позволяет обрабатывать соседей по мере роста дерева.
10. **Когда Краскал эффективнее?** Когда рёбер немного, вход уже дан списком или нужен минимальный лес. Сортировка и DSU имеют небольшие практические расходы, но выбор зависит от реализации.
11. **Как проверить минимальность?** Проверить, что это связный остов без циклов, и для каждого ребра вне дерева убедиться: оно не легче максимального ребра на пути между его концами. Иначе замена уменьшает сумму. Для малых графов можно перебрать все остовные деревья.
12. **Несвязный граф.** Единого MST нет. Прим надо перезапускать в непосещённых компонентах, Краскал естественно выдаёт минимальный лес. Следует сообщить компоненты и невозможность соединения всей сети.
13. **Максимальный остов.** Прим выбирает наибольшее ребро разреза, Краскал сортирует по убыванию; проверки циклов сохраняются.
14. **Применения.** Проектирование кабельных и дорожных сетей, электроснабжение, кластеризация, приближённые алгоритмы. Модель MST не учитывает резервирование, пропускную способность и ограничения маршрутов, если они не заданы отдельно.
15. **Второй минимальный вес.** Построить MST и рассмотреть добавление каждого ребра вне него: образуется цикл. Для другого остова минимальной стоимости удалить самое тяжёлое ребро этого цикла. Если требуется строго больший вес, среди удаляемых рёбер выбирать максимальное с весом строго меньше добавленного; при равенствах для этого могут понадобиться два различных максимума на пути. Взять минимальную допустимую увеличенную сумму. Другой остов может иметь тот же вес; строго второй больший вес или вообще другой остов могут отсутствовать.

## 9 Выводы

Выполнены обе части варианта 8 и задача прокладки дорог. Прим учитывает заданный старт, Краскал использует DSU и дробные веса. Для несвязной сети выдаются минимальный лес и все компоненты, включая изолированные города. Тесты с полным перебором и проверкой свойства цикла подтверждают минимальность. Для примера городов минимальная стоимость равна 15; для дробного примера - 3.20. Замеры показывают преимущества Краскала в выбранной реализации и рост затрат обоих методов с числом рёбер.

## 10 Репозиторий и запуск

[Лабораторная работа №13 на GitHub](https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab13)

Из папки lab13:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab13.exe
.\lab13.exe
.\lab13.exe --test
.\lab13.exe --benchmark
.\lab13.exe --interactive
python test_cli.py .\lab13.exe
```

Без параметров или с --demo выполняются тесты, демонстрации и замеры. Другие режимы запускают соответствующую часть отдельно. Программе нужен компилятор C++17, консольным тестам - Python 3 без сторонних пакетов. Сдаваемый комплект: README.md, mst.hpp, main.cpp, tests.cpp, test_cli.py и screenshots/. Исполняемые файлы в комплект не входят.
