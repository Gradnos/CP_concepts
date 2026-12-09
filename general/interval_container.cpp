#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Set of disjoint closed intervals [l, r]. insert() merges overlapping/adjacent intervals,
// contains(x) checks membership. O(log n) per operation.
struct IntervalContainer {
    map<ll, ll> iv;   // left -> right, all disjoint
    void insert(ll l, ll r) {
        auto it = iv.lower_bound(l);
        if (it != iv.begin() && prev(it)->second >= l - 1) { --it; l = min(l, it->first); r = max(r, it->second); it = iv.erase(it); }
        while (it != iv.end() && it->first <= r + 1) { r = max(r, it->second); it = iv.erase(it); }
        iv[l] = r;
    }
    bool contains(ll x) {
        auto it = iv.upper_bound(x);
        return it != iv.begin() && prev(it)->second >= x;
    }
};
