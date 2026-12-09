#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Precompute modular inverses inv[1..n] mod MOD (MOD prime). inv[0] is unused.
// inv[i] = i^-1 mod MOD. O(n).
vector<ll> modInverses(int n, ll MOD) {
    vector<ll> inv(n + 1);
    inv[1] = 1;
    for (int i = 2; i <= n; i++) inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
    return inv;
}
