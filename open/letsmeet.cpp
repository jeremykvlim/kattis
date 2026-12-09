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
void rref(Matrix<T> &A) {
    int n = A.r, m = A.c;

    int rank = 0;
    for (int c = 0; c < m && rank < n; c++) {
        int pivot = rank;
        for (int i = rank + 1; i < n; i++)
            if (abs(A[i][c]) > abs(A[pivot][c])) pivot = i;

        if (abs(A[pivot][c]) < 1e-9) continue;
        A.swap_rows(pivot, rank);

        auto temp = 1 / A[rank][c];
        for (int j = 0; j < m; j++) A[rank][j] *= temp;

        for (int i = 0; i < n; i++)
            if (i != rank && A[i][c]) {
                temp = A[i][c];
                for (int j = 0; j < m; j++) A[i][j] -= temp * A[rank][j];
            }

        rank++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj_list(n);
    vector<int> degree(n, 0);
    while (m--) {
        int u, v;
        cin >> u >> v;

        adj_list[u].emplace_back(v);
        adj_list[v].emplace_back(u);
        degree[u]++;
        degree[v]++;
    }

    int s, t;
    cin >> s >> t;

    if (s == t) {
        cout << 0;
        exit(0);
    }

    vector<vector<bool>> meet(n, vector<bool>(n, false));
    queue<pair<int, int>> q;
    for (int i = 0; i < n; i++) {
        meet[i][i] = true;
        q.emplace(i, i);
    }

    while (!q.empty()) {
        auto [u, v] = q.front();
        q.pop();

        for (int a : adj_list[u])
            for (int b : adj_list[v])
                if (!meet[a][b]) {
                    meet[a][b] = true;
                    q.emplace(a, b);
                }
    }

    if (!meet[s][t]) {
        cout << "never meet";
        exit(0);
    }

    vector<int> id(n * n, -1), U, V;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (meet[i][j]) {
                id[i * n + j] = U.size();
                U.emplace_back(i);
                V.emplace_back(j);
            }

    int k = U.size();
    Matrix<double> A(k, k + 1);
    for (int i = 0; i < k; i++) {
        int u = U[i], v = V[i];
        A[i][i] = A[i][k] = degree[u] * degree[v];
        for (int a : adj_list[u])
            for (int b : adj_list[v])
                if (a != b) {
                    auto [x, y] = minmax(a, b);
                    int j = id[x * n + y];
                    if (j != -1) A[i][j]--;
                }
    }
    rref(A);

    auto [x, y] = minmax(s, t);
    cout << fixed << setprecision(6) << A[id[x * n + y]][k];
}
