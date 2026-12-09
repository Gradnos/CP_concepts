#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll modpow128(ll a, ll e, ll mod) {
    ll r = 1;
    for (; e; e >>= 1, a = (__int128)a * a % mod) if (e & 1) r = (__int128)r * a % mod;
    return r;
}

// Tonelli-Shanks: modular square root of n mod p (p prime).
// Returns one root r with r^2 = n (mod p), or -1 if n is a quadratic non-residue.
// O(log^2 p).
ll modsqrt(ll n, ll p) {
    if (n % p == 0) return 0;
    if (p == 2) return n % 2;
    if (modpow128(n, (p - 1) / 2, p) != 1) return -1;   // non-residue
    ll q = p - 1, s = 0;
    while (q % 2 == 0) q >>= 1, s++;
    ll z = 2;
    while (modpow128(z, (p - 1) / 2, p) != p - 1) z++;
    ll m = s, c = modpow128(z, q, p), t = modpow128(n, q, p), r = modpow128(n, (q + 1) / 2, p);
    while (t != 1) {
        ll i = 1, tt = t * t % p;
        while (tt != 1) tt = tt * tt % p, i++;
        ll b = modpow128(c, 1LL << (m - i - 1), p);
        r = r * b % p;
        c = b * b % p;
        t = t * c % p;
        m = i;
    }
    return r;
}
