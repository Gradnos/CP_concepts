#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 4e18;

// Hungarian algorithm for min-cost assignment: n workers, m jobs (n <= m), cost a[n][m].
// Returns {min cost, assignment}, where worker i gets job match[i]. O(n^2 m).
// For max-cost assignment, negate the costs and negate the returned cost.
pair<ll, vector<int>> hungarian(const vector<vector<ll>>& a) {
    int n = (int)a.size(), m = (int)a[0].size();
    vector<ll> u(n + 1), v(m + 1);
    vector<int> p(m + 1), way(m + 1);
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        vector<ll> minv(m + 1, INF);
        vector<char> used(m + 1);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = -1;
            ll delta = INF;
            for (int j = 1; j <= m; j++) if (!used[j]) {
                ll cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) minv[j] = cur, way[j] = j0;
                if (minv[j] < delta) delta = minv[j], j1 = j;
            }
            for (int j = 0; j <= m; j++) {
                if (used[j]) u[p[j]] += delta, v[j] -= delta;
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    vector<int> match(n);
    for (int j = 1; j <= m; j++) if (p[j]) match[p[j] - 1] = j - 1;
    return {-v[0], match};
}
