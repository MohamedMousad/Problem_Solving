// ============================================================================
// Amazon OA & Coding Interview — Graph Templates (C++17, 0-indexed, Clean)
// Revised from: Problem_Solving/Templates, LeetCode-Solutions, CodeforcesSync
// Rules: No globals, no VLAs, no `#define int long long`, overflow-safe `ll`.
// ============================================================================

#include <algorithm>
#include <climits>
#include <deque>
#include <numeric>
#include <queue>
#include <string>
#include <tuple>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using ll = long long;
constexpr ll INF = LLONG_MAX / 4;

// ----------------------------------------------------------------------------
// 1. Grid / Multi-Source BFS (0-indexed)
// Replaces ad-hoc grid BFS in Rotting Oranges, 01 Matrix, Fire Again (35/C).
// ----------------------------------------------------------------------------
inline vector<vector<int>> multiSourceGridBFS(
    int rows, int cols,
    const vector<pair<int, int>>& sources,
    const vector<vector<int>>& grid,
    int blockedVal = -1) {
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    queue<pair<int, int>> q;
    for (auto [r, c] : sources) {
        if (r >= 0 && r < rows && c >= 0 && c < cols && grid[r][c] != blockedVal && dist[r][c] == -1) {
            dist[r][c] = 0;
            q.push({r, c});
        }
    }
    static constexpr int dr[4] = {-1, 1, 0, 0};
    static constexpr int dc[4] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid[nr][nc] == blockedVal || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return dist;
}

// ----------------------------------------------------------------------------
// 2. 0-1 BFS (Edge weights in {0, 1}) — O(V + E)
// Pattern from: Find a Safe Walk Through a Grid.cpp
// ----------------------------------------------------------------------------
inline vector<int> zeroOneBFS(int n, int src, const vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(n, INT_MAX);
    deque<int> dq;
    dist[src] = 0;
    dq.push_front(src);
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return dist;
}

// ----------------------------------------------------------------------------
// 3. Word-Transformation / Implicit BFS — O(N * L^2)
// Fixes O(N^2 * L) bottleneck in LeetCode Word Ladder.cpp.
// ----------------------------------------------------------------------------
inline int wordLadderBFS(const string& beginWord, const string& endWord, const vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if (!dict.count(endWord)) return 0;

    queue<pair<string, int>> q;
    q.push({beginWord, 1});
    dict.erase(beginWord);

    while (!q.empty()) {
        auto [word, steps] = q.front();
        q.pop();
        if (word == endWord) return steps;
        for (int i = 0; i < (int)word.size(); ++i) {
            char orig = word[i];
            for (char ch = 'a'; ch <= 'z'; ++ch) {
                if (ch == orig) continue;
                word[i] = ch;
                if (dict.count(word)) {
                    dict.erase(word);
                    q.push({word, steps + 1});
                }
            }
            word[i] = orig;
        }
    }
    return 0;
}

// ----------------------------------------------------------------------------
// 4. Dijkstra's Shortest Path (Non-negative weights, multi-source + path)
// Revises Templates/Graph Theory/dijkstra.cpp (fixes int overflow, stale check)
// and 20/C Dijkstra.cpp (fixes double-call & unreachable path bug).
// ----------------------------------------------------------------------------
struct DijkstraResult {
    vector<ll> dist;
    vector<int> parent;
};

inline DijkstraResult dijkstra(
    int n,
    const vector<int>& sources,
    const vector<vector<pair<int, ll>>>& adj) {
    vector<ll> dist(n, INF);
    vector<int> parent(n, -1);
    using P = pair<ll, int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    for (int s : sources) {
        if (s >= 0 && s < n && dist[s] > 0) {
            dist[s] = 0;
            pq.push({0, s});
        }
    }

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue; // Critical stale-entry guard
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, parent};
}

inline vector<int> reconstructPath(int target, const vector<int>& parent, const vector<ll>& dist) {
    if (target < 0 || target >= (int)dist.size() || dist[target] >= INF) return {};
    vector<int> path;
    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return path;
}

// ----------------------------------------------------------------------------
// 5. Bellman-Ford (Negative Weights / Cycle Detection + K-Stops Variant)
// Fixes Mousad templates/bellman.cpp (n-- mutation, missing cycle return).
// ----------------------------------------------------------------------------
inline pair<bool, vector<ll>> bellmanFord(
    int n, int src, const vector<tuple<int, int, ll>>& edges) {
    vector<ll> dist(n, INF);
    dist[src] = 0;

    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] < INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }
        if (!changed) break;
    }

    bool hasNegCycle = false;
    for (auto [u, v, w] : edges) {
        if (dist[u] < INF && dist[u] + w < dist[v]) {
            hasNegCycle = true;
            break;
        }
    }
    return {!hasNegCycle, dist};
}

// Amazon Classic: Cheapest Flights Within K Stops (at most K+1 edges)
inline ll shortestPathAtMostKEdges(
    int n, int src, int dst, int k, const vector<tuple<int, int, ll>>& edges) {
    vector<ll> dist(n, INF);
    dist[src] = 0;
    for (int step = 0; step <= k; ++step) {
        vector<ll> nextDist = dist; // Copy prevents chaining >1 edge in one round
        for (auto [u, v, w] : edges) {
            if (dist[u] < INF && dist[u] + w < nextDist[v]) {
                nextDist[v] = dist[u] + w;
            }
        }
        dist.swap(nextDist);
    }
    return dist[dst] >= INF ? -1 : dist[dst];
}

// ----------------------------------------------------------------------------
// 6. Floyd-Warshall (All-Pairs Shortest Path + Path Reconstruction)
// Fixes Mousad templates/floydWarshal.cpp (N=30 cap, missing nxt update,
// infinite loop on unreachable get_path).
// ----------------------------------------------------------------------------
struct FloydWarshall {
    int n;
    vector<vector<ll>> dist;
    vector<vector<int>> nxt;

    explicit FloydWarshall(int n)
        : n(n), dist(n, vector<ll>(n, INF)), nxt(n, vector<int>(n, -1)) {
        for (int i = 0; i < n; ++i) {
            dist[i][i] = 0;
            nxt[i][i] = i;
        }
    }

    void addEdge(int u, int v, ll w, bool undirected = true) {
        if (w < dist[u][v]) {
            dist[u][v] = w;
            nxt[u][v] = v;
        }
        if (undirected && w < dist[v][u]) {
            dist[v][u] = w;
            nxt[v][u] = u;
        }
    }

    void run() {
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                if (dist[i][k] >= INF) continue;
                for (int j = 0; j < n; ++j) {
                    if (dist[k][j] >= INF) continue;
                    ll nd = dist[i][k] + dist[k][j];
                    if (nd < dist[i][j]) {
                        dist[i][j] = nd;
                        nxt[i][j] = nxt[i][k];
                    }
                }
            }
        }
    }

    ll cost(int u, int v) const {
        return dist[u][v] >= INF ? -1 : dist[u][v];
    }

    vector<int> getPath(int u, int v) const {
        if (nxt[u][v] == -1) return {};
        vector<int> path = {u};
        while (u != v) {
            u = nxt[u][v];
            if (u == -1) return {};
            path.push_back(u);
        }
        return path;
    }
};

// ----------------------------------------------------------------------------
// 7. Topological Sort (Kahn's BFS + 3-Color DFS Cycle Check)
// Kahn's was missing from both Templates and LeetCode solutions.
// ----------------------------------------------------------------------------
inline vector<int> topoSortKahn(int n, const vector<vector<int>>& adj) {
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : adj[u]) ++indeg[v];
    }
    queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if ((int)order.size() != n) return {}; // Cycle detected
    return order;
}

inline bool hasCycleDirectedDFS(int n, const vector<vector<int>>& adj) {
    vector<int> state(n, 0); // 0 = unvisited, 1 = visiting, 2 = done
    auto dfs = [&](auto&& self, int u) -> bool {
        state[u] = 1;
        for (int v : adj[u]) {
            if (state[v] == 1) return true;
            if (state[v] == 0 && self(self, v)) return true;
        }
        state[u] = 2;
        return false;
    };
    for (int i = 0; i < n; ++i) {
        if (state[i] == 0 && dfs(dfs, i)) return true;
    }
    return false;
}

// ----------------------------------------------------------------------------
// 8. Bipartite Check (2-Coloring BFS)
// ----------------------------------------------------------------------------
inline bool isBipartite(int n, const vector<vector<int>>& adj) {
    vector<int> color(n, -1);
    queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (color[i] != -1) continue;
        color[i] = 0;
        q.push(i);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;
                }
            }
        }
    }
    return true;
}

// ----------------------------------------------------------------------------
// 9. Disjoint Set Union (DSU) & Generic Kruskal MST
// Revises Templates/Graph Theory/dsu.cpp (adds dynamic size, bool unite,
// components tracking) and replaces problem-specific Mousad templates/mst.cpp.
// ----------------------------------------------------------------------------
struct DSU {
    vector<int> parent, sz;
    int components;

    explicit DSU(int n) : parent(n), sz(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        --components;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
    int size(int x) { return sz[find(x)]; }
};

struct Edge {
    int u, v;
    ll w;
    bool operator<(const Edge& other) const { return w < other.w; }
};

// Returns {mst_weight, edges_used}. If disconnected, mst_weight == -1.
inline pair<ll, vector<Edge>> kruskalMST(int n, vector<Edge> edges) {
    if (n <= 1) return {0, {}};
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    ll totalWeight = 0;
    vector<Edge> chosen;
    chosen.reserve(n - 1);
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            totalWeight += e.w;
            chosen.push_back(e);
            if ((int)chosen.size() == n - 1) break;
        }
    }
    if (dsu.components != 1) return {-1, {}};
    return {totalWeight, chosen};
}

// ----------------------------------------------------------------------------
// 10. Tarjan's Bridges & Articulation Points (Undirected Graph)
// Missing from Templates; essential for Amazon "Critical Connections".
// Handles parallel edges cleanly via edge-ID tracking.
// ----------------------------------------------------------------------------
struct BridgesAndArticulation {
    int n;
    vector<vector<pair<int, int>>> adj; // {neighbor, edge_id}
    int edgeCount = 0;

    explicit BridgesAndArticulation(int n) : n(n), adj(n) {}

    void addEdge(int u, int v) {
        adj[u].push_back({v, edgeCount});
        adj[v].push_back({u, edgeCount});
        ++edgeCount;
    }

    pair<vector<pair<int, int>>, vector<int>> solve() const {
        vector<int> tin(n, -1), low(n, -1);
        vector<bool> isArt(n, false);
        vector<pair<int, int>> bridges;
        int timer = 0;

        auto dfs = [&](auto&& self, int u, int peid) -> void {
            tin[u] = low[u] = timer++;
            int children = 0;
            for (auto [v, eid] : adj[u]) {
                if (eid == peid) continue;
                if (tin[v] != -1) {
                    low[u] = min(low[u], tin[v]);
                } else {
                    ++children;
                    self(self, v, eid);
                    low[u] = min(low[u], low[v]);
                    if (low[v] > tin[u]) {
                        bridges.push_back({u, v});
                    }
                    if (peid != -1 && low[v] >= tin[u]) {
                        isArt[u] = true;
                    }
                }
            }
            if (peid == -1 && children > 1) {
                isArt[u] = true;
            }
        };

        for (int i = 0; i < n; ++i) {
            if (tin[i] == -1) dfs(dfs, i, -1);
        }

        vector<int> articulationPoints;
        for (int i = 0; i < n; ++i) {
            if (isArt[i]) articulationPoints.push_back(i);
        }
        return {bridges, articulationPoints};
    }
};

// ----------------------------------------------------------------------------
// 11. Tarjan's Strongly Connected Components (Directed Graph, 0-indexed)
// Revises Templates/Graph Theory/SCC (trajan).cpp (no globals, reusable).
// ----------------------------------------------------------------------------
inline pair<vector<int>, vector<vector<int>>> tarjanSCC(
    int n, const vector<vector<int>>& adj) {
    vector<int> tin(n, -1), low(n, -1), compId(n, -1);
    vector<bool> inStack(n, false);
    vector<int> st;
    vector<vector<int>> components;
    int timer = 0;

    auto dfs = [&](auto&& self, int u) -> void {
        tin[u] = low[u] = timer++;
        st.push_back(u);
        inStack[u] = true;
        for (int v : adj[u]) {
            if (tin[v] == -1) {
                self(self, v);
                low[u] = min(low[u], low[v]);
            } else if (inStack[v]) {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (low[u] == tin[u]) {
            vector<int> comp;
            int id = (int)components.size();
            while (true) {
                int x = st.back();
                st.pop_back();
                inStack[x] = false;
                compId[x] = id;
                comp.push_back(x);
                if (x == u) break;
            }
            components.push_back(move(comp));
        }
    };

    for (int i = 0; i < n; ++i) {
        if (tin[i] == -1) dfs(dfs, i);
    }
    return {compId, components};
}

// ----------------------------------------------------------------------------
// 12. Tree Utilities: Diameter (2-DFS) & Binary Lifting LCA
// Extracted standalone from CF 690/C2 & 607176/A / Centroid Decomposition.cpp.
// ----------------------------------------------------------------------------
inline pair<int, pair<int, int>> treeDiameter(int n, const vector<vector<int>>& adj) {
    if (n <= 1) return {0, {0, 0}};
    auto bfs = [&](int start) -> pair<int, int> {
        vector<int> dist(n, -1);
        queue<int> q;
        dist[start] = 0;
        q.push(start);
        int far = start;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            far = u;
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return {far, dist[far]};
    };
    auto [u, _] = bfs(0);
    auto [v, d] = bfs(u);
    return {d, {u, v}};
}

struct TreeLCA {
    int n, LOG;
    vector<int> depth;
    vector<vector<int>> up;

    TreeLCA(int n, const vector<vector<int>>& adj, int root = 0)
        : n(n), LOG(1), depth(n, 0) {
        while ((1 << LOG) <= n) ++LOG;
        up.assign(n, vector<int>(LOG, root));
        auto dfs = [&](auto&& self, int u, int p, int d) -> void {
            depth[u] = d;
            up[u][0] = p;
            for (int j = 1; j < LOG; ++j) {
                up[u][j] = up[up[u][j - 1]][j - 1];
            }
            for (int v : adj[u]) {
                if (v != p) self(self, v, u, d + 1);
            }
        };
        if (n > 0) dfs(dfs, root, root, 0);
    }

    int kthAncestor(int u, int k) const {
        if (k > depth[u]) return -1;
        for (int j = 0; j < LOG; ++j) {
            if (k & (1 << j)) u = up[u][j];
        }
        return u;
    }

    int lca(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);
        a = kthAncestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; --j) {
            if (up[a][j] != up[b][j]) {
                a = up[a][j];
                b = up[b][j];
            }
        }
        return up[a][0];
    }

    int dist(int a, int b) const {
        int c = lca(a, b);
        return depth[a] + depth[b] - 2 * depth[c];
    }
};
