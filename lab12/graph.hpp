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
