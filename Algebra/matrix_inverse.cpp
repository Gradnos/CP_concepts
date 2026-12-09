#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

ll modpow(ll a, ll e) { ll r = 1; for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD; return r; }

// Inverse of an n x n matrix mod MOD (Gauss-Jordan). Returns empty matrix if singular.
// O(n^3).
vector<vector<ll>> matrixInverse(vector<vector<ll>> a) {
    int n = (int)a.size();
    vector<vector<ll>> b(n, vector<ll>(n));
    for (int i = 0; i < n; i++) b[i][i] = 1;
    for (int i = 0; i < n; i++) {
        int piv = i;
        for (int j = i; j < n; j++) if (a[j][i]) { piv = j; break; }
        if (!a[piv][i]) return {};
        swap(a[piv], a[i]); swap(b[piv], b[i]);
        ll inv = modpow(a[i][i], MOD - 2);
        for (int k = 0; k < n; k++) a[i][k] = a[i][k] * inv % MOD, b[i][k] = b[i][k] * inv % MOD;
        for (int j = 0; j < n; j++) if (j != i && a[j][i]) {
            ll f = a[j][i];
            for (int k = 0; k < n; k++) {
                a[j][k] = (a[j][k] - f * a[i][k] % MOD + MOD) % MOD;
                b[j][k] = (b[j][k] - f * b[i][k] % MOD + MOD) % MOD;
            }
        }
    }
    return b;
}
