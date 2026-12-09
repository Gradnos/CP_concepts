#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

// Stirling numbers of the second kind S(n,k): partitions of n elements into k non-empty
// sets. S(n,k) = k*S(n-1,k) + S(n-1,k-1). Returns the full table. O(n*k).
vector<vector<ll>> stirling2(int n, int k) {
    vector<vector<ll>> S(n + 1, vector<ll>(k + 1));
    S[0][0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= min(i, k); j++)
            S[i][j] = (S[i - 1][j - 1] + j * S[i - 1][j]) % MOD;
    return S;
}

// Stirling numbers of the first kind s(n,k): permutations of n elements with k cycles.
// s(n,k) = (n-1)*s(n-1,k) + s(n-1,k-1). Returns the full table. O(n*k).
vector<vector<ll>> stirling1(int n, int k) {
    vector<vector<ll>> s(n + 1, vector<ll>(k + 1));
    s[0][0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= min(i, k); j++)
            s[i][j] = (s[i - 1][j - 1] + (i - 1) * s[i - 1][j]) % MOD;
    return s;
}
