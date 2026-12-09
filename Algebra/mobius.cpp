#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Mobius function mu(n): 0 if n has a square factor, else (-1)^(number of prime factors).
// O(sqrt(n)) for a single value. For mu[1..N] use the linear sieve (linear_sieve.cpp).
int mobius(ll n) {
    int cnt = 0;
    for (ll p = 2; p * p <= n; p++) if (n % p == 0) {
        n /= p; cnt++;
        if (n % p == 0) return 0;   // square factor
    }
    if (n > 1) cnt++;
    return (cnt & 1) ? -1 : 1;
}
