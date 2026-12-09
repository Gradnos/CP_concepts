#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 4e18;

// Bellman-Ford shortest paths from src. Handles negative edges; detects negative cycles.
// dist[i] = shortest distance from src to i (INF if unreachable).
// Returns true if a negative cycle is reachable from src. O(V * E).
struct Edge { int u, v; ll w; };
bool bellmanFord(int n, int src, const vector<Edge>& edges, vector<ll>& dist) {
    dist.assign(n, INF);
    dist[src] = 0;
    for (int it = 0; it < n - 1; it++) {
        bool changed = false;
        for (auto& e : edges)
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
            }
        if (!changed) break;
    }
    for (auto& e : edges)
        if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) return true;   // negative cycle
    return false;
}
