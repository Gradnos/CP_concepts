#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

// Derangements D(n): permutations of n elements with no fixed point.
// D(0)=1, D(1)=0, D(n) = (n-1) * (D(n-1) + D(n-2)). O(n).
ll derangement(int n) {
    if (n == 0) return 1;
    if (n == 1) return 0;
    ll d0 = 1, d1 = 0;
    for (int i = 2; i <= n; i++) { ll d = (i - 1) * (d0 + d1) % MOD; d0 = d1; d1 = d; }
    return d1;
}
