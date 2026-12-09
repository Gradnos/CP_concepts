#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Continued fraction of a/b: returns the partial quotients a0, a1, a2, ... of
// a/b = a0 + 1/(a1 + 1/(a2 + ...)). O(log) terms.
vector<ll> continuedFraction(ll a, ll b) {
    vector<ll> cf;
    while (b) { cf.push_back(a / b); ll r = a % b; a = b; b = r; }
    return cf;
}

// Convergents of a continued fraction: p[i]/q[i] are the best rational approximations.
// Given the partial quotients, fills p (numerators) and q (denominators). O(k).
void convergents(const vector<ll>& cf, vector<ll>& p, vector<ll>& q) {
    p.clear(); q.clear();
    ll p0 = 0, p1 = 1, q0 = 1, q1 = 0;
    for (ll a : cf) {
        ll p2 = a * p1 + p0, q2 = a * q1 + q0;
        p.push_back(p2); q.push_back(q2);
        p0 = p1; p1 = p2; q0 = q1; q1 = q2;
    }
}
