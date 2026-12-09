#include <bits/stdc++.h>
using namespace std;
#define pb push_back

// Li Chao tree (max) with rollback. Domain [0, n]; add() opens a history frame, rollback()
// undoes the most recent add(). O(log n) per op. Default line is y = 0.
// usage:
//   lct t(n);
//   t.add(line(a, b), 1, 0, n);       // insert y = a*x + b over [0, n]
//   int best = t.getmax(x, 1, 0, n);  // max y at x
//   t.rollback();                     // undo the last add
struct line {
    int a, b;
    line(int a = 0, int b = 0) : a(a), b(b) {}
    int eval(int x) const { return a * x + b; }
};
inline double inter(line l, line r) { return (double)(r.b - l.b) / (l.a - r.a); }

struct lct {
    vector<line> tr;
    vector<vector<pair<int, line>>> hist;
    lct(int n) : tr(4 * n + 8, line()) {}

    void add(line l, int v, int L, int R) {
        if (v == 1) hist.pb({});
        line& cur = tr[v];
        bool lo = l.eval(L) >= cur.eval(L), hi = l.eval(R) >= cur.eval(R);
        if (lo && hi) { hist.back().pb({v, cur}); cur = l; return; }
        if (!lo && !hi) return;
        int M = (L + R) / 2;
        if (inter(l, cur) < M + 0.5) {
            if (lo) add(l, 2 * v, L, M);
            else { add(cur, 2 * v, L, M); hist.back().pb({v, cur}); cur = l; }
        } else {
            if (hi) add(l, 2 * v + 1, M + 1, R);
            else { add(cur, 2 * v + 1, M + 1, R); hist.back().pb({v, cur}); cur = l; }
        }
    }
    int getmax(int x, int v, int L, int R) {
        if (L == R) return tr[v].eval(x);
        int M = (L + R) / 2, ans = tr[v].eval(x);
        return max(ans, x <= M ? getmax(x, 2 * v, L, M) : getmax(x, 2 * v + 1, M + 1, R));
    }
    void rollback() {
        for (auto& pr : hist.back()) tr[pr.first] = pr.second;
        hist.pop_back();
    }
};
