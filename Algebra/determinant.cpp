#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

ll modpow(ll a, ll e) { ll r = 1; for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD; return r; }

// Determinant of an n x n matrix mod MOD. O(n^3), Gaussian elimination.
ll determinant(vector<vector<ll>> a) {
    int n = (int)a.size();
    ll det = 1;
    for (int i = 0; i < n; i++) {
        int piv = i;
        for (int j = i + 1; j < n; j++) if (a[j][i]) { piv = j; break; }
        if (!a[piv][i]) return 0;
        if (piv != i) { swap(a[piv], a[i]); det = (MOD - det) % MOD; }
        det = det * a[i][i] % MOD;
        ll inv = modpow(a[i][i], MOD - 2);
        for (int j = i + 1; j < n; j++) if (a[j][i]) {
            ll f = a[j][i] * inv % MOD;
            for (int k = i; k < n; k++) a[j][k] = (a[j][k] - f * a[i][k] % MOD + MOD) % MOD;
        }
    }
    return det;
}
