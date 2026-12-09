#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Aho-Corasick automaton for multi-pattern matching over lowercase letters.
// add(pattern, id) inserts; build() computes suffix links and missing transitions;
// next(v, c) walks one character. out[v] = pattern id ending at state v (or -1).
// O(sum |pattern| + |text| + #matches).
struct AhoCorasick {
    const int K = 26;
    vector<array<int, 26>> go;
    vector<int> link, out;
    AhoCorasick() {
        go.push_back({}); go[0].fill(-1);
        link.push_back(0); out.push_back(-1);
    }
    void add(const string& s, int id) {
        int v = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (go[v][c] == -1) {
                go[v][c] = (int)go.size();
                go.push_back({}); go.back().fill(-1);
                link.push_back(0); out.push_back(-1);
            }
            v = go[v][c];
        }
        out[v] = id;
    }
    void build() {
        queue<int> q;
        for (int c = 0; c < K; c++) {
            if (go[0][c] == -1) go[0][c] = 0;
            else { link[go[0][c]] = 0; q.push(go[0][c]); }
        }
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int c = 0; c < K; c++) {
                if (go[v][c] == -1) go[v][c] = go[link[v]][c];
                else { link[go[v][c]] = go[link[v]][c]; q.push(go[v][c]); }
            }
        }
    }
    int next(int v, char ch) { return go[v][ch - 'a']; }
};
