#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Minimum s-t cut, after running max flow (e.g. Dinic). The s-side is exactly the set of
// vertices reachable from s using only edges with positive residual capacity.
// Works with any flow struct exposing n, adj (edge ids), and edges[id].to/.cap. O(V + E).
template<class F> vector<int> minCut(F& f, int s) {
    vector<int> res;
    vector<char> vis(f.n);
    queue<int> q; q.push(s); vis[s] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop(); res.push_back(u);
        for (int id : f.adj[u]) if (f.edges[id].cap > 0 && !vis[f.edges[id].to]) {
            vis[f.edges[id].to] = 1; q.push(f.edges[id].to);
        }
    }
    return res;
}
