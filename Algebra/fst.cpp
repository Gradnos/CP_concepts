#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

ll modpow(ll a, ll e) { ll r = 1; for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD; return r; }

// Fast subset transforms over masks of k bits, mod MOD.

// Zeta (sum over subsets): f[mask] = sum of g[sub] over all sub subset of mask. O(k 2^k).
void zeta(vector<ll>& f, int k) {
    for (int b = 0; b < k; b++)
        for (int mask = 0; mask < (1 << k); mask++)
            if (mask & (1 << b)) f[mask] = (f[mask] + f[mask ^ (1 << b)]) % MOD;
}
// Mobius (inverse of zeta). O(k 2^k).
void mobius(vector<ll>& f, int k) {
    for (int b = 0; b < k; b++)
        for (int mask = 0; mask < (1 << k); mask++)
            if (mask & (1 << b)) f[mask] = (f[mask] - f[mask ^ (1 << b)] + MOD) % MOD;
}
// OR convolution: c[mask] = sum_{i|j = mask} a[i] b[j]. O(k 2^k).
vector<ll> orConvolution(vector<ll> a, vector<ll> b, int k) {
    zeta(a, k); zeta(b, k);
    for (int mask = 0; mask < (1 << k); mask++) a[mask] = a[mask] * b[mask] % MOD;
    mobius(a, k);
    return a;
}
// XOR convolution (Walsh-Hadamard): c[mask] = sum_{i^j = mask} a[i] b[j]. O(k 2^k).
void fwtXor(vector<ll>& a, int k, bool inv) {
    const ll inv2 = modpow(2, MOD - 2);
    for (int len = 1; len < (1 << k); len <<= 1)
        for (int i = 0; i < (1 << k); i += len << 1)
            for (int j = 0; j < len; j++) {
                ll u = a[i + j], v = a[i + j + len];
                a[i + j] = (u + v) % MOD;
                a[i + j + len] = (u - v + MOD) % MOD;
                if (inv) { a[i + j] = a[i + j] * inv2 % MOD; a[i + j + len] = a[i + j + len] * inv2 % MOD; }
            }
}
vector<ll> xorConvolution(vector<ll> a, vector<ll> b, int k) {
    fwtXor(a, k, false); fwtXor(b, k, false);
    for (int mask = 0; mask < (1 << k); mask++) a[mask] = a[mask] * b[mask] % MOD;
    fwtXor(a, k, true);
    return a;
}
