#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 2D Fenwick tree: point add + rectangle sum. 1-indexed. O(log n * log m) per op.
struct Fenwick2D {
    int n, m;
    vector<vector<ll>> f;
    Fenwick2D(int n, int m) : n(n), m(m), f(n + 1, vector<ll>(m + 1)) {}
    void add(int x, int y, ll v) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j) f[i][j] += v;
    }
    ll sum(int x, int y) {                          // prefix [1..x] x [1..y]
        ll s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) s += f[i][j];
        return s;
    }
    ll sum(int x1, int y1, int x2, int y2) {        // [x1..x2] x [y1..y2] inclusive
        return sum(x2, y2) - sum(x1 - 1, y2) - sum(x2, y1 - 1) + sum(x1 - 1, y1 - 1);
    }
};
