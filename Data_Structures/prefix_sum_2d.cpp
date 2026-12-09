#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 2D prefix sums. Build O(n*m), rectangle sum O(1). sum() is inclusive.
struct PrefixSum2D {
    int n, m;
    vector<vector<ll>> p;
    PrefixSum2D(const vector<vector<ll>>& a)
            : n((int)a.size()), m((int)a[0].size()), p(n + 1, vector<ll>(m + 1)) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                p[i + 1][j + 1] = a[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
    }
    ll sum(int r1, int c1, int r2, int c2) {   // [r1..r2] x [c1..c2] inclusive
        return p[r2 + 1][c2 + 1] - p[r1][c2 + 1] - p[r2 + 1][c1] + p[r1][c1];
    }
};
