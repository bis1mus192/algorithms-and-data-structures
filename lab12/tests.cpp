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
