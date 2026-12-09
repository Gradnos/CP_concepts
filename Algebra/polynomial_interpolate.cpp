#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

ll modpow(ll a, ll e) { ll r = 1; for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD; return r; }

// Lagrange interpolation: evaluate the unique (n-1)-degree polynomial through the points
// (x[i], y[i]) at a single X. O(n^2). x[i] must be distinct mod MOD.
ll lagrange(const vector<ll>& x, const vector<ll>& y, ll X) {
    int n = (int)x.size();
    ll res = 0;
    for (int i = 0; i < n; i++) {
        ll num = y[i], den = 1;
        for (int j = 0; j < n; j++) if (j != i) {
            num = num * ((X - x[j]) % MOD + MOD) % MOD;
            den = den * ((x[i] - x[j]) % MOD + MOD) % MOD;
        }
        res = (res + num * modpow(den, MOD - 2)) % MOD;
    }
    return res;
}
