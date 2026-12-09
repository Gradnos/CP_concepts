#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Extended Euclidean: solves ax + by = gcd(a,b). Returns gcd.
ll egcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1; y = 0; return a; }
    ll g = egcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

// Chinese remainder theorem for pairwise coprime moduli m[i].
// Solves x = a[i] (mod m[i]); returns {x, M} with x in [0, M). O(k log).
pair<ll, ll> crt(const vector<ll>& a, const vector<ll>& m) {
    __int128 M = 1, x = 0;
    for (ll mi : m) M *= mi;
    for (size_t i = 0; i < a.size(); i++) {
        ll mi = m[i], inv, y;
        egcd((ll)(M / mi % mi), mi, inv, y);
        inv = (inv % mi + mi) % mi;
        x = (x + (__int128)(a[i] % mi) * (M / mi) % M * inv) % M;
    }
    return {(ll)x, (ll)M};
}
