#include "general_new.cpp"

// Rotating calipers: the two farthest points on a convex hull (CCW, no collinear points).
// Returns the pair of points. O(n).
array<P, 2> hullDiameter(const vector<P>& S) {
    int n = (int)S.size();
    if (n <= 1) return {S[0], S[0]};
    pair<ld, array<P, 2>> best = {-1, {S[0], S[0]}};
    int j = 1;
    for (int i = 0; i < n; i++) {
        while (fabsl((S[(j + 1) % n] - S[i]).cross(S[(i + 1) % n] - S[i]))
               > fabsl((S[j] - S[i]).cross(S[(i + 1) % n] - S[i])))
            j = (j + 1) % n;
        best = max(best, {(S[i] - S[j]).norm2(), {S[i], S[j]}});
    }
    return best.second;
}
