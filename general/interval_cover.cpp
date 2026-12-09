#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Minimum number of intervals [l, r] (inclusive) needed to cover the segment [lo, hi].
// Greedy: repeatedly take the interval starting <= cur with the farthest right end.
// Returns the count, or -1 if impossible. O(n log n).
ll minIntervalCover(vector<pair<ll, ll>> iv, ll lo, ll hi) {
    sort(iv.begin(), iv.end());
    ll cur = lo, res = 0;
    size_t i = 0;
    while (cur <= hi) {
        ll best = cur - 1;
        while (i < iv.size() && iv[i].first <= cur) best = max(best, iv[i++].second);
        if (best < cur) return -1;   // gap
        cur = best + 1; res++;
    }
    return res;
}
