#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct Matrix {
    int r, c;
    vector<T> mat;

    Matrix(int n = 0) : Matrix(n, n) {}
    Matrix(int rows, int cols, T v = 0) : r(rows), c(cols), mat(rows * cols, v) {}
    Matrix(const vector<vector<T>> &mat) : Matrix(mat.size(), mat.empty() ? 0 : mat[0].size()) {
        for (int i = 0; i < r; i++) copy(mat[i].begin(), mat[i].end(), (*this)[i].begin());
    }

    friend auto operator*(const Matrix<T> &A, const Matrix<T> &B) {
        int r1 = A.r, c1 = A.c, c2 = B.c;

        Matrix<T> C(r1, c2);
        for (int i = 0; i < r1; i++) {
            auto ci = C[i];
            auto ai = A[i];
            for (int k = 0; k < c1; k++)
                if (ai[k]) {
                    auto bk = B[k];
                    for (int j = 0; j < c2; j++) ci[j] += ai[k] * bk[j];
                }
        }
        return C;
    }

    friend auto operator*(const Matrix<T> &A, const vector<T> &v) {
        int n = A.r, m = v.size();

        vector<T> u(n, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) u[i] += A[i][j] * v[j];

        return u;
    }

    auto & operator*=(const Matrix<T> &B) {
        return *this = *this * B;
    }

    auto operator[](int i) {
        return span<T>(mat).subspan(i * c, c);
    }

    auto operator[](int i) const {
        return span<const T>(mat).subspan(i * c, c);
    }

    void swap_rows(int i, int j) {
        if (i != j) swap_ranges((*this)[i].begin(), (*this)[i].end(), (*this)[j].begin());
    }

    void swap_columns(int i, int j) {
        if (i != j)
            for (int k = 0; k < r; k++) swap((*this)[k][i], (*this)[k][j]);
    }

    void add_row(const vector<T> &row = {}) {
        if (!r && !c) c = row.size();

        resize_rows(r + 1);
        if (!row.empty()) copy(row.begin(), row.end(), (*this)[r - 1].begin());
    }

    void add_column(const vector<T> &column = {}) {
        if (!r) {
            r = column.size();
            mat.resize(r * c, 0);
        }

        resize_columns(c + 1);
        if (!column.empty())
            for (int i = 0; i < r; i++) (*this)[i][c - 1] = column[i];
    }

    void resize_rows(int rows, T v = 0) {
        if (rows == r) return;
        mat.resize(rows * c, v);
        r = rows;
    }

    void resize_columns(int cols, T v = 0) {
        if (cols == c) return;
        vector<T> temp(r * cols, v);
        for (int i = 0; i < r; i++) copy_n((*this)[i].begin(), min(c, cols), temp.begin() + i * cols);
        mat = temp;
        c = cols;
    }

    static Matrix<T> I(int n) {
        Matrix<T> I(n);
        for (int i = 0; i < n; i++) I[i][i] = 1;
        return I;
    }

    template <typename U>
    static Matrix<T> pow(const Matrix<T> &A, U exponent) {
        if (!exponent) return I(A.r);

        auto B = A;
        for (int i = bit_width((make_unsigned_t<U>) exponent) - 2; i >= 0; i--) {
            B *= B;
            if ((exponent >> i) & 1) B *= A;
        }
        return B;
    }

    Matrix<T> transpose() const {
        Matrix<T> mat_T(c, r);

        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++) mat_T[j][i] = (*this)[i][j];

        return mat_T;
    }

    T trace() const {
        T tr = 0;
        for (int i = 0; i < r; i++) tr += (*this)[i][i];
        return tr;
    }
};

template <typename T>
vector<int> rref(Matrix<T> &A) {
    int n = A.r, m = A.c;

    vector<int> match(m, -1);
    int rank = 0;
    for (int c = 0; c < m && rank < n; c++) {
        int pivot = rank;
        for (int i = rank + 1; i < n; i++)
            if (abs(A[i][c]) > abs(A[pivot][c])) pivot = i;

        if (abs(A[pivot][c]) < 1e-18) continue;
        A.swap_rows(pivot, rank);
        match[c] = rank;

        auto temp = 1 / A[rank][c];
        for (int j = 0; j < m; j++) A[rank][j] *= temp;

        for (int i = 0; i < n; i++)
            if (i != rank && A[i][c]) {
                temp = A[i][c];
                for (int j = 0; j < m; j++) A[i][j] -= temp * A[rank][j];
            }

        rank++;
    }

    return match;
}

template <typename T>
T kitamasa(const vector<T> &c, const vector<T> &a, long long k) {
    int n = a.size();

    auto mul = [&](const vector<T> &x, const vector<T> &y) {
        vector<T> z(2 * n + 1, 0);
        for (int i = 0; i <= n; i++)
            if (x[i])
                for (int j = 0; j <= n; j++) z[i + j] += x[i] * y[j];

        for (int i = 2 * n; i > n; i--)
            if (z[i])
                for (int j = 0; j < n; j++) z[i - j - 1] += z[i] * c[j];

        z.resize(n + 1);
        return z;
    };

    vector<T> base(n + 1, 0);
    base[1] = 1;
    auto pow = [&](const vector<T> &base, unsigned long long exponent) {
        if (!exponent) {
            vector<T> value(n + 1, 0);
            value[0] = 1;
            return value;
        }

        auto value = base;
        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };
    auto value = pow(base, k + 1);

    T kth = 0;
    for (int i = 0; i < n; i++) kth += value[i + 1] * a[i];
    return kth;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, k;
    long double p;
    cin >> R >> C >> k >> p;

    int n = R * C, m = n - 1;
    vector<int> ladder(n);
    iota(ladder.begin(), ladder.end(), 0);

    while (k--) {
        int s, e;
        cin >> s >> e;

        ladder[s - 1] = e - 1;
    }

    vector<array<int, 6>> adj_list(m);
    for (int v = 0; v < m; v++)
        for (int i = 1; i <= 6; i++) adj_list[v][i - 1] = ladder[min(v + i, m)];

    vector<vector<long double>> dp(m + 1, vector<long double>(m, 0));
    vector<long double> a(m + 1, 0);
    dp[0][0] = a[0] = 1;
    for (int i = 1; i <= m; i++) {
        for (int v = 0; v < m; v++)
            if (dp[i - 1][v]) {
                auto t = dp[i - 1][v] * 1.L / 6;
                for (int u : adj_list[v])
                    if (u < m) dp[i][u] += t;
            }

        a[i] = accumulate(dp[i].begin(), dp[i].end(), 0.L);
        if (a[i] <= 1 - p) {
            cout << i;
            exit(0);
        }
    }

    Matrix<long double> dp_T(m, m + 1);
    for (int row = 0; row < m; row++)
        for (int col = 0; col <= m; col++) dp_T[row][col] = dp[col][row];
    auto match = rref(dp_T);
    int d = find(match.begin(), match.end(), -1) - match.begin();

    vector<long double> c(d);
    for (int i = 0; i < d; i++) c[d - i - 1] = dp_T[match[i]][d];
    a.resize(d);

    int l = m, r = 1e8, mid;
    while (l + 1 < r) {
        mid = l + (r - l) / 2;

        if (kitamasa(c, a, mid) <= 1 - p) r = mid;
        else l = mid;
    }
    cout << r;
}