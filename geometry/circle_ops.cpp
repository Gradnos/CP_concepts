#include "general_new.cpp"

// Circle-circle intersection: returns the number of points (0, 1, or 2) in r1, r2.
// Tangent circles return 1 (r1 == r2). O(1).
int circleCircle(const Circle& c1, const Circle& c2, P& r1, P& r2) {
    ld d = c1.o.dist(c2.o);
    if (sgn(d) == 0) return 0;   // same center
    if (sgn(d - c1.r - c2.r) > 0 || sgn(d - fabsl(c1.r - c2.r)) < 0) return 0;   // disjoint / contained
    ld a = (c1.r * c1.r - c2.r * c2.r + d * d) / (2 * d);
    ld h2 = c1.r * c1.r - a * a;
    ld h = (sgn(h2) > 0) ? sqrtl(h2) : 0;
    P p = c1.o + (c2.o - c1.o) * (a / d);
    P perp = (c2.o - c1.o).perp() * (h / d);
    r1 = p + perp; r2 = p - perp;
    return (sgn(h) == 0) ? 1 : 2;
}

// Tangent points from point p to circle c. Returns the number (0 = inside, 1 = on circle,
// 2 = outside). O(1).
int tangents(P p, const Circle& c, P& r1, P& r2) {
    ld d = p.dist(c.o);
    if (sgn(d - c.r) < 0) return 0;
    if (sgn(d - c.r) == 0) { r1 = p; return 1; }
    ld a = c.r * c.r / d;
    ld h = sqrtl(c.r * c.r - a * a);
    P p0 = c.o + (p - c.o) * (a / d);
    P perp = (p - c.o).perp() * (h / d);
    r1 = p0 + perp; r2 = p0 - perp;
    return 2;
}
