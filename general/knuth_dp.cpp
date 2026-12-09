#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 4e18;

// Knuth optimization for interval DP where the optimal split is monotone:
// dp[i][j] = min_{k in [opt[i][j-1], opt[i+1][j]]} dp[i][k] + dp[k+1][j] + C(i,j).
// C must satisfy the quadrangle inequality. Turns O(n^3) into O(n^2).
// Returns dp. opt[i][j] is the optimal split k (opt[i][i] = i).
vector<vector<ll>> knuthDP(int n, const function<ll(int,int)>& cost) {
    vector<vector<ll>> dp(n, vector<ll>(n, INF));
    vector<vector<int>> opt(n, vector<int>(n));
    for (int i = 0; i < n; i++) dp[i][i] = 0, opt[i][i] = i;
    for (int len = 2; len <= n; len++)
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            int lo = opt[i][j - 1], hi = min(j - 1, opt[i + 1][j]);
            for (int k = lo; k <= hi; k++) {
                ll val = dp[i][k] + dp[k + 1][j] + cost(i, j);
                if (val < dp[i][j]) dp[i][j] = val, opt[i][j] = k;
            }
        }
    return dp;
}
