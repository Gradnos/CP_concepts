#include "dinic_flow.cpp"
#include "min_cut.cpp"
using namespace std;
using ll = long long;

// Gomory-Hu tree: a tree on n vertices such that the min s-t cut between any pair equals
// the minimum edge weight on the tree path. tree[i] = {parent of i, weight}, tree[0] = {-1, -1}.
// edges are {u, v, capacity} of an undirected graph (each must be added both directions).
// O(n) max-flow computations.
vector<pair<int, ll>> gomoryHu(int n, const vector<array<ll, 3>>& edges) {
    vector<int> par(n, 0);
    vector<ll> w(n, -1);
    for (int s = 1; s < n; s++) {
        Dinic d(n);
        for (auto& e : edges) { d.addEdge(e[0], e[1], e[2]); d.addEdge(e[1], e[0], e[2]); }
        ll flow = d.maxFlow(s, par[s]);
        vector<int> side = minCut(d, s);
        vector<char> in(n);
        for (int v : side) in[v] = 1;
        for (int t = s + 1; t < n; t++) if (par[t] == par[s] && in[t]) par[t] = s;
        w[s] = flow;
    }
    vector<pair<int, ll>> tree(n);
    for (int i = 0; i < n; i++) tree[i] = {par[i], w[i]};
    tree[0] = {-1, -1};
    return tree;
}
