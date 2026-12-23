
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

// Dijkstra's Algorithm
void dijkstra(int V, vector<vector<pair<int, int>>>& adj,
    int src, int dest, int bu, int bv) {

    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);

    // Min-heap: {distance, node}
    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[src] = 0;
    pq.push({ 0, src });

    while (!pq.empty()) {

        auto [d, u] = pq.top();
        pq.pop();

        // Ignore outdated entries
        if (d > dist[u])
            continue;

        // Check neighboring vertices
        for (auto [v, w] : adj[u]) {

            // Skip blocked road in both directions
            if ((u == bu && v == bv) ||
                (u == bv && v == bu)) {
                continue;
            }

            // Relaxation
            if (dist[u] + w < dist[v]) {

                dist[v] = dist[u] + w;
                parent[v] = u;

                pq.push({ dist[v], v });
            }
        }
    }

    // Check if destination is reachable
    if (dist[dest] == INT_MAX) {
        cout << "\nNo route available" << endl;
        return;
    }

    cout << "\nShortest Travel Time: "
        << dist[dest] << " minutes" << endl;

    // Reconstruct route using parent array
    vector<int> path;

    for (int at = dest; at != -1; at = parent[at]) {
        path.push_back(at);
    }

    reverse(path.begin(), path.end());

    cout << "Route: ";

    for (int i = 0; i < path.size(); i++) {
        cout << path[i];

        if (i + 1 < path.size())
            cout << " -> ";
    }

    cout << endl;
}

int main() {

    int V, E;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    if (V <= 0 || E < 0) {
        cout << "Invalid graph size" << endl;
        return 0;
    }

    // Adjacency list
    vector<vector<pair<int, int>>> adj(V);

    cout << "Enter edges (u v weight):\n";

    for (int i = 0; i < E; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        if (u < 0 || u >= V || v < 0 || v >= V || w < 0) {
            cout << "Invalid edge input" << endl;
            return 0;
        }

        // Undirected graph
        adj[u].push_back({ v, w });
        adj[v].push_back({ u, w });
    }

    int src, dest;

    cout << "Enter source and destination: ";
    cin >> src >> dest;

    if (src < 0 || src >= V || dest < 0 || dest >= V) {
        cout << "Invalid source or destination" << endl;
        return 0;
    }

    // Optional bonus: Blocked road
    int bu, bv;

    cout << "Enter blocked road (u v), or -1 -1 for no blocked road: ";
    cin >> bu >> bv;

    if (!((bu == -1 && bv == -1) ||
        (bu >= 0 && bu < V && bv >= 0 && bv < V))) {
        cout << "Invalid blocked road" << endl;
        return 0;
    }

    dijkstra(V, adj, src, dest, bu, bv);

    return 0;
}
