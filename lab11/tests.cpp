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
