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
};;

template <typename T>
void rref(Matrix<T> &A) {
    int n = A.r, m = A.c;

    int rank = 0;
    for (int c = 0; c < m && rank < n; c++) {
        int pivot = rank;
        for (int i = rank + 1; i < n; i++)
            if (abs(A[i][c]) > abs(A[pivot][c])) pivot = i;

        if (abs(A[pivot][c]) < 1e-18) continue;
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

template <typename T>
vector<int> prefix_function(const T &s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }

    return pi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string g, k;
    long double p;
    cin >> g >> k >> p;
    p *= 100;

    int n = g.size(), m = k.size();
    if (n >= m && g.substr(n - m, m) == k) {
        cout << 0;
        exit(0);
    }

    vector<int> H_g(n + 1), T_g(n + 1), H_k(m + 1), T_k(m + 1);
    auto parse = [&](const string &s, vector<int> &H, vector<int> &T) {
        auto pi = prefix_function(s);
        auto step = [&](int i, char c) -> int {
            if (i == s.size()) return s.size();
            while (i && s[i] != c) i = pi[i - 1];
            return i + (s[i] == c);
        };
        
        for (int i = 0; i <= s.size(); i++) {
            H[i] = step(i, 'H');
            T[i] = step(i, 'T');
        }
    };
    parse(g, H_g, T_g);
    parse(k, H_k, T_k);

    vector<vector<vector<pair<int, int>>>> adj_list(n + 1, vector<vector<pair<int, int>>>(m + 1));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            adj_list[i][j].emplace_back(H_g[i], H_k[j]);
            adj_list[i][j].emplace_back(T_g[i], T_k[j]);
        }

    vector<vector<bool>> visited(n + 1, vector<bool>(m + 1, false));
    auto dfs = [&](auto &&self, int v = 0, int u = 0) -> void {
        visited[v][u] = true;
        for (auto [i, j] : adj_list[v][u])
            if (!visited[i][j]) self(self, i, j);
    };
    dfs(dfs);

    vector<vector<int>> indices(n + 1, vector<int>(m + 1, -1));
    int count = 0;
    for (int i = n; ~i; i--)
        for (int j = m; ~j; j--)
            if (visited[i][j]) indices[i][j] = count++;

    Matrix<long double> prob(count, count + 1);
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++) {
            if (indices[i][j] == -1) continue;

            prob[indices[i][j]][indices[i][j]] = 100;
            if (j == m) continue;
            if (i == n) {
                prob[indices[i][j]][count] = 100;
                continue;
            }

            prob[indices[i][j]][indices[H_g[i]][H_k[j]]] -= p;
            prob[indices[i][j]][indices[T_g[i]][T_k[j]]] -= 100 - p;
        }
    rref(prob);
    cout << fixed << setprecision(6) << prob[count - 1][count] / prob[count - 1][count - 1];
}
