#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Deterministic Miller-Rabin primality test for 64-bit integers.
// O(log^3 n) per query, correct for all n < 2^64.
ll modpow128(ll a, ll e, ll mod) {   // a^e mod mod (safe for 64-bit products)
    ll r = 1;
    for (; e; e >>= 1, a = (__int128)a * a % mod) if (e & 1) r = (__int128)r * a % mod;
    return r;
}
bool isPrime(ll n) {
    if (n < 2) return false;
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    ll d = n - 1, s = 0;
    while (d % 2 == 0) d >>= 1, s++;
    for (ll a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ll x = modpow128(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (ll r = 1; r < s; r++) {
            x = (__int128)x * x % n;
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}
