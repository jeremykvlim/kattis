#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct DisjointSparseTable {
    vector<vector<T>> ST;
    function<T(T, T)> f;

    DisjointSparseTable() {}
    DisjointSparseTable(const vector<T> &v, function<T(T, T)> func) : f(func) {
        if (v.empty()) return;
        ST.resize(__lg(v.size()) + 1);
        ST[0] = v;
        for (int i = 1; i < ST.size(); i++) {
            ST[i].resize(v.size());
            for (int j = 0; j < v.size(); j += (1 << i) << 1) {
                int l = min(j + (1 << i), (int) v.size());
                ST[i][l - 1] = v[l - 1];
                for (int k = l - 1; k > j; k--) ST[i][k - 1] = f(v[k - 1], ST[i][k]);
                if (l >= v.size()) break;
                int r = min(l + (1 << i), (int) v.size());
                ST[i][l] = v[l];
                for (int k = l + 1; k < r; k++) ST[i][k] = f(ST[i][k - 1], v[k]);
            }
        }
    }

    T range_query(int l, int r) {
        if (l + 1 == r--) return ST[0][l];
        int i = __lg(l ^ r);
        return f(ST[i][l], ST[i][r]);
    }
};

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

    int k, n, m, o;
    cin >> k >> n >> m >> o;

    int blocks = (n + k - 1) / k;
    vector<MinPlusMatrix<int>> matrices(blocks - 1, MinPlusMatrix<int>(k, k));
    while (m--) {
        int a, b, t;
        cin >> a >> b >> t;

        int qa = a / k, ra = a % k, rb = b % k;
        matrices[qa][ra][rb] = min(matrices[qa][ra][rb], t);
    }

    DisjointSparseTable<MinPlusMatrix<int>> dst(matrices, [](const MinPlusMatrix<int> &A, const MinPlusMatrix<int> &B) { return A * B; });
    while (o--) {
        int a, b;
        cin >> a >> b;

        if (matrices.empty()) {
            cout << "-1\n";
            continue;
        }    
        
        int l = a / k, r = b / k;
        if (l == r) {
            cout << ((a == b) - 1) << "\n";
            continue;
        }

        int toll = dst.range_query(l, r)[a % k][b % k];
        cout << (toll == numeric_limits<int>::max() / 4 ? -1 : toll) << "\n";
    }
}
