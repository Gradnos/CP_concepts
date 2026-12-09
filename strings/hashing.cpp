#include <string>
#include <vector>
#include <algorithm>
using namespace std;
#define ll long long

// Polynomial rolling hash over a byte alphabet. MOD must be prime.
// O(n) precompute, O(1) per substring hash. base = 256, chars taken as (unsigned char).
template<int MOD>
struct RH {
    int base = 256;
    // a, b must be long long so the product does not overflow 32-bit int.
    static int mul(ll a, ll b) { return (int)((a % MOD) * (b % MOD) % MOD); }
    // args are already < MOD, so a single conditional is enough (faster than %).
    static int add(int a, int b) { int r = a + b; return r >= MOD ? r - MOD : r; }
    static int sub(int a, int b) { int r = a - b; return r < 0 ? r + MOD : r; }
    string s;
    int n;
    vector<int> pre;   // hash of prefix of length i
    vector<int> powb;  // base^i
    RH(string _s = "") : s(_s) {
        n = (int)s.size();
        pre.resize(n + 1);
        powb.resize(n + 1);
        pre[0] = 0;
        powb[0] = 1;
        for (int i = 0; i < n; i++) {
            pre[i + 1] = add(mul(pre[i], base), (unsigned char)s[i]);   // unsigned: bytes >= 128 stay positive
            powb[i + 1] = mul(powb[i], base);
        }
    }
    int hash(int i, int len) {
        if (!len) return 0;
        len = min(len, n - i);
        int j = i + len - 1;
        return sub(pre[j + 1], mul(pre[i], powb[len]));
    }
};

// Single hash (mod 1e9+7). Fast; use when collisions are not a concern.
using StringHash = RH<1000000007>;

// Double hash (two moduli). Negligible collision probability (~1e-18).
// Compare both parts: auto [a,b] = h.hash(i,len); equal strings <=> equal (a,b) pairs.
struct DoubleHash {
    RH<1000000007> h1;
    RH<998244353> h2;
    DoubleHash(string s) : h1(s), h2(s) {}
    pair<int,int> hash(int i, int len) { return {h1.hash(i, len), h2.hash(i, len)}; }
};
