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
struct PURQSegmentTree {
    static inline vector<int> A;
    static inline int block_size;

    struct Monoid {
        static inline int p;
        static inline array<array<unsigned long long, 11>, 2> U, V;

        Matrix<unsigned long long> M;

        Monoid() : M(Matrix<unsigned long long>::I(11)) {}
        Monoid(Monoid &&) = default;

        Monoid(const Monoid &monoid) {
            if (p <= 1) M = monoid.M;
            else if (p & 1)
                for (auto &v : V) {
                    array<unsigned long long, 11> temp{};
                    for (int i = 0; i < 11; i++)
                        if (v[i])
                            for (int j = 0; j < 11; j++) temp[j] += monoid.M[i][j] * v[i];
                    v = temp;
                }
        }

        auto & operator=(const Monoid &monoid) {
            if (p <= 1) M = monoid.M;
            else {
                p >>= 1;
                for (int i = 0; i <= 10; i++)
                    for (int j = 0; j <= 10; j++) M[i][j] += U[0][i] * V[0][j] - U[1][i] * V[1][j];
            }

            return *this;
        }

        auto & operator=(const T &v) {
            if (p < 0) {
                for (int i = v * block_size + 1; i <= min((int) A.size() - 1, (v + 1) * block_size); i++) {
                    int r = A[i];
                    for (int c = 0; c <= 10; c++) {
                        auto temp = exchange(M[r][c], M[10][c]);
                        M[10][c] = 2 * M[10][c] - temp;
                    }
                }

                return *this;
            }

            int k = v / 10, b = (k - 1) / block_size;
            for (int i = 0; i < 2; i++) {
                fill(U[i].begin(), U[i].end(), 0);
                fill(V[i].begin(), V[i].end(), 0);
            }
            U[0][v % 10] = U[0][10] = U[1][A[k]] = U[1][10] = V[0][10] = V[1][10] = 1;
            V[0][v % 10] = V[1][A[k]] = -1;

            for (int i = k + 1; i <= min((int) A.size() - 1, (b + 1) * block_size); i++) {
                int c = A[i];
                for (int r = 0; r < 2; r++) {
                    auto temp = exchange(U[r][c], U[r][10]);
                    U[r][10] = 2 * U[r][10] - temp;
                }
            }

            for (int i = k - 1; i > b * block_size; i--) {
                int c = A[i];
                for (int r = 0; r < 2; r++) {
                    auto temp = V[r][c];
                    V[r][c] = -exchange(V[r][10], temp + 2 * V[r][10]);
                }
            }

            for (int i = 0; i <= 10; i++)
                for (int j = 0; j <= 10; j++) M[i][j] += U[0][i] * V[0][j] - U[1][i] * V[1][j];

            A[k] = v % 10;
            p = b + bit_ceil((A.size() + block_size - 2) / block_size);
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            if (p <= 1) {
                M = mr.M * ml.M;
                return;
            }

            if (p & 1) {
                for (auto &v : V) {
                    array<unsigned long long, 11> temp{};
                    for (int i = 0; i < 11; i++)
                        if (v[i])
                            for (int j = 0; j < 11; j++) temp[j] += ml.M[i][j] * v[i];
                    v = temp;
                }
            } else {
                for (auto &u : U) {
                    array<unsigned long long, 11> temp{};
                    for (int i = 0; i < 11; i++)
                        for (int j = 0; j < 11; j++) temp[i] += mr.M[i][j] * u[j];
                    u = temp;
                }
            }

            for (int i = 0; i < 11; i++)
                for (int j = 0; j < 11; j++) M[i][j] += U[0][i] * V[0][j] - U[1][i] * V[1][j];
            p >>= 1;
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void point_update(int i, const T &v) {
        i += size;
        for (ST[i] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid & root_query() {
        return ST[1];
    }

    PURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}

    template <template <typename...> typename Container, typename... Args>
    PURQSegmentTree(int n, const Container<T, Args...> &a) : PURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }

    PURQSegmentTree(int n, const vector<int> &a, const vector<int> &arr, int s) : PURQSegmentTree(n) {
        A = arr;
        block_size = s;

        Monoid::p = -1;
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        Monoid::p = 0;
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    int size = ceil(sqrt(n)), blocks = (n + size - 1) / size;
    vector<int> b(blocks);
    iota(b.begin(), b.end(), 0);
    PURQSegmentTree<int> st(blocks, b, a, size);
    cout << st.root_query().M[10][10] << "\n";
    while (q--) {
        int i, v;
        cin >> i >> v;

        if (st.A[i] != v) st.point_update((i - 1) / size, 10 * i + v);
        cout << st.root_query().M[10][10] << "\n";
    }
}
