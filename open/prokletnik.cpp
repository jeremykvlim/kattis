#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;
    function<T(T, T)> f;
    T unit;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] = f(BIT[i], v);
    }

    T prefix_query(int i) {
        T v = unit;
        for (; i; i &= i - 1) v = f(v, BIT[i - 1]);
        return v;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), unit);
    }

    FenwickTree(int n, function<T(T, T)> func, T unit) : BIT(n, unit), f(move(func)), unit(unit) {}
    FenwickTree(const vector<T> &a, function<T(T, T)> func, T unit) : BIT(a), f(move(func)), unit(unit) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] = f(BIT[j], BIT[i]);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), a_min(n), a_max(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];

        a_min[i] = a_max[i] = a[i];
    }

    int q;
    cin >> q;

    vector<vector<pair<int, int>>> queries(n);
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;

        queries[r - 1].emplace_back(l - 1, i);
    }

    vector<int> len(q);
    FenwickTree<int> fw(n, [](int x, int y) { return max(x, y); }, 0);
    for (int r = 0; r < n; r++) {
        for (int i = r; ~i; i--) {
            a_min[i] = min(a_min[i], a[r]);
            a_max[i] = max(a_max[i], a[r]);
            if (a_min[i] < a[r] && a_max[i] > a[r]) break;
            if ((a_min[i] == a[i] && a_max[i] == a[r]) || (a_max[i] == a[i] && a_min[i] == a[r])) fw.update(n - 1 - i, r - i + 1);
        }
        for (auto &[l, i] : queries[r]) len[i] = fw.prefix_query(n - l);
    }

    for (int i = 0; i < q; i++) cout << len[i] << "\n";
}
