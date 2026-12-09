#include "general_new.cpp"

// Cuts a convex polygon (CCW) with the half-plane to the LEFT of the directed line (a -> b).
// Returns the part of the polygon on/left of the line (the right side is discarded). O(n).
vector<P> polygonCut(const vector<P>& poly, P a, P b) {
    vector<P> res;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        P c = poly[i], d = poly[(i + 1) % n];
        int o1 = sgn((b - a).cross(c - a));
        int o2 = sgn((b - a).cross(d - a));
        if (o1 >= 0) res.push_back(c);
        if (o1 * o2 < 0) { P out; lineInter(a, b, c, d, out); res.push_back(out); }
    }
    return res;
}
