#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Longest strictly increasing subsequence. Returns the indices of one such subsequence.
// O(n log n). For non-decreasing, change lower_bound to upper_bound.
vector<int> lis(const vector<ll>& a) {
    int n = (int)a.size();
    if (!n) return {};
    vector<ll> d;                  // d[j] = smallest tail of an increasing subsequence of length j+1
    vector<int> pos(n), par(n, -1);
    for (int i = 0; i < n; i++) {
        int j = (int)(lower_bound(d.begin(), d.end(), a[i]) - d.begin());
        if (j == (int)d.size()) d.push_back(a[i]); else d[j] = a[i];
        pos[j] = i;
        if (j) par[i] = pos[j - 1];
    }
    vector<int> res;
    for (int i = pos[(int)d.size() - 1]; i != -1; i = par[i]) res.push_back(i);
    reverse(res.begin(), res.end());
    return res;
}
