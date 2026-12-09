#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;

// Matrix over mod MOD. Multiply O(n*m*k), power O(n^3 log k). All results are mod MOD.
struct Matrix {
    int n, m;
    vector<vector<ll>> a;
    Matrix(int n, int m) : n(n), m(m), a(n, vector<ll>(m)) {}
    Matrix(vector<vector<ll>> v) : n((int)v.size()), m((int)v[0].size()), a(v) {}
    Matrix operator+(const Matrix& o) const {
        Matrix r(n, m);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) r.a[i][j] = (a[i][j] + o.a[i][j]) % MOD;
        return r;
    }
    Matrix operator*(const Matrix& o) const {
        Matrix r(n, o.m);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < m; k++) if (a[i][k])
                for (int j = 0; j < o.m; j++)
                    r.a[i][j] = (r.a[i][j] + a[i][k] * o.a[k][j]) % MOD;
        return r;
    }
    Matrix pow(ll k) const {
        Matrix res(n, n), x = *this;
        for (int i = 0; i < n; i++) res.a[i][i] = 1;
        for (; k; k >>= 1, x = x * x) if (k & 1) res = res * x;
        return res;
    }
};
