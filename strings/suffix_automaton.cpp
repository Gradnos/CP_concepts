#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Suffix automaton of a string: each state is a class of substrings with the same set of
// end positions. st[v].len = longest substring in state v, st[v].link = suffix link,
// st[v].next[c] = transition. O(n) states, O(n log alphabet) time (map; O(n) with array).
// #distinct substrings = sum over v>0 of (st[v].len - st[st[v].link].len).
// #occurrences of a substring: set occ[cur]=1, occ[clone]=0; sum occ up the suffix-link tree
// in decreasing len order; then walk the automaton from the root to reach the state.
struct SuffixAutomaton {
    struct State { int len, link; map<int, int> next; };
    vector<State> st;
    int last;
    SuffixAutomaton(const string& s) : last(0) {
        st.push_back({0, -1, {}});
        for (char ch : s) extend(ch);
    }
    void extend(char ch) {
        int c = (unsigned char)ch, cur = (int)st.size();
        st.push_back({st[last].len + 1, 0, {}});
        int p = last;
        while (p != -1 && !st[p].next.count(c)) { st[p].next[c] = cur; p = st[p].link; }
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int clone = (int)st.size();
                st.push_back({st[p].len + 1, st[q].link, st[q].next});
                while (p != -1 && st[p].next[c] == q) { st[p].next[c] = clone; p = st[p].link; }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
};
