#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct Point {
    T x, y;

    Point() {}
    Point(T x, T y) : x(x), y(y) {}

    template <typename U>
    Point(U x, U y) : x(x), y(y) {}

    template <typename U>
    Point(const Point<U> &p) : x((T) p.x), y((T) p.y) {}

    const auto begin() const {
        return &x;
    }

    const auto end() const {
        return &y + 1;
    }

    Point operator-() const {
        return {-x, -y};
    }

    Point operator!() const {
        return {y, x};
    }

    Point operator~() const {
        return {-y, x};
    }

    bool operator<(const Point &p) const {
        return x != p.x ? x < p.x : y < p.y;
    }

    bool operator>(const Point &p) const {
        return x != p.x ? x > p.x : y > p.y;
    }

    bool operator==(const Point &p) const {
        return x == p.x && y == p.y;
    }

    bool operator!=(const Point &p) const {
        return x != p.x || y != p.y;
    }

    bool operator<=(const Point &p) const {
        return *this < p || *this == p;
    }

    bool operator>=(const Point &p) const {
        return *this > p || *this == p;
    }

    Point operator+(const Point &p) const {
        return {x + p.x, y + p.y};
    }

    Point operator+(const T &v) const {
        return {x + v, y + v};
    }

    Point & operator+=(const Point &p) {
        x += p.x;
        y += p.y;
        return *this;
    }

    Point & operator+=(const T &v) {
        x += v;
        y += v;
        return *this;
    }

    Point operator-(const Point &p) const {
        return {x - p.x, y - p.y};
    }

    Point operator-(const T &v) const {
        return {x - v, y - v};
    }

    Point & operator-=(const Point &p) {
        x -= p.x;
        y -= p.y;
        return *this;
    }

    Point & operator-=(const T &v) {
        x -= v;
        y -= v;
        return *this;
    }

    Point operator*(const T &v) const {
        return {x * v, y * v};
    }

    Point & operator*=(const T &v) {
        x *= v;
        y *= v;
        return *this;
    }

    Point operator/(const T &v) const {
        return {x / v, y / v};
    }

    Point & operator/=(const T &v) {
        x /= v;
        y /= v;
        return *this;
    }
};

template <typename T>
T cross(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

template <typename T>
struct MinPlusMatrix {
    static constexpr T unit = numeric_limits<T>::max() / 4;

    int r, c;
    vector<T> mat;

    MinPlusMatrix(int n = 0) : MinPlusMatrix(n, n) {}
    MinPlusMatrix(int rows, int cols, T v = unit) : r(rows), c(cols), mat(rows * cols, v) {}
    MinPlusMatrix(const vector<vector<T>> &mat) : MinPlusMatrix(mat.size(), mat.empty() ? 0 : mat[0].size()) {
        for (int i = 0; i < r; i++) copy(mat[i].begin(), mat[i].end(), (*this)[i].begin());
    }

    friend auto operator*(const MinPlusMatrix<T> &A, const MinPlusMatrix<T> &B) {
        int r1 = A.r, c1 = A.c, c2 = B.c;

        MinPlusMatrix<T> C(r1, c2);
        for (int i = 0; i < r1; i++) {
            auto ci = C[i];
            auto ai = A[i];
            for (int k = 0; k < c1; k++)
                if (ai[k] != unit) {
                    auto bk = B[k];
                    for (int j = 0; j < c2; j++)
                        if (bk[j] != unit) ci[j] = min(ci[j], ai[k] + bk[j]);
                }
        }
        return C;
    }

    friend auto operator*(const MinPlusMatrix<T> &A, const vector<T> &v) {
        int n = A.r, m = v.size();

        vector<T> u(n, unit);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (A[i][j] != unit && v[j] != unit) u[i] = min(u[i], A[i][j] + v[j]);

        return u;
    }

    auto & operator*=(const MinPlusMatrix<T> &B) {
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
            mat.resize(r * c, unit);
        }

        resize_columns(c + 1);
        for (int i = 0; i < r; i++) (*this)[i][c - 1] = column[i];
    }

    void resize_rows(int rows, T v = unit) {
        if (rows == r) return;
        mat.resize(rows * c, v);
        r = rows;
    }

    void resize_columns(int cols, T v = unit) {
        if (cols == c) return;
        vector<T> temp(r * cols, v);
        for (int i = 0; i < r; i++) copy_n((*this)[i].begin(), min(c, cols), temp.begin() + i * cols);
        mat = move(temp);
        c = cols;
    }

    static MinPlusMatrix<T> I(int n) {
        MinPlusMatrix<T> I(n);
        for (int i = 0; i < n; i++) I[i][i] = 0;
        return I;
    }

    template <typename U>
    static MinPlusMatrix<T> pow(const MinPlusMatrix<T> &A, U exponent) {
        if (!exponent) return I(A.r);

        auto B = A;
        for (int i = bit_width((make_unsigned_t<U>) exponent) - 2; i >= 0; i--) {
            B *= B;
            if ((exponent >> i) & 1) B *= A;
        }
        return B;
    }

    MinPlusMatrix<T> transpose() const {
        MinPlusMatrix<T> mat_T(c, r);

        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++) mat_T[j][i] = (*this)[i][j];

        return mat_T;
    }

    T trace() const {
        T tr = unit;
        for (int i = 0; i < r; i++) tr = min(tr, (*this)[i][i]);
        return tr;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    k = min(k, m);

    vector<Point<long long>> onions(n), polygon(m);
    for (auto &[x, y] : onions) cin >> x >> y;
    for (auto &[x, y] : polygon) cin >> x >> y;

    polygon.resize(2 * m);
    for (int i = 0; i < m; i++) polygon[i + m] = polygon[i];

    vector<vector<int>> count(m, vector<int>(m, 0));
    for (auto p : onions)
        for (int l = 0, r = 2; l < m; l++) {
            for (r = max(r, l + 2); r < l + m - 1 && cross(p, polygon[l], polygon[r]) < 0; r++);
            count[l][r - l]++;
        }

    MinPlusMatrix<int> dp(m);
    for (int l = 0; l < m; l++) {
        for (int r = 1, pref = 0; r < m; r++) count[l][r] = pref += count[l][r];
        for (int r = l + 1; r < m; r++) dp[l][r] = count[l][r - l];
    }
    dp = MinPlusMatrix<int>::pow(dp, k - 1);

    int stolen = n;
    for (int i = 0; i < m; i++)
        for (int j = i + 1; j < m; j++)
            if (dp[i][j] < n) stolen = min(stolen, dp[i][j] + count[j][m - (j - i)]);
    cout << n - stolen;
}
