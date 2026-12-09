#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

// Number of integer partitions p(n) (ways to write n as a sum of positive integers,
// order ignored) for all n = 0..N, mod MOD. O(N sqrt N) via Euler's pentagonal theorem:
// p(n) = sum_{k>=1} (-1)^{k+1} ( p(n - k(3k-1)/2) + p(n - k(3k+1)/2) ).
vector<ll> partitions(int N) {
    vector<ll> p(N + 1);
    p[0] = 1;
    for (int i = 1; i <= N; i++) {
        for (int k = 1; ; k++) {
            ll g1 = (ll)k * (3 * k - 1) / 2, g2 = (ll)k * (3 * k + 1) / 2;
            if (g1 > i && g2 > i) break;
            ll sgn = (k & 1) ? 1 : MOD - 1;
            if (g1 <= i) p[i] = (p[i] + sgn * p[i - g1]) % MOD;
            if (g2 <= i) p[i] = (p[i] + sgn * p[i - g2]) % MOD;
        }
    }
    return p;
}
