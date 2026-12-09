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

template <typename T>
vector<complex<T>> quadratic_roots(T a, T b, T c) {
    if (abs(a) < 1e-8 && abs(b) < 1e-8) return {};
    if (abs(a) < 1e-8) return {(-c / b)};

    complex<T> discriminant(b * b - 4 * a * c, 0);
    return {(-b + sqrt(discriminant)) / (2 * a), (-b - sqrt(discriminant)) / (2 * a)};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d, n;
    cin >> d >> n;

    vector<double> base(d);
    for (auto &xi : base) cin >> xi;

    double e0;
    cin >> e0;

    if (n == 1) {
        base[d - 1] += e0;
        for (auto xi : base) cout << fixed << setprecision(5) << xi << " ";
        exit(0);
    }

    n = min(n - 1, d);
    e0 *= e0;
    Matrix<double> A(n, d + 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            double xi;
            cin >> xi;

            A[i][j] = xi - base[j];
        }

        double ei;
        cin >> ei;

        A[i][d] = (inner_product(A[i].begin(), A[i].begin() + d, A[i].begin(), 0.) + e0 - ei * ei) / 2;
    }
    rref(A);

    if (n == d) {
        for (int i = 0; i < d; i++) cout << fixed << setprecision(5) << base[i] + A[i][d] << " ";
        exit(0);
    }

    int m = d - n;
    auto B = Matrix<double>::I(m);
    B.add_column(vector<double>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            B[j][m] += A[i][j + n] * A[i][d];
            for (int k = 0; k < m; k++) B[j][k] += A[i][j + n] * A[i][k + n];
        }
    rref(B);

    vector<double> x(d, 0), dir(d, 0);
    for (int i = 0; i < n; i++) {
        x[i] = A[i][d];
        for (int j = 0; j < m; j++) x[i] -= A[i][j + n] * B[j][m];
        dir[i] = -A[i][n];
    }
    for (int j = 0; j < m; j++) x[j + n] = B[j][m];
    dir[n] = 1;

    auto r = quadratic_roots(inner_product(dir.begin(), dir.end(), dir.begin(), 0.),
                             2 * inner_product(x.begin(), x.end(), dir.begin(), 0.),
                             inner_product(x.begin(), x.end(), x.begin(), 0.) - e0)[0].real();
    for (int i = 0; i < d; i++) x[i] += base[i] + r * dir[i];
    for (auto xi : x) cout << fixed << setprecision(5) << xi << " ";
}
