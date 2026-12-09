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
