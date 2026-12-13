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

    int n, k;
    cin >> n >> k;

    vector<int> p(n);
    vector<array<int, 3>> values;
    for (int i = 0; i < n; i++) {
        int g, ga, pa;
        cin >> g >> p[i] >> ga >> pa;

        values.push_back({g, p[i], 0});
        if (ga && pa) {
            p.emplace_back(pa);
            values.push_back({ga, pa, 1});
        }
    }
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int count = p.size();

    for (auto &v : values) v[1] = lower_bound(p.begin(), p.end(), v[1]) - p.begin();
    sort(values.begin(), values.end(), [&](auto v1, auto v2) { return v1[0] != v2[0] ? v1[0] > v2[0] : v1[1] < v2[1]; });

    vector<FenwickTree<int>> fws(max(n, k) + 1, FenwickTree<int>(count, [](int x, int y) { return max(x, y); }, 0));
    for (auto [g, j, b] : values)
        if (!b)
            for (int i = 0; i <= k; i++) fws[i].update(j, fws[i].prefix_query(j + 1) + 1);
        else
            for (int i = k; i; i--) fws[i].update(j, fws[i - 1].prefix_query(j + 1) + 1);

    int d = 0;
    for (int i = 1; i <= n; i++) d = max(d, fws[i].prefix_query(count));
    cout << d;
}
