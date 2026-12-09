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
