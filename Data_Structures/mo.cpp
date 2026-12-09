#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Mo's algorithm for offline range queries. Sorts queries so consecutive queries move
// the [l, r) window by O((n + q) sqrt(n)) total. Caller implements add(pos)/rem(pos).
// O((n + q) * sqrt(n) * cost(add/rem)).
// usage:
//   Mo m(n, q); for each query m.addQuery(l, r, id);
//   int L = 0, R = 0;
//   for (auto [l, r, id] : m.order()) {
//       while (L > l) add(--L); while (R < r) add(R++);
//       while (L < l) rem(L++); while (R > r) rem(--R);
//       ans[id] = cur;
//   }
struct Mo {
    int n, blk;
    vector<array<int, 3>> qs;   // {l, r, id}; range is [l, r)
    Mo(int n, int q) : n(n), blk(max(1, (int)(n / sqrt(max(1, q))))) {}
    void addQuery(int l, int r, int id) { qs.push_back({l, r, id}); }
    vector<array<int, 3>> order() {
        sort(qs.begin(), qs.end(), [&](auto& a, auto& b) {
            if (a[0] / blk != b[0] / blk) return a[0] < b[0];
            return (a[0] / blk & 1) ? a[1] > b[1] : a[1] < b[1];
        });
        return qs;
    }
};
