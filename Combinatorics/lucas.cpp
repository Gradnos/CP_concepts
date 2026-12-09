#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll modpow(ll a, ll e, ll mod) { ll r = 1; for (; e; e >>= 1, a = a * a % mod) if (e & 1) r = r * a % mod; return r; }

// Lucas' theorem: binomial coefficient C(n, k) mod p for prime p (p small).
// Precomputes factorials up to p-1 in O(p), then answers in O(log_p n).
struct Lucas {
    ll p;
    vector<ll> fact, inv;
    Lucas(ll p) : p(p), fact(p), inv(p) {
        fact[0] = 1;
        for (ll i = 1; i < p; i++) fact[i] = fact[i - 1] * i % p;
        inv[p - 1] = modpow(fact[p - 1], p - 2, p);
        for (ll i = p - 1; i > 0; i--) inv[i - 1] = inv[i] * i % p;
    }
    ll C(ll n, ll k) {
        ll res = 1;
        while (n || k) {
            ll ni = n % p, ki = k % p;
            if (ki > ni) return 0;
            res = res * fact[ni] % p * inv[ki] % p * inv[ni - ki] % p;
            n /= p; k /= p;
        }
        return res;
    }
};
