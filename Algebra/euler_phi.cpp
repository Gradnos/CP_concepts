#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Euler's totient phi(n): count of k in [1, n] coprime to n. O(sqrt(n)).
ll phi(ll n) {
    ll res = n;
    for (ll p = 2; p * p <= n; p++) if (n % p == 0) {
        while (n % p == 0) n /= p;
        res -= res / p;
    }
    if (n > 1) res -= res / n;
    return res;
}
