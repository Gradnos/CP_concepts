#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Heavy-light decomposition: a subtree is one contiguous range, a path is O(log n) ranges.
// path(u, v, f) calls f(l, r) on each [l, r) range in the base array (top-down).
// Subtree of v = [pos[v], pos[v] + siz[v]). Build O(n), path query O(log^2 n).
struct HLD {
    int n, tim = 0;
    vector<vector<int>> adj;
    vector<int> par, siz, depth, heavy, head, pos;
    HLD(const vector<vector<int>>& _adj, int root = 0) : n((int)_adj.size()), adj(_adj),
            par(n, -1), siz(n, 1), depth(n), heavy(n, -1), head(n), pos(n) {
        dfs(root); decompose(root, root);
    }
    void dfs(int v) {
        int mx = 0;
        for (int u : adj[v]) if (u != par[v]) {
            par[u] = v; depth[u] = depth[v] + 1;
            dfs(u); siz[v] += siz[u];
            if (siz[u] > mx) mx = siz[u], heavy[v] = u;
        }
    }
    void decompose(int v, int h) {
        head[v] = h; pos[v] = tim++;
        if (heavy[v] != -1) decompose(heavy[v], h);
        for (int u : adj[v]) if (u != par[v] && u != heavy[v]) decompose(u, u);
    }
    template<class F> void path(int u, int v, F f) {
        for (; head[u] != head[v]; v = par[head[v]]) {
            if (depth[head[u]] > depth[head[v]]) swap(u, v);
            f(pos[head[v]], pos[v] + 1);
        }
        if (depth[u] > depth[v]) swap(u, v);
        f(pos[u], pos[v] + 1);
    }
    int lca(int u, int v) {
        for (; head[u] != head[v]; v = par[head[v]])
            if (depth[head[u]] > depth[head[v]]) swap(u, v);
        return depth[u] < depth[v] ? u : v;
    }
};
