#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Discrete ternary search: minimum of a unimodal function f on integers [lo, hi].
// For a maximum, negate f (or swap the < to >). O(log(hi - lo)).
template<class F> ll ternarySearchMin(ll lo, ll hi, F f) {
    while (hi - lo > 2) {
        ll m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2; else lo = m1;
    }
    ll res = lo;
    for (ll x = lo; x <= hi; x++) if (f(x) < f(res)) res = x;
    return res;
}
