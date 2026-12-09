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
