#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
using ll = long long;

// Ordered set with rank/kth in O(log n). Duplicates are NOT allowed — use pair<val, id>
// for a multiset. Requires pbds (g++ has it by default).
template<class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

// usage:
//   ordered_set<int> s;
//   s.insert(x); s.erase(x);
//   int kth = *s.find_by_order(k);     // k-th smallest (0-indexed)
//   int rank = s.order_of_key(x);      // number of elements strictly < x
