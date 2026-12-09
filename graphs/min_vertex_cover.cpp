#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Minimum vertex cover in a bipartite graph (Konig's theorem): size = max matching.
// Requires a max matching mt[r] = left vertex matched to right vertex r (or -1); see kuhn.cpp.
// Left vertices are [0,n), right vertices are returned offset by n. O(n + m + E).
vector<int> minVertexCover(const vector<vector<int>>& g, int n, int m, const vector<int>& mt) {
    vector<char> lfree(n, true), seen(m, false);
    for (int r = 0; r < m; r++) if (mt[r] != -1) lfree[mt[r]] = false;
    vector<int> q;
    for (int i = 0; i < n; i++) if (lfree[i]) q.push_back(i);
    for (size_t qi = 0; qi < q.size(); qi++) {
        int u = q[qi];
        for (int r : g[u]) if (!seen[r] && mt[r] != -1) { seen[r] = true; q.push_back(mt[r]); }
    }
    vector<int> cover;
    for (int i = 0; i < n; i++) if (!lfree[i]) cover.push_back(i);
    for (int r = 0; r < m; r++) if (seen[r]) cover.push_back(n + r);
    return cover;
}
