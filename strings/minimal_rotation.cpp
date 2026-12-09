#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Booth's algorithm: starting index of the lexicographically smallest rotation of s. O(n).
int minimalRotation(const string& s) {
    int n = (int)s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) k++;
        else {
            if (a > b) i += k + 1; else j += k + 1;
            if (i == j) i++;
            k = 0;
        }
    }
    return min(i, j);
}
