#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <numeric>
#include <set>

using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

// Normalize edge so (u,v) and (v,u) are treated the same
pair<int, int> normalize(int a, int b) {
    return { min(a,b), max(a,b) };
}

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        if (rank[px] < rank[py]) swap(px, py);
        parent[py] = px;
        if (rank[px] == rank[py]) rank[px]++;
        return true;
    }
};

pair<int, set<pair<int, int>>> primMST(int N, vector<vector<pair<int, int>>>& adj) {
    vector<bool> inMST(N, false);
    vector<int> key(N, INT_MAX), parent(N, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    key[0] = 0;
    pq.push({ 0, 0 });

    int totalCost = 0;
    set<pair<int, int>> mstEdges;

    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;
        totalCost += w;

        if (parent[u] != -1)
            mstEdges.insert(normalize(parent[u], u));

        for (auto [v, weight] : adj[u]) {
            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
                pq.push({ key[v], v });
            }
        }
    }

    cout << "\n=== Prim's Algorithm ===\n";
    cout << "Edges in MST:\n";
    for (auto [u, v] : mstEdges)
        cout << u << " - " << v << "\n";
    cout << "Total cost: " << totalCost << "\n";

    return { totalCost, mstEdges };
}

pair<int, set<pair<int, int>>> kruskalMST(int N, vector<Edge>& edges) {
    sort(edges.begin(), edges.end());
    DSU dsu(N);
    int totalCost = 0;
    set<pair<int, int>> mstEdges;

    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mstEdges.insert(normalize(e.u, e.v));
            totalCost += e.w;
        }
    }

    cout << "\n=== Kruskal's Algorithm ===\n";
    cout << "Edges in MST (order selected):\n";
    for (auto [u, v] : mstEdges)
        cout << u << " - " << v << "\n";
    cout << "Total cost: " << totalCost << "\n";

    return { totalCost, mstEdges };
}

int main() {
    int N, E;
    cout << "Enter number of vertices (N) and edges (E): ";
    cin >> N >> E;

    vector<vector<pair<int, int>>> adj(N);
    vector<Edge> edges;

    cout << "Enter " << E << " edges (u v w):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({ v, w });
        adj[v].push_back({ u, w });
        edges.push_back({ u, v, w });
    }

    auto [primCost, primEdges] = primMST(N, adj);
    auto [kruskalCost, kruskalEdges] = kruskalMST(N, edges);

    // ========== Comparison (as required) ==========
    cout << "\n========== Comparison ==========\n";

    if (primCost == kruskalCost)
        cout << "MST costs are the SAME: " << primCost << "\n";
    else
        cout << "MST costs are DIFFERENT! Prim: " << primCost
        << " | Kruskal: " << kruskalCost << "\n";

    if (primEdges == kruskalEdges)
        cout << "The set of edges is IDENTICAL.\n";
    else
        cout << "The set of edges is DIFFERENT (but costs should still match).\n";

    return 0;
}