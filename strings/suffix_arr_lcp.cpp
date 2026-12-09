
#include <vector>
#include <string>
#include <numeric>

using namespace std;
#define all(v) v.begin(), v.end()
#define sz(v) (int)v.size()
#define fr(i,n) for(int i = 0; i < n; i++)

/**
 * Description: Builds suffix array for a string.
 * Time: O(n log n)
 * \texttt{sa[i]} is the starting index of the suffix which
 * is $i$'th in the sorted suffix array.
 * The returned vector is of size $n+1$, and \texttt{sa[0] = n}.
 * The \texttt{lcp} array contains longest common prefixes for
 * neighbouring strings in the suffix array:
 * \texttt{lcp[i] = lcp(sa[i], sa[i-1])}, \texttt{lcp[0] = 0}.
 * The input string must not contain any zero bytes.
 */

struct SuffixArray {
	vector<int> sa, lcp;

	// ---- OPTIONAL: equivalence classes of every doubling layer ----
	// Uncomment the four lines marked (OPT) to also store, in O(n log n)
	// total memory, c[k][i] = class of the substring s[i .. i + 2^k - 1].
	// Two equal-length substrings can then be compared in O(1): with
	//   k = floor(log2(len)), compare (c[k][i], c[k][i + len - 2^k])
	//   against (c[k][j], c[k][j + len - 2^k]).
	// vector<vector<int>> c;                                  // (OPT)

	SuffixArray(string& s, int lim=256) { // or basic_string<int>
		int n = sz(s) + 1, k = 0, a, b;
		vector<int> x(all(s)), y(n), ws(max(n, lim)), rank(n);
		x.push_back(0), sa = lcp = y, iota(all(sa), 0);
		for (int j = 0, p = 0; p < n; j = max(1, j * 2), lim = p) {
			p = j, iota(all(y), n - j);
			fr(i,n) if (sa[i] >= j) y[p++] = sa[i] - j;
			fill(all(ws), 0);
			fr(i,n) ws[x[i]]++;
			for(int i = 1; i < lim; i++) ws[i] += ws[i - 1];
			for (int i = n; i--;) sa[--ws[x[y[i]]]] = y[i];
			swap(x, y), p = 1, x[sa[0]] = 0;
			for(int i = 1; i < n; i++) a = sa[i - 1], b = sa[i], x[b] =
				(y[a] == y[b] && y[a + j] == y[b + j]) ? p - 1 : p++;
			// c.push_back(x);                                 // (OPT)
		}
		// int lg = 0; while ((1LL << lg) <= n - 1) lg++;     // (OPT)
		// while ((int)c.size() < lg) c.push_back(x);          // (OPT)
		for(int i = 1; i < n; i++) rank[sa[i]] = i;
		for (int i = 0, j; i < n - 1; lcp[rank[i++]] = k)
			for (k && k--, j = sa[rank[i] - 1];
					s[i + k] == s[j + k]; k++);
	}
};
