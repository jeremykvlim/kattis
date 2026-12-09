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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    Matrix<unsigned> r(33);
    for (int i = 0; i < k; i++) cin >> r[0][i];
    r[0][32] = 1;

    stack<pair<Matrix<unsigned>, unsigned>> st;
    auto temp = Matrix<unsigned>::I(33);
    st.emplace(temp, 1);
    while (n--) {
        string s;
        cin >> s;

        if (s == "add") {
            int x, y, z;
            char _;
            cin >> _ >> x >> _ >> _ >> y >> _ >> _ >> z;

            auto &A = st.top().first;
            for (int i = 0; i < A.r; i++) A[i][x] = A[i][y] + A[i][z];
        } else if (s == "addi") {
            int x, y;
            unsigned c;
            char _;
            cin >> _ >> x >> _ >> _ >> y >> _ >> c;

            auto &A = st.top().first;
            for (int i = 0; i < A.r; i++) A[i][x] = A[i][y] + A[i][32] * c;
        } else if (s == "move") {
            int x, y;
            char _;
            cin >> _ >> x >> _ >> _ >> y;

            auto &A = st.top().first;
            for (int i = 0; i < A.r; i++) A[i][x] = A[i][y];
        } else if (s == "li") {
            int x;
            unsigned c;
            char _;
            cin >> _ >> x >> _ >> c;

            auto &A = st.top().first;
            for (int i = 0; i < A.r; i++) A[i][x] = A[i][32] * c;
        } else if (s == "for") {
            unsigned c;
            cin >> c;

            st.emplace(Matrix<unsigned>::I(33), c);
        } else {
            auto [A, exponent] = st.top();
            st.pop();
            st.top().first *= Matrix<unsigned>::pow(A, exponent);
        }
    }

    r *= st.top().first;
    for (int i = 0; i < k; i++) cout << r[0][i] << " ";
}
