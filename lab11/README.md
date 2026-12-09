# Лабораторная работа №11

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 11

Представление графов. DFS и BFS

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Изучить матрицу и список смежности, реализовать обходы DFS и BFS и применить их для поиска путей и компонент связности. Для варианта 8 реализовать ориентированный взвешенный граф в виде матрицы смежности и найти расстояние между двумя вершинами. Сравнить сложность операций при разных представлениях графа.

## 2 Теоретическая часть

### 2.1 Основные понятия

Граф G = (V, E) состоит из множества вершин и множества рёбер. Далее V и E в оценках обозначают число вершин и дуг. В ориентированном графе дуга (u, v) разрешает переход из u в v; обратный переход требует отдельной дуги. Взвешенная дуга имеет числовую стоимость w(u, v). Путь следует направлениям дуг. Его длина может означать число дуг или сумму весов: эти величины различаются.

Исходящая степень вершины - количество выходящих дуг, входящая - количество входящих. Петля ведёт из вершины в неё же. Цикл является замкнутым путём. Простой путь не повторяет вершины. В графе без параллельных дуг одна пара (u, v) хранит не более одного веса.

### 2.2 Представление графа

Матрица смежности - квадратная таблица V × V. Ячейка A[u][v] содержит вес дуги или отдельный признак её отсутствия. Для ориентированного графа симметрия матрицы не требуется. Нулевой вес допустим, поэтому ноль нельзя использовать как признак отсутствующей дуги. В программе используется `optional<long long>`: nullopt означает отсутствие, значение 0 - существующую дугу нулевого веса.

Список смежности хранит для каждой вершины набор пар (сосед, вес). Он экономнее на разреженных графах и позволяет перебирать только существующие дуги. Матрица удобна для прямой проверки любой пары вершин и плотных графов.

| Операция | Матрица | Список на основе vector |
| --- | --- | --- |
| Память | Θ(V²) | Θ(V + E) |
| Создание пустого графа | Θ(V²) | Θ(V) |
| Проверка дуги, чтение веса | O(1) | O(deg⁺(u)) |
| Добавление без проверки повтора | O(1) | O(1) амортизированно |
| Замена веса или вставка с проверкой повтора | O(1) | O(deg⁺(u)) |
| Удаление дуги | O(1) | O(deg⁺(u)) |
| Перебор исходящих соседей | Θ(V) | Θ(deg⁺(u)) |
| Полный DFS или BFS | O(V²) | O(V + E) |

Для списка оценки зависят от контейнера. Здесь сравнивается обычный vector соседей с линейным поиском, без хеш-индекса. Построение матрицы из E входных дуг требует Θ(V² + E), включая инициализацию.

### 2.3 Поиск в глубину

DFS отмечает текущую вершину, затем рекурсивно исследует каждого ещё не посещённого исходящего соседа. После завершения ветви управление возвращается к предыдущей вершине. Пометка перед спуском предотвращает зацикливание на циклах и петлях. Соседи рассматриваются по возрастанию номера, поэтому результат детерминирован.

Итеративный DFS хранит явный стек кадров (вершина, индекс следующего соседа). Это воспроизводит действия рекурсивного вызова и даёт тот же порядок обхода. Индекс строки сохраняется в кадре, поэтому при возврате строка не просматривается заново с начала. DFS применяется для достижимости, компонент, циклов и топологической сортировки; первый найденный им путь не обязан быть кратчайшим.

### 2.4 Поиск в ширину и восстановление пути

BFS использует очередь FIFO. Старт получает расстояние 0, остальные вершины - -1. При первом обнаружении соседа v сохраняются distance[v] = distance[u] + 1 и parent[v] = u. Вершина отмечается сразу при постановке в очередь и попадает туда не более одного раза. Обработка по слоям гарантирует минимум числа дуг. Путь восстанавливается по parent от цели к старту и разворачивается.

Для недостижимой цели возвращаются расстояние -1 и пустой путь. При start = end путь состоит из одной вершины, расстояние равно 0, даже если есть петля. BFS игнорирует веса. Его ответ минимален по сумме весов только при одинаковых положительных весах (при равных нулевых все пути имеют одинаковую стоимость). Для произвольных неотрицательных весов дополнительно реализован алгоритм Дейкстры: на каждом шаге выбирается незафиксированная вершина с минимальной текущей оценкой и релаксируются её исходящие дуги.

### 2.5 Компоненты ориентированного графа

Слабая компонента связности - компонента после игнорирования направлений: при обходе проверяется A[u][v] или A[v][u]. Сильная компонента - максимальная группа взаимно достижимых вершин. Для неё используется алгоритм Косарайю: DFS записывает вершины в порядке завершения, затем DFS по транспонированному графу обрабатывает обратный порядок. Транспонирование выполняется обращением к A[v][u] без создания второй матрицы.

Обычный запуск направленного DFS из каждой непосещённой вершины не является алгоритмом выделения сильных компонент: односторонняя достижимость не задаёт взаимность. Для выполнения общей части выведены оба корректных вида компонент.

## 3 Постановка задачи и формат данных

**Вариант 8.** Часть 1 - матрица смежности, ориентированный взвешенный граф. Часть 2 - рекурсивный DFS, BFS, расстояние между выбранной парой вершин. Часть 3 - построение графа по числу вершин и дуг, обходы из заданного старта, все компоненты связности, кратчайший путь BFS и наглядный вывод. Дополнительно выполнены итеративный DFS и поиск минимальной суммы весов.

Реализованы GraphMatrix, addEdge, removeEdge, edge, print, dfsRecursive, dfsIterative, bfs, distance, shortestPath, weakComponents, strongComponents, dijkstra. Структура графа реализована самостоятельно, стандартные контейнеры обслуживают матрицу, очередь, стек и результаты. Консольный вывод отделён от алгоритмов.

Вершины нумеруются от 0 до V-1. Поддерживаются 0 ≤ V ≤ 2000, веса - целые числа от 0 до 10⁹. Ограничение V сдерживает квадратичную память матрицы и глубину рекурсивного DFS. Отрицательные веса отклоняются, поскольку выбран дополнительный алгоритм Дейкстры. Сумма весов хранится в long long; стоимость простого пути не превышает 1999 × 10⁹. Петли допустимы. Повторный addEdge заменяет вес, удаление отсутствующей дуги возвращает false. Добавление u → v не создаёт v → u.

Без параметров программа запускает проверки и демонстрацию. Режим --test выполняет только проверки. Режим --interactive читает граф из стандартного ввода: первая строка V E, следующие E строк u v weight, последняя строка start end. Для V = 0 последняя строка не нужна. E - число входных записей; при повторах число различных дуг может быть меньше. Допускается 0 ≤ E ≤ V². Каждая строка должна содержать ровно указанное число целых полей. Некорректные индексы, веса, размеры, лишние поля и преждевременный конец ввода сообщаются как ошибки с кодом возврата 1; неверные параметры запуска - с кодом 2.

При пустом графе выводится сообщение об отсутствии стартовой вершины и пути, число компонент равно 0. Алгоритмы с заданным стартом при прямом вызове для пустого графа выбрасывают out_of_range. Количество вершин графа фиксируется конструктором.

## 4 Листинг программы с комментариями

Полные исходные тексты трёх файлов. Проверки используют исключения и действуют также при NDEBUG.

### graph.hpp

```cpp
#pragma once
#include <algorithm>
#include <functional>
#include <iomanip>
#include <limits>
#include <optional>
#include <ostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace lab11 {
using Weight = long long;
struct SearchResult {
    std::vector<int> order, distance, parent;
};
struct WeightedPath {
    Weight distance;
    std::vector<int> vertices;
};

// Ориентированный граф: nullopt означает отсутствие дуги, 0 - её вес.
class GraphMatrix {
    int n_;
    std::vector<std::vector<std::optional<Weight>>> a_;
    void check(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("Vertex outside [0,V)");
    }
    static int checkedSize(int n) {
        if (n < 0 || n > 2000) throw std::invalid_argument("V must be in [0,2000]");
        return n;
    }
    // Массив parent задаёт обратный путь; разворачиваем его от начала к концу.
    static std::vector<int> restore(int end, const std::vector<int>& parent) {
        std::vector<int> path;
        for (int v = end; v != -1; v = parent[v]) path.push_back(v);
        std::reverse(path.begin(), path.end());
        return path;
    }
public:
    explicit GraphMatrix(int n) : n_(checkedSize(n)), a_(n_,
        std::vector<std::optional<Weight>>(n_)) {}
    int size() const { return n_; }
    void addEdge(int u, int v, Weight w) {
        check(u); check(v);
        if (w < 0 || w > 1000000000LL)
            throw std::invalid_argument("Weight must be in [0,1000000000]");
        a_[u][v] = w; // Повторная дуга заменяет вес, обратная не добавляется.
    }
    bool removeEdge(int u, int v) {
        check(u); check(v);
        bool existed = a_[u][v].has_value();
        a_[u][v].reset();
        return existed;
    }
    std::optional<Weight> edge(int u, int v) const {
        check(u); check(v); return a_[u][v];
    }
    void print(std::ostream& out) const {
        out << "V=" << n_ << " ('.' = no arc; zero is a valid weight)\n";
        if (!n_) return;
        int width=std::max(3, static_cast<int>(std::to_string(n_-1).size())+1);
        for (const auto& row:a_) for (const auto& w:row)
            if (w) width=std::max(width,static_cast<int>(std::to_string(*w).size())+1);
        out << std::setw(5) << "";
        for (int v=0; v<n_; ++v) out << std::setw(width) << v;
        out << '\n';
        for (int u=0; u<n_; ++u) {
            out << std::setw(4) << u << ':';
            for (int v=0; v<n_; ++v) {
                if (a_[u][v]) out << std::setw(width) << *a_[u][v];
                else out << std::setw(width) << '.';
            }
            out << '\n';
        }
    }
    // Сразу отмечаем вершину и рекурсивно обходим её ещё не посещённых соседей.
    std::vector<int> dfsRecursive(int start) const {
        check(start);
        std::vector<bool> seen(n_, false);
        std::vector<int> order;
        std::function<void(int)> visit = [&](int u) {
            seen[u] = true; order.push_back(u);
            for (int v=0; v<n_; ++v)
                if (a_[u][v] && !seen[v]) visit(v);
        };
        visit(start);
        return order;
    }
    std::vector<int> dfsIterative(int start) const {
        check(start);
        std::vector<bool> seen(n_, false);
        std::vector<int> order{start};
        // Кадр хранит следующего соседа: точная имитация рекурсивного DFS.
        std::vector<std::pair<int,int>> stack{{start,0}};
        seen[start] = true;
        while (!stack.empty()) {
            int u = stack.back().first;
            int& next = stack.back().second;
            while (next < n_ && (!a_[u][next] || seen[next])) ++next;
            if (next == n_) { stack.pop_back(); continue; }
            int v = next++;
            seen[v] = true; order.push_back(v);
            stack.emplace_back(v,0);
        }
        return order;
    }
    // Очередь обрабатывает вершины слоями, поэтому расстояние измеряется числом дуг.
    SearchResult bfs(int start) const {
        check(start);
        SearchResult r{{},std::vector<int>(n_,-1),std::vector<int>(n_,-1)};
        std::queue<int> q;
        r.distance[start] = 0; q.push(start);
        while (!q.empty()) {
            int u=q.front(); q.pop(); r.order.push_back(u);
            for (int v=0; v<n_; ++v) {
                if (a_[u][v] && r.distance[v] == -1) {
                    // Отмечаем при добавлении в очередь, а не при извлечении.
                    r.distance[v] = r.distance[u]+1;
                    r.parent[v] = u; q.push(v);
                }
            }
        }
        return r;
    }
    int distance(int start, int end) const {
        check(end); return bfs(start).distance[end];
    }
    // Недостижимая цель даёт пустой путь, остальные пути восстанавливаем по BFS.
    std::vector<int> shortestPath(int start, int end) const {
        check(end);
        auto r=bfs(start);
        if (r.distance[end] == -1) return {};
        return restore(end,r.parent);
    }
    // Для слабой связности считаем смежными вершины при дуге любого направления.
    std::vector<std::vector<int>> weakComponents() const {
        std::vector<std::vector<int>> result;
        std::vector<bool> seen(n_,false);
        for (int s=0; s<n_; ++s) {
            if (seen[s]) continue;
            result.emplace_back();
            std::queue<int> q; q.push(s); seen[s]=true;
            while (!q.empty()) {
                int u=q.front(); q.pop(); result.back().push_back(u);
                for (int v=0; v<n_; ++v)
                    if ((a_[u][v] || a_[v][u]) && !seen[v]) {
                        seen[v]=true; q.push(v);
                    }
            }
            std::sort(result.back().begin(),result.back().end());
        }
        return result;
    }
    // Алгоритм Косарайю: порядок выхода DFS, затем обход транспонированного графа.
    std::vector<std::vector<int>> strongComponents() const {
        // Косарайю: времена выхода, затем DFS по транспонированной матрице.
        std::vector<bool> seen(n_,false);
        std::vector<int> finish;
        std::function<void(int)> first = [&](int u) {
            seen[u]=true;
            for (int v=0; v<n_; ++v) if (a_[u][v] && !seen[v]) first(v);
            finish.push_back(u);
        };
        for (int u=0; u<n_; ++u) if (!seen[u]) first(u);
        std::fill(seen.begin(),seen.end(),false);
        std::vector<std::vector<int>> result;
        std::function<void(int)> second = [&](int u) {
            seen[u]=true; result.back().push_back(u);
            for (int v=0; v<n_; ++v) if (a_[v][u] && !seen[v]) second(v);
        };
        for (auto it=finish.rbegin(); it!=finish.rend(); ++it) {
            if (seen[*it]) continue;
            result.emplace_back(); second(*it);
            std::sort(result.back().begin(),result.back().end());
        }
        std::sort(result.begin(),result.end());
        return result;
    }
    // Для матрицы выбираем ближайшую непосещённую вершину линейным поиском.
    std::optional<WeightedPath> dijkstra(int start, int end) const {
        check(start); check(end);
        const Weight inf=std::numeric_limits<Weight>::max();
        std::vector<Weight> dist(n_,inf);
        std::vector<int> parent(n_,-1);
        std::vector<bool> used(n_,false);
        dist[start]=0;
        for (int step=0; step<n_; ++step) {
            int u=-1;
            for (int v=0; v<n_; ++v)
                if (!used[v] && (u==-1 || dist[v]<dist[u])) u=v;
            if (u==-1 || dist[u]==inf) break;
            used[u]=true;
            if (u==end) break;
            // Релаксация заменяет расстояние и предка, только если найден более короткий путь.
            for (int v=0; v<n_; ++v)
                if (!used[v] && a_[u][v] && dist[u]+*a_[u][v]<dist[v]) {
                    dist[v]=dist[u]+*a_[u][v]; parent[v]=u;
                }
        }
        // V<=2000 и вес<=10^9: сумма помещается в Weight.
        if (dist[end]==inf) return std::nullopt;
        return WeightedPath{dist[end],restore(end,parent)};
    }
};
} // namespace lab11
```

### main.cpp

```cpp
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
```

### tests.cpp

```cpp
#include "graph.hpp"
#include <iostream>
#include <random>
#include <string>

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(std::string("Test failed: ")+message);
}
// Ошибка должна иметь ожидаемый тип, чтобы не скрыть другой дефект.
template<class Exception, class F> void rejects(F action) {
    bool caught=false;
    try { action(); } catch (const Exception&) { caught=true; }
    require(caught,"expected exception");
}
// Эталонные матрицы проверяют расстояния, достижимость и состав компонент.
void checkGraph(const lab11::GraphMatrix& g) {
    int n=g.size();
    const long long inf=1000000000000000LL;
    std::vector<std::vector<long long>> hops(n,std::vector<long long>(n,inf));
    auto weight=hops;
    std::vector<std::vector<bool>> weak(n,std::vector<bool>(n,false));
    for (int u=0; u<n; ++u) {
        hops[u][u]=weight[u][u]=0; weak[u][u]=true;
        for (int v=0; v<n; ++v) {
            auto w=g.edge(u,v);
            if (w) {
                hops[u][v]=std::min(hops[u][v],1LL);
                weight[u][v]=std::min(weight[u][v],*w);
                weak[u][v]=weak[v][u]=true;
            }
        }
    }
    // Независимый эталон: Флойд-Уоршелл и транзитивное замыкание.
    for (int k=0; k<n; ++k) for (int u=0; u<n; ++u) for (int v=0; v<n; ++v) {
        hops[u][v]=std::min(hops[u][v],hops[u][k]+hops[k][v]);
        weight[u][v]=std::min(weight[u][v],weight[u][k]+weight[k][v]);
        weak[u][v]=weak[u][v] || (weak[u][k] && weak[k][v]);
    }
    auto checkComponents=[&](const std::vector<std::vector<int>>& cs, bool strong) {
        std::vector<int> id(n,-1);
        for (std::size_t i=0; i<cs.size(); ++i) {
            require(!cs[i].empty(),"empty component");
            for (int v:cs[i]) {
                require(v>=0 && v<n && id[v]==-1,"component partition");
                id[v]=static_cast<int>(i);
            }
        }
        for (int u=0; u<n; ++u) {
            require(id[u]!=-1,"missing vertex");
            for (int v=0; v<n; ++v)
                require((id[u]==id[v])==(strong ? hops[u][v]<inf && hops[v][u]<inf : weak[u][v]),
                        "component equivalence");
        }
    };
    checkComponents(g.weakComponents(),false);
    checkComponents(g.strongComponents(),true);
    for (int s=0; s<n; ++s) {
        auto recursive=g.dfsRecursive(s), iterative=g.dfsIterative(s);
        auto b=g.bfs(s);
        require(recursive==iterative,"DFS orders differ");
        for (const auto& order:{recursive,b.order}) {
            std::vector<bool> seen(n,false);
            for (int v:order) { require(!seen[v],"duplicate visit"); seen[v]=true; }
            for (int v=0; v<n; ++v) require(seen[v]==(hops[s][v]<inf),"reachability");
        }
        for (std::size_t i=1; i<b.order.size(); ++i)
            require(b.distance[b.order[i-1]]<=b.distance[b.order[i]],"BFS layers");
        for (int t=0; t<n; ++t) {
            int expected=hops[s][t]==inf ? -1 : static_cast<int>(hops[s][t]);
            require(b.distance[t]==expected && g.distance(s,t)==expected,"BFS distance");
            auto p=g.shortestPath(s,t);
            auto w=g.dijkstra(s,t);
            require(p.empty()==(expected==-1),"unreachable BFS path");
            require(w.has_value()==(weight[s][t]<inf),"unreachable weighted path");
            auto validPath=[&](const std::vector<int>& path) {
                require(!path.empty() && path.front()==s && path.back()==t,"path endpoints");
                long long total=0;
                for (std::size_t i=1; i<path.size(); ++i) {
                    auto edge=g.edge(path[i-1],path[i]);
                    require(edge.has_value(),"path arc missing"); total+=*edge;
                }
                return total;
            };
            if (!p.empty()) {
                validPath(p);
                require(static_cast<int>(p.size())-1==expected,"path hop count");
            }
            if (w) require(validPath(w->vertices)==w->distance && w->distance==weight[s][t],
                           "weighted distance");
        }
    }
}
}
// Проверяем особые случаи и случайные графы с воспроизводимыми данными.
void runTests() {
    lab11::GraphMatrix empty(0);
    checkGraph(empty);
    rejects<std::out_of_range>([&]{ empty.bfs(0); });
    rejects<std::out_of_range>([&]{ empty.dfsRecursive(0); });
    rejects<std::out_of_range>([&]{ empty.dfsIterative(0); });
    rejects<std::out_of_range>([&]{ empty.shortestPath(0,0); });
    rejects<std::out_of_range>([&]{ empty.dijkstra(0,0); });
    rejects<std::invalid_argument>([]{ lab11::GraphMatrix g(-1); });
    rejects<std::invalid_argument>([]{ lab11::GraphMatrix g(2001); });
    lab11::GraphMatrix g(3);
    g.addEdge(0,1,0); require(g.edge(0,1)==0 && !g.edge(1,0),"zero/direction");
    g.addEdge(0,1,7); require(g.edge(0,1)==7,"replace");
    require(g.removeEdge(0,1) && !g.removeEdge(0,1),"remove");
    rejects<std::invalid_argument>([&]{ g.addEdge(0,1,-1); });
    rejects<std::invalid_argument>([&]{ g.addEdge(0,1,1000000001LL); });
    rejects<std::out_of_range>([&]{ g.addEdge(-1,0,1); });
    rejects<std::out_of_range>([&]{ g.removeEdge(0,3); });
    rejects<std::out_of_range>([&]{ g.distance(0,3); });
    require(!g.edge(0,1),"invalid operation changed graph");
    for (int n=0; n<=3; ++n) {
        const unsigned limit=1U<<(n*n);
        for (unsigned mask=0; mask<limit; ++mask) {
            lab11::GraphMatrix x(n);
            for (int u=0; u<n; ++u) for (int v=0; v<n; ++v)
                if (mask & (1U<<(u*n+v))) x.addEdge(u,v,(u+v)%3);
            checkGraph(x);
        }
    }
    std::mt19937 rng(1108);
    for (int test=0; test<150; ++test) {
        int n=1+static_cast<int>(rng()%12);
        lab11::GraphMatrix x(n);
        for (int step=0; step<100; ++step) {
            int u=static_cast<int>(rng()%n), v=static_cast<int>(rng()%n);
            if (rng()%3) x.addEdge(u,v,rng()%100); else x.removeEdge(u,v);
        }
        checkGraph(x);
    }
    lab11::GraphMatrix chain(2000);
    for (int v=0; v<1999; ++v) chain.addEdge(v,v+1,1000000000LL);
    require(chain.dfsRecursive(0)==chain.dfsIterative(0),"deep DFS");
    require(chain.distance(0,1999)==1999,"long chain");
    require(chain.dijkstra(0,1999)->distance==1999000000000LL,"large sum");
    require(chain.strongComponents().size()==2000 && chain.weakComponents().size()==1,
            "chain components");
    std::cout << "TESTS PASSED: empty/bounds/zero/loops/replace/remove;\n"
              << "531 exhaustive graphs (V=0..3), 150 random graphs, V=2000 chain;\n"
              << "DFS/BFS paths and distances, weak/strong components, Dijkstra vs Floyd.\n";
}
```

## 5 Результаты работы

### 5.1 Исходный граф

Демонстрационный граф содержит 8 вершин и 10 дуг. Начальная вершина 0, целевая 3. Дуги перечислены полностью:

| Из | В | Вес |
| --- | --- | --- |
| 0 | 1 | 9 |
| 0 | 2 | 1 |
| 1 | 3 | 9 |
| 2 | 4 | 1 |
| 3 | 1 | 2 |
| 4 | 3 | 1 |
| 4 | 5 | 0 |
| 5 | 2 | 3 |
| 6 | 7 | 4 |
| 7 | 6 | 4 |

![Схема ориентированного графа](screenshots/graph.png)

Рисунок 1 - Дуги, направления и веса исходного графа. Группа {6, 7} отделена от остальных вершин.

### 5.2 Обходы, компоненты и расстояния

| Операция | Результат |
| --- | --- |
| DFS рекурсивный из 0 | 0, 1, 3, 2, 4, 5 |
| DFS итеративный из 0 | 0, 1, 3, 2, 4, 5 |
| BFS из 0 | 0, 1, 2, 3, 4, 5 |
| Расстояния BFS до вершин 0..7 | 0, 1, 1, 2, 2, 3, -1, -1 |
| Слабые компоненты | {0, 1, 2, 3, 4, 5}; {6, 7} |
| Сильные компоненты | {0}; {1, 3}; {2, 4, 5}; {6, 7} |
| Кратчайший путь BFS 0 → 3 | 0 → 1 → 3, две дуги |
| Сумма весов пути BFS | 9 + 9 = 18 |
| Минимальный по весу путь 0 → 3 | 0 → 2 → 4 → 3 |
| Взвешенное расстояние | 1 + 1 + 1 = 3 |

![Матрица и результаты алгоритмов](screenshots/traversals.png)

Рисунок 2 - Вывод матрицы, обходов, компонент и обоих расстояний. Точка обозначает отсутствие дуги; 0 в строке 4, столбце 5 - существующую дугу нулевого веса.

Расстояние по варианту, рассчитанное BFS, равно 2 дугам. Различие сумм 18 и 3 показывает, почему при взвешенном графе нужно явно указывать смысл расстояния. Обе группы компонент являются разбиениями всех восьми вершин. Обходы из 0 посещают только шесть достижимых вершин.

### 5.3 Изменение графа и граничные случаи

Вес 0 → 1 заменён с 9 на 8, затем дуга удалена. Первое удаление вернуло true, повторное false. Обратная дуга 1 → 0 отсутствует. Цель 7 из 0 недостижима: distance = -1, путь пуст. Расстояние 3 → 3 равно 0. Пустой граф корректно печатается и содержит ноль компонент.

![Операции и пустой граф](screenshots/edges-empty.png)

Рисунок 3 - Фактический вывод изменения дуг и граничных случаев.

### 5.4 Пользовательский ввод

Пример графа с прямой дорогой веса 10 и более дешёвым путём через вершину 1:

```text
3 3
0 1 2
1 2 3
0 2 10
0 2
```

BFS выбирает 0 → 2, расстояние 1. Дейкстра выбирает 0 → 1 → 2, сумма 5. Слабая компонента одна, сильных три: обратных дуг нет.

![Режим пользовательского ввода](screenshots/interactive.png)

Рисунок 4 - Вывод программы с указанным входом в режиме --interactive.

## 6 Проверка корректности

Программа собрана Zig C++ 0.13.0 (Clang), C++17, с -O2 -Wall -Wextra -pedantic. Исходники работы компилируются без предупреждений. При первой сборке среды Zig выданы предупреждения о повторных объявлениях dllexport внутри поставляемой библиотеки libunwind; сборка завершилась успешно. Запущены полный демонстрационный режим, отдельный --test и проверки консольного ввода.

| Набор | Что проверено |
| --- | --- |
| Все 531 ориентированный граф с V от 0 до 3 | Все возможные сочетания дуг, включая петли; веса 0, 1, 2 |
| 150 случайных графов, seed 1108 | V от 1 до 12; по 100 добавлений, замен и удалений |
| Каждая пара вершин каждого малого графа | Расстояния BFS и Дейкстры против независимого Флойда-Уоршелла |
| Пути | Концы, наличие каждой дуги, число дуг, сумма весов |
| DFS и BFS | Достижимые множества, отсутствие повторных посещений, совпадение двух DFS, порядок слоёв BFS |
| Компоненты | Полнота разбиения, отсутствие повторов, взаимная достижимость для сильных, связность без направлений для слабых |
| Цепочка V = 2000, вес каждой дуги 10⁹ | Глубокий DFS, 1999 дуг, сумма 1999000000000, 2000 сильных и одна слабая компонента |
| Исключения и операции | Пустой граф, неверные размеры и индексы, недопустимые веса, нулевые веса, направленность, замена и повторное удаление |

Флойд-Уоршелл в тестах не использует очередь BFS или выбор минимума Дейкстры. Для числа дуг начальная стоимость каждой существующей дуги равна 1; для взвешенного эталона используется её настоящий вес. Слабые компоненты сверяются с транзитивным замыканием симметризованной матрицы. Это позволяет проверять ответы независимым алгоритмом. Рекурсивный DFS на цепочке из 2000 вершин прошёл на данной системе; доступный стек зависит от среды запуска.

![Результаты автоматических проверок](screenshots/tests.png)

Рисунок 5 - Успешное завершение автоматических проверок. Ниже приведён полный вывод демонстрационного запуска:

```text
TESTS PASSED: empty/bounds/zero/loops/replace/remove;
531 exhaustive graphs (V=0..3), 150 random graphs, V=2000 chain;
DFS/BFS paths and distances, weak/strong components, Dijkstra vs Floyd.
DEMO: DIRECTED WEIGHTED GRAPH
V=8 ('.' = no arc; zero is a valid weight)
       0  1  2  3  4  5  6  7
   0:  .  9  1  .  .  .  .  .
   1:  .  .  .  9  .  .  .  .
   2:  .  .  .  .  1  .  .  .
   3:  .  2  .  .  .  .  .  .
   4:  .  .  .  1  .  0  .  .
   5:  .  .  3  .  .  .  .  .
   6:  .  .  .  .  .  .  .  4
   7:  .  .  .  .  .  .  4  .
Start: 0; target: 3
DFS recursive: 0 1 3 2 4 5 
DFS iterative: 0 1 3 2 4 5 
BFS: 0 1 2 3 4 5 
BFS distances (-1 = unreachable): 0 1 1 2 2 3 -1 -1 
Weak components: 2
0 1 2 3 4 5 
6 7 
Strong components: 4
0 
1 3 
2 4 5 
6 7 
BFS path (minimum arcs): 0 1 3 
Distance in arcs: 2
Dijkstra path (minimum weight): 0 2 4 3 
Weighted distance: 3

EDGE OPERATIONS
Replace 0->1: 8
Remove 0->1: true
Remove again: false
Has 1->0: false

UNREACHABLE AND EMPTY GRAPH
Distance 0->7: -1
Path 0->7: (none)
Distance 3->3: 0
V=0 ('.' = no arc; zero is a valid weight)
Empty graph: 0 components; no start vertex or path.
```

## 7 Анализ сложности и сравнение представлений

R - число вершин, достижимых из выбранного старта. Даже при малом R массивы посещения и расстояний инициализируются для всех V. Каждая обработанная вершина матрицы просматривает V ячеек, поэтому одиночный DFS/BFS требует Θ(V + RV), в худшем случае Θ(V²). Результат занимает O(V), очередь BFS, рекурсивный стек DFS или стек кадров - O(V). Стек итеративного DFS хранит только активный путь, каждая вершина добавляется один раз.

| Операция реализации | Время в худшем случае | Дополнительная память без матрицы |
| --- | --- | --- |
| Создание GraphMatrix | Θ(V²) | O(1) сверх самой матрицы |
| Добавление, замена, удаление, чтение дуги | O(1) | O(1) |
| Печать матрицы | Θ(V²) ячеек | O(1) |
| DFS рекурсивный или итеративный | O(V²) | O(V) |
| BFS, distance | O(V²) | O(V) |
| shortestPath с BFS и восстановлением | O(V²) | O(V) |
| Слабые компоненты | O(V²), включая сортировку | O(V) |
| Сильные компоненты Косарайю | O(V²), включая сортировку | O(V) |
| Дейкстра без кучи | O(V²) | O(V) |

Сортировка вершин внутри компонент и списка сильных компонент обеспечивает устойчивый вывод. Суммарные расходы сортировки не превышают O(V log V), что не меняет квадратичную оценку матричных обходов. Восстановление пути занимает O(V), но публичный shortestPath сначала выполняет полный BFS. Дейкстра выбирает минимум линейным проходом: применение кучи не устранило бы необходимость просмотра строк матрицы.

Полная матрица занимает Θ(V²) объектов `optional<Weight>`, плюс O(V) объектов строк. Размер optional зависит от реализации стандартной библиотеки; он включает значение и признак наличия. Таблица ниже показывает число хранимых логических записей для разреженной цепочки и полного ориентированного графа без петель, а не измеренные байты или время:

| V | Ячеек матрицы | Дуг цепочки | Записей V + E списка для цепочки | Дуг полного графа без петель |
| --- | --- | --- | --- | --- |
| 100 | 10000 | 99 | 199 | 9900 |
| 1000 | 1000000 | 999 | 1999 | 999000 |
| 2000 | 4000000 | 1999 | 3999 | 3998000 |

Для цепочки список даёт линейные память и обход, матрица - квадратичные. Для плотного графа оба способа хранят Θ(V²) записей и полный обход требует Θ(V²), а матрица обеспечивает прямой доступ к любой паре. В данной работе выбранная по варианту матрица подходит для небольших графов и частых запросов наличия дуги. Практический расход памяти дополнительно зависит от ёмкости vector, выравнивания и размеров типов; таблица не подменяет эти расходы количеством байтов.

## 8 Ответы на контрольные вопросы

1. **Что такое граф и из чего он состоит?** Граф G = (V, E) состоит из вершин и соединяющих их рёбер. Для ориентированного графа рёбра являются упорядоченными парами - дугами; дополнительно могут храниться веса.

2. **Чем ориентированный граф отличается от неориентированного?** В ориентированном графе разрешено движение только по направлению дуги. В неориентированном ребро соединяет вершины в обе стороны, и его матрица симметрична.

3. **Что такое матрица смежности, её достоинства и недостатки?** Это таблица V × V с признаком дуги или весом. Она даёт O(1) доступ и изменение дуги, но занимает Θ(V²) памяти и требует Θ(V) на перебор соседей одной вершины.

4. **Что такое список смежности, его достоинства и недостатки?** Для каждой вершины хранится коллекция исходящих соседей и весов. Память Θ(V + E), перебор соседей пропорционален степени. Поиск и удаление произвольной дуги в обычном vector требуют линейного просмотра списка.

5. **Когда выбирать матрицу, а когда список?** Матрицу удобно использовать для плотного графа, небольшого V и большого количества проверок конкретных пар. Список выгоден для разреженных графов и алгоритмов, последовательно перебирающих существующие дуги.

6. **Какова сложность проверки наличия ребра?** В матрице O(1), в обычном списке O(deg⁺(u)). Для неориентированного графа используется обычная степень deg(u).

7. **Какова сложность перебора соседей?** В матрице Θ(V), в списке Θ(deg⁺(u)); просмотр пустого списка требует O(1) служебного времени.

8. **Что такое DFS и как он работает?** Поиск в глубину отмечает вершину и исследует очередную непосещённую ветвь до конца, затем возвращается. Использует стек вызовов или явный стек. Пометка не позволяет повторно углубляться в уже посещённую вершину.

9. **Какие задачи решает DFS?** Достижимость, поиск пути, компоненты связности, сильные компоненты, проверка циклов, топологическая сортировка DAG. Мосты и точки сочленения в неориентированном графе находятся с дополнительными временами входа и low-link.

10. **Что такое BFS и как он работает?** Поиск в ширину использует очередь FIFO, сначала обрабатывает старт, затем слой расстояния 1, слой 2 и далее. Вершина отмечается при постановке в очередь.

11. **Какие задачи решает BFS?** Минимум числа рёбер и восстановление соответствующего пути, достижимость, уровни, вершины на заданном расстоянии, компоненты неориентированного графа, проверка двудольности. Веса при обычном BFS не учитываются.

12. **Различие рекурсивного и итеративного DFS?** Первый использует стек вызовов среды, второй - собственный контейнер. Оба требуют O(V) памяти в худшем случае. Для совпадения порядка здесь каждый явный кадр запоминает следующего соседа. Простое помещение всех соседей в стек может дать другой корректный порядок.

13. **Почему BFS находит кратчайший путь, а DFS нет?** В невзвешенном графе очередь обрабатывает вершины по неубыванию числа рёбер от старта, поэтому первое обнаружение оптимально. DFS может сначала уйти по длинной ветви. На взвешенном графе BFS минимизирует число дуг, а для минимальной суммы неотрицательных весов используется Дейкстра.

14. **Как найти компоненты с помощью DFS?** В неориентированном графе запустить DFS из каждой ещё не посещённой вершины с общим массивом пометок; каждый запуск выделяет одну компоненту. В ориентированном графе для слабых компонент игнорируют направление, для сильных используют Косарайю или Тарьяна.

15. **Как проверить наличие цикла с помощью DFS?** В ориентированном графе используют три цвета: белый - не посещён, серый - активен в стеке, чёрный - завершён. Дуга в серую вершину означает цикл, в том числе петлю. В простом неориентированном графе ребро к посещённому соседу, отличному от родителя, означает цикл; для мультиграфа следует учитывать идентификатор ребра, чтобы не пропустить параллельные рёбра.

## 9 Выводы

Реализован вариант 8: ориентированный взвешенный граф с матрицей смежности, добавлением, заменой и удалением дуг. Выполнены рекурсивный и итеративный DFS, BFS, поиск расстояния в дугах и восстановление пути. Для направленного графа найдены слабые и сильные компоненты. Нулевые веса отделены от отсутствующих дуг. Дополнительный алгоритм Дейкстры показывает различие расстояния в дугах и суммы весов. Независимые проверки всех малых графов и случайных примеров подтвердили корректность результатов. Сравнение представлений показывает преимущество списков для разреженных графов и прямого матричного доступа для запросов отдельных пар.

## 10 Репозиторий и запуск

[Лабораторная работа №11 на GitHub](https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab11)

Сборка из папки lab11 компилятором с поддержкой C++17:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp tests.cpp -o lab11.exe
.\lab11.exe
.\lab11.exe --test
.\lab11.exe --interactive
```

Сначала выполните сборку; для собственного графа введите данные по формату раздела 3. Режим без параметров запускает встроенные тесты и демонстрацию, --interactive работает сразу с пользовательским вводом. Программе не нужны дополнительные входные файлы и сторонние библиотеки. В состав сдаваемой работы входят README.md, graph.hpp, main.cpp, tests.cpp и изображения в screenshots/.
