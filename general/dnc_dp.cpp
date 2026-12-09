#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 4e18;

// Divide-and-conquer DP optimization for layered 1D DP:
//   cur[i] = min_{j <= i} prev[j] + cost(j, i)
// where the optimal j is monotone non-decreasing in i (cost must satisfy the quadrangle
// inequality, e.g. (i-j)^2). prev is the previous (fully computed) layer.
// Fills cur[l..r] with opt in [optL, optR]. O(n log n) cost evaluations instead of O(n^2).
// Usage: dncDP(0, n-1, 0, n-1, prev, cur, cost).
template<class F> void dncDP(int l, int r, int optL, int optR, const vector<ll>& prev, vector<ll>& cur, F cost) {
    if (l > r) return;
    int mid = (l + r) / 2;
    ll best = INF; int bestOpt = optL;
    for (int k = optL; k <= min(mid, optR); k++) {
        ll val = prev[k] + cost(k, mid);
        if (val < best) best = val, bestOpt = k;
    }
    cur[mid] = best;
    dncDP(l, mid - 1, optL, bestOpt, prev, cur, cost);
    dncDP(mid + 1, r, bestOpt, optR, prev, cur, cost);
}
