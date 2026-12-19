#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] += v;
    }

    T prefix_sum(int i) {
        T sum = 0;
        for (; i; i &= i - 1) sum += BIT[i - 1];
        return sum;
    }

    T range_sum_query(int l, int r) {
        if (l >= r) return 0;
        return prefix_sum(r) - prefix_sum(l);
    }

    int lower_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] < k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    int upper_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] <= k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), 0);
    }

    FenwickTree(int n) : BIT(n, 0) {}
    FenwickTree(const vector<T> &a) : BIT(a) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] += BIT[i];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int size = ceil(sqrt(n)), blocks = (n + size - 1) / size;
    vector<int> a(n);
    vector<vector<int>> counts(501, vector<int>(blocks, 0));
    for (int i = 0; i < n; i++) {
        cin >> a[i];

        counts[a[i]][i / size]++;
    }

    vector<FenwickTree<int>> fws;
    for (auto &c : counts) fws.emplace_back(c);

    while (m--) {
        int type;
        cin >> type;

        if (!type) {
            int p, x;
            cin >> p >> x;
            p--;

            if (a[p] == x) continue;
            fws[a[p]].update(p / size, -1);
            fws[x].update(p / size, 1);
            a[p] = x;
        } else {
            int l, r, x;
            cin >> l >> r >> x;
            l--;

            array<int, 501> count{};
            int bl = l / size, br = (r - 1) / size;
            for (int i = l; i < min(r, (bl + 1) * size); i++) count[a[i]]++;
            if (bl < br)
                for (int i = br * size; i < r; i++) count[a[i]]++;

            for (int v = 1; v <= min(500, x); v++) x += count[v] + fws[v].range_sum_query(bl + 1, br);
            cout << x << "\n";
        }
    }
}
