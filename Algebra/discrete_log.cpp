#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Discrete logarithm (baby-step giant-step): smallest x >= 0 with a^x = b (mod m),
// or -1 if none. Requires a and m coprime. O(sqrt(m) log m).
ll discreteLog(ll a, ll b, ll m) {
    a %= m; b %= m;
    if (b == 1) return 0;
    ll n = (ll)sqrtl(m) + 1;
    ll an = 1;
    for (ll i = 0; i < n; i++) an = an * a % m;          // a^n
    unordered_map<ll, ll> mp;
    ll cur = b;
    for (ll q = 0; q <= n; q++) { mp[cur] = q; cur = cur * a % m; }
    cur = 1;
    for (ll p = 1; p <= n; p++) {
        cur = cur * an % m;
        if (mp.count(cur)) return n * p - mp[cur];
    }
    return -1;
}
