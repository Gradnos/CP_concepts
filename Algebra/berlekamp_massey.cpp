#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

ll modpow(ll a, ll e) { ll r = 1; for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD; return r; }

// Berlekamp-Massey: recovers the shortest linear recurrence C with C[0] = 1 such that
// s[n] = sum_{i=1..L} C[i] * s[n-i] for all n >= L. Returns C of size L+1. O(n^2).
vector<ll> berlekampMassey(vector<ll> s) {
    vector<ll> C(1, 1), B(1, 1);
    ll L = 0, m = 1, b = 1;
    for (int n = 0; n < (int)s.size(); n++) {
        ll d = s[n];
        for (int i = 1; i <= L; i++) d = (d + C[i] * s[n - i]) % MOD;
        if (!d) { m++; continue; }
        vector<ll> T = C;
        ll coef = d * modpow(b, MOD - 2) % MOD;
        if ((int)C.size() < (int)B.size() + m) C.resize(B.size() + m);
        for (int i = 0; i < (int)B.size(); i++) C[i + m] = (C[i + m] - coef * B[i] % MOD + MOD) % MOD;
        if (2 * L <= n) { L = n + 1 - L; B = T; b = d; m = 1; }
        else m++;
    }
    C.resize(L + 1);
    return C;
}
