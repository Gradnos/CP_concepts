#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Log-partitioning: for each right endpoint r, op(a[l..r]) takes O(log A) distinct values
// as l decreases (works for gcd, bitwise AND/OR, min, max). Returns res[r] = list of
// (min_l, value) meaning op(a[l..r]) == value for l in [min_l, prev_min_l).
// O(n log A). Pass std::gcd, [](ll a,ll b){return a&b;}, etc. as op.
vector<vector<pair<int, ll>>> constantIntervals(const vector<ll>& a, ll (*op)(ll, ll)) {
    int n = (int)a.size();
    vector<vector<pair<int, ll>>> res(n);
    for (int r = 0; r < n; r++) {
        res[r].push_back({r, a[r]});
        if (r == 0) continue;
        for (auto& pr : res[r - 1]) {
            ll v = op(pr.second, a[r]);
            if (v != res[r].back().second) res[r].push_back({pr.first, v});
            else res[r].back().first = pr.first;
        }
    }
    return res;
}
