// NTT (Number-Theoretic Transform). Exact polynomial multiplication, O(n log n).
//   multiply(a, b)       -> convolution mod 998244353 (single prime, fastest).
//   multiplyMod(a, b, M) -> convolution mod arbitrary M (3 primes + CRT); use when the
//                           modulus is not NTT-friendly (e.g. 1e9+7) or coefficients are
//                           large. Correct while true coefficients are < ~4.7e26.
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll modpow(ll a, ll e, ll mod) { ll r = 1; for (; e; e >>= 1, a = (__int128)a * a % mod) if (e & 1) r = (__int128)r * a % mod; return r; }

// In-place NTT over one prime. root must be a primitive (2^k)-th root mod MOD; n = 2^k.
void ntt(vector<ll>& a, bool invert, ll MOD, ll root) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {           // bit-reversal permutation
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll wlen = modpow(root, (MOD - 1) / len, MOD);
        if (invert) wlen = modpow(wlen, MOD - 2, MOD);
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j], v = a[i + j + len / 2] * w % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) { ll inv = modpow(n, MOD - 2, MOD); for (ll& x : a) x = x * inv % MOD; }
}

// Convolution mod one NTT-friendly prime (MOD = c*2^k + 1, ROOT a primitive root).
template<ll MOD, ll ROOT>
vector<ll> conv(vector<ll> a, vector<ll> b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    for (ll& x : a) x = (x % MOD + MOD) % MOD;
    for (ll& x : b) x = (x % MOD + MOD) % MOD;
    a.resize(n); b.resize(n);
    ntt(a, false, MOD, ROOT); ntt(b, false, MOD, ROOT);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, true, MOD, ROOT);
    a.resize(need);
    return a;
}

// Single prime, mod 998244353 (root 3). Fastest.
vector<ll> multiply(vector<ll> a, vector<ll> b) { return conv<998244353, 3>(a, b); }

// Arbitrary modulus via 3 primes + CRT (slower: 3 NTTs). Inputs are reduced mod M first,
// so negative coefficients are fine; the true (non-negative) coefficient must be < P1*P2*P3.
vector<ll> multiplyMod(vector<ll> a, vector<ll> b, ll M) {
    const ll P1 = 998244353, P2 = 1004535809, P3 = 469762049;
    for (ll& x : a) x = (x % M + M) % M;
    for (ll& x : b) x = (x % M + M) % M;
    auto c1 = conv<P1, 3>(a, b);
    auto c2 = conv<P2, 3>(a, b);
    auto c3 = conv<P3, 3>(a, b);
    int n = (int)c1.size();
    vector<ll> res(n);
    const ll inv12 = modpow(P1 % P2, P2 - 2, P2);                  // P1^-1 mod P2
    const ll inv13 = modpow((__int128)P1 * P2 % P3, P3 - 2, P3);  // (P1*P2)^-1 mod P3
    for (int i = 0; i < n; i++) {
        ll t1 = (c2[i] - c1[i]) % P2; if (t1 < 0) t1 += P2; t1 = t1 * inv12 % P2;
        __int128 x = c1[i] + (__int128)P1 * t1;
        ll t2 = (c3[i] - (ll)(x % P3)) % P3; if (t2 < 0) t2 += P3; t2 = t2 * inv13 % P3;
        x += (__int128)P1 * P2 * t2;
        res[i] = (ll)(x % M);
    }
    return res;
}
