#include <bits/stdc++.h>
using namespace std;
#define vec vector
#define pb push_back

// Rollback DSU (union by size, no path compression): unite O(log n), rollback undoes to a snapshot.
// Named RollbackDSU to avoid clashing with the union-find DSU in dsu.cpp.
// The SegTree below answers offline "edge active on [l,r)" queries: ans[t] = #successful merges at time t.
struct RollbackDSU {
    vec<int> p, sz;
    vec<pair<int*, int>> hist;
    int cnt = 0;                       // # successful merges
    RollbackDSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int get(int x) { return p[x] == x ? x : get(p[x]); }
    void unite(int a, int b) {
        a = get(a), b = get(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        hist.pb({&cnt, cnt}); hist.pb({&sz[a], sz[a]}); hist.pb({&p[b], p[b]});
        cnt++, sz[a] += sz[b], p[b] = a;
    }
    int snap() { return (int)hist.size(); }
    void rollback(int s) { while ((int)hist.size() > s) *hist.back().first = hist.back().second, hist.pop_back(); }
};

struct SegTree {
    int n;
    vec<vec<pair<int, int>>> t;
    SegTree(int n) : n(n), t(4 * n) {}
    void add(int l, int r, pair<int, int> e) { add(l, r, e, 1, 0, n); }
    void add(int l, int r, pair<int, int> e, int v, int L, int R) {
        if (r <= L || R <= l) return;
        if (l <= L && R <= r) { t[v].pb(e); return; }
        int M = (L + R) / 2;
        add(l, r, e, 2 * v, L, M); add(l, r, e, 2 * v + 1, M, R);
    }
    void dfs(RollbackDSU& dsu, vec<int>& ans) { dfs(dsu, ans, 1, 0, n); }
    void dfs(RollbackDSU& dsu, vec<int>& ans, int v, int L, int R) {
        int s = dsu.snap();
        for (auto [a, b] : t[v]) dsu.unite(a, b);
        if (L + 1 == R) ans[L] = dsu.cnt;
        else { int M = (L + R) / 2; dfs(dsu, ans, 2 * v, L, M); dfs(dsu, ans, 2 * v + 1, M, R); }
        dsu.rollback(s);
    }
};
