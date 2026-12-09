#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct MaxPlusMatrix {
    static constexpr T unit = numeric_limits<T>::lowest() / 4;

    int r, c;
    vector<T> mat;

    MaxPlusMatrix(int n = 0) : MaxPlusMatrix(n, n) {}
    MaxPlusMatrix(int rows, int cols, T v = unit) : r(rows), c(cols), mat(rows * cols, v) {}
    MaxPlusMatrix(const vector<vector<T>> &mat) : MaxPlusMatrix(mat.size(), mat.empty() ? 0 : mat[0].size()) {
        for (int i = 0; i < r; i++) copy(mat[i].begin(), mat[i].end(), (*this)[i].begin());
    }

    friend auto operator*(const MaxPlusMatrix<T> &A, const MaxPlusMatrix<T> &B) {
        int r1 = A.r, c1 = A.c, c2 = B.c;

        MaxPlusMatrix<T> C(r1, c2);
        for (int i = 0; i < r1; i++) {
            auto ci = C[i];
            auto ai = A[i];
            for (int k = 0; k < c1; k++)
                if (ai[k] != unit) {
                    auto bk = B[k];
                    for (int j = 0; j < c2; j++)
                        if (bk[j] != unit) ci[j] = max(ci[j], ai[k] + bk[j]);
                }
        }
        return C;
    }

    friend auto operator*(const MaxPlusMatrix<T> &A, const vector<T> &v) {
        int n = A.r, m = v.size();

        vector<T> u(n, unit);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (A[i][j] != unit && v[j] != unit) u[i] = max(u[i], A[i][j] + v[j]);

        return u;
    }

    auto & operator*=(const MaxPlusMatrix<T> &B) {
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
        if (!column.empty())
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

    static MaxPlusMatrix<T> I(int n) {
        MaxPlusMatrix<T> I(n);
        for (int i = 0; i < n; i++) I[i][i] = 0;
        return I;
    }

    template <typename U>
    static MaxPlusMatrix<T> pow(const MaxPlusMatrix<T> &A, U exponent) {
        if (!exponent) return I(A.r);

        auto B = A;
        for (int i = bit_width((make_unsigned_t<U>) exponent) - 2; i >= 0; i--) {
            B *= B;
            if ((exponent >> i) & 1) B *= A;
        }
        return B;
    }

    MaxPlusMatrix<T> transpose() const {
        MaxPlusMatrix<T> mat_T(c, r);

        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++) mat_T[j][i] = (*this)[i][j];

        return mat_T;
    }

    T trace() const {
        T tr = unit;
        for (int i = 0; i < r; i++) tr = max(tr, (*this)[i][i]);
        return tr;
    }
};

struct PURQSegmentTree {
    struct Monoid {
        MaxPlusMatrix<long long> M;

        Monoid() : M(MaxPlusMatrix<long long>::I(5)) {}
        Monoid(MaxPlusMatrix<long long> m) : M(m) {}

        auto & operator=(const pair<int, int> &v) {
            auto [d, c] = v;
            fill(M.mat.begin(), M.mat.end(), numeric_limits<long long>::lowest() / 4);

            auto set = [&](int l, int r) {
                M[l][r] = (l || r ? max(c, 0) : 0) - d * (!r ? 0 : r < 3 ? 1 : 2);
            };

            set(0, 0);
            set(0, 2);
            set(0, 4);
            set(1, 0);
            set(1, 1);
            set(2, 2);
            set(3, 0);
            set(3, 3);
            set(4, 4);

            if (!~c) {
                set(0, 1);
                set(0, 3);
                set(2, 0);
                set(2, 3);
                set(4, 0);
                set(4, 1);
            }

            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            M *= monoid.M;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void build() {
        for (int i = n - 1; i; i--) pull(i);
    }

    void point_update(int i, const pair<int, int> &v) {
        for (ST[i += n] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    auto & operator[](int i) {
        return ST[i];
    }

    PURQSegmentTree(int n, const vector<int> &a) : n(n), ST(2 * n) {
        for (int i = 0; i < a.size(); i++) ST[i + n] = {a[i], 0};
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> x(n), c(n, -1);
    for (int i = 0; i < n; i++) {
        int t;
        cin >> t >> x[i];

        if (t == 2) cin >> c[i];
    }

    auto sorted = x;
    sort(sorted.begin(), sorted.end());

    vector<int> dist(n);
    for (int i = 0; i + 1 < n; i++) dist[i] = sorted[i + 1] - sorted[i];

    PURQSegmentTree st(bit_ceil((unsigned) n), dist);
    for (int i = 0; i < n; i++) {
        int j = lower_bound(sorted.begin(), sorted.end(), x[i]) - sorted.begin();
        st.point_update(j, {dist[j], c[i]});
        cout << st[1].M[0][0] << "\n";
    }
}