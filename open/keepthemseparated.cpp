#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree2D {
    int n, m;
    vector<T> BIT;

    void update(int l, int r, T v) {
        for (; l < n; l |= l + 1)
            for (int j = r; j < m; j |= j + 1) BIT[l * m + j] ^= v;
    }

    T prefix_xor(int l, int r) {
        T XOR = 0;
        for (; l; l &= l - 1)
            for (int j = r; j; j &= j - 1) XOR ^= BIT[(l - 1) * m + j - 1];
        return XOR;
    }

    T range_xor_query(int ll, int rl, int lr, int rr) {
        if (ll >= lr || rl >= rr) return 0;
        return prefix_xor(lr, rr) ^ prefix_xor(ll, rr) ^ prefix_xor(lr, rl) ^ prefix_xor(ll, rl);
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), 0);
    }

    FenwickTree2D(int n, int m) : n(n), m(m), BIT(n * m, 0) {}
    FenwickTree2D(const vector<vector<T>> &a) : n(a.size()), m(a.empty() ? 0 : a[0].size()) {
        for (auto &row : a) BIT.insert(BIT.end(), row.begin(), row.end());
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                int k = j | (j + 1);
                if (k < m) BIT[i * m + k] ^= BIT[i * m + j];
            }
        for (int i = 0; i < n; i++) {
            int k = i | (i + 1);
            if (k < n)
                for (int j = 0; j < m; j++) BIT[k * m + j] ^= BIT[i * m + j];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    mt19937 rng(random_device{}());
    FenwickTree2D<int> fw(2501, 2501);
    vector<array<int, 4>> walls(q + 1);
    vector<int> id(q + 1);
    auto update = [&](int j) {
        auto [x1, y1, x2, y2] = walls[j];
        for (int x : {x1, x2})
            for (int y : {y1, y2}) fw.update(x, y, id[j]);
    };

    for (int i = 1; i <= q; i++) {
        int t;
        cin >> t;

        if (t == 1) {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;

            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);
            walls[i] = {(x1 + 1) / 2, (y1 + 1) / 2, (x2 + 1) / 2, (y2 + 1) / 2};
            id[i] = rng();
            update(i);
        } else if (t == 2) {
            int j;
            cin >> j;

            update(j);
        } else {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            cout << (fw.prefix_xor(x1 / 2 + 1, y1 / 2 + 1) == fw.prefix_xor(x2 / 2 + 1, y2 / 2 + 1) ? 'Y' : 'N');
        }
    }
}