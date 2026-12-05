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
    int r, c;
    vector<vector<T>> mat;

    MinPlusMatrix(int n = 0) : MinPlusMatrix(n, n) {}
    MinPlusMatrix(int rows, int cols, T v = numeric_limits<T>::max() / 4) : r(rows), c(cols), mat(rows, vector<T>(cols, v)) {}
    MinPlusMatrix(const vector<vector<T>> &mat) : r(mat.size()), c(mat[0].size()), mat(mat) {}

    friend auto operator*(const MinPlusMatrix<T> &A, const MinPlusMatrix<T> &B) {
        int r1 = A.r, c1 = A.c, c2 = B.c;

        MinPlusMatrix<T> C(r1, c2);
        for (int i = 0; i < r1; i++)
            for (int k = 0; k < c1; k++)
                if (A[i][k] != numeric_limits<T>::max() / 4)
                    for (int j = 0; j < c2; j++) C[i][j] = min(C[i][j], A[i][k] + B[k][j]);
        return C;
    }

    auto & operator*=(const MinPlusMatrix<T> &B) {
        return *this = *this * B;
    }

    auto & operator[](int i) {
        return mat[i];
    }

    auto & operator[](int i) const {
        return mat[i];
    }

    auto begin() {
        return mat.begin();
    }

    auto end() {
        return mat.end();
    }

    auto begin() const {
        return mat.begin();
    }

    auto end() const {
        return mat.end();
    }
};

template <typename T>
MinPlusMatrix<T> I(int n) {
    MinPlusMatrix<T> I(n);
    for (int i = 0; i < n; i++) I[i][i] = 0;
    return I;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<array<int, 12>> prices(n);
    for (auto &p : prices)
        for (int &price : p) cin >> price;

    auto update = [&](auto &dp, const auto &p) {
        for (int _ = 0; _ < 12; _++) {
            int cost = dp[0];
            for (int i = 0; i < 11; i++) dp[i] = min(dp[i + 1], cost + p[i]);
            dp[11] = min(INT_MAX, cost + p[11]);
        }
    };

    int size = 64;
    vector<MinPlusMatrix<int>> blocks;
    for (int i = 0; i < n; i += size) {
        blocks.emplace_back(I<int>(12));
        for (int y = i; y < min(i + size, n); y++)
            for (auto &row : blocks.back()) update(row, prices[y]);
    }

    int q;
    cin >> q;

    DisjointSparseTable<MinPlusMatrix<int>> dst(blocks, [](const MinPlusMatrix<int> &A, const MinPlusMatrix<int> &B) { return A * B; });
    while (q--) {
        int a, b;
        cin >> a >> b;
        a--;

        MinPlusMatrix<int> dp(1, 12);
        dp[0][0] = 0;
        for (; a < b && a % size; a++) update(dp[0], prices[a]);
        if (a / size < b / size) {
            dp *= dst.range_query(a / size, b / size);
            a = b / size * size;
        }
        for (; a < b; a++) update(dp[0], prices[a]);
        cout << dp[0][0] << "\n";
    }
}