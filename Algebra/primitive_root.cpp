#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll modpow128(ll a, ll e, ll mod) {
    ll r = 1;
    for (; e; e >>= 1, a = (__int128)a * a % mod) if (e & 1) r = (__int128)r * a % mod;
    return r;
}

// Primitive root modulo prime p: smallest g with order p-1 (generator of Z_p^*).
// O(sqrt(p) + log^2 p) — the sqrt is for factoring p-1.
ll primitiveRoot(ll p) {
    vector<ll> factors;                          // distinct prime factors of p-1
    ll x = p - 1;
    for (ll d = 2; d * d <= x; d++) if (x % d == 0) {
        factors.push_back(d);
        while (x % d == 0) x /= d;
    }
    if (x > 1) factors.push_back(x);
    for (ll g = 2; ; g++) {
        bool ok = true;
        for (ll f : factors) if (modpow128(g, (p - 1) / f, p) == 1) { ok = false; break; }
        if (ok) return g;
    }
}
