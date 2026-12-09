#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;
    function<T(T, T)> f;
    T unit;

    void update(int i, T v) {
        for (; i && i < BIT.size(); i += i & -i) BIT[i] = f(BIT[i], v);
    }

    T range_query(int i) {
        T v = unit;
        for (; i; i &= i - 1) v = f(v, BIT[i]);
        return v;
    }

    FenwickTree(int n, function<T(T, T)> func, T unit) : BIT(n, unit), f(move(func)), unit(unit) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> p(m + 1), r(m + 1);
    for (int i = 1; i <= m; i++) cin >> p[i];
    for (int i = 1; i <= m; i++) cin >> r[i];

    vector<pair<int, long long>> customers(n);
    for (auto &[c, t] : customers) cin >> c >> t;

    vector<long long> times{0};
    for (auto [c, t] : customers) times.emplace_back(t + r[c]);
    sort(times.begin(), times.end());
    times.erase(unique(times.begin(), times.end()), times.end());
    int k = times.size();

    FenwickTree<long long> fw(k + 1, [](auto x, auto y) { return max(x, y); }, -1e18);
    vector<long long> dp(m + 1, -1e18);
    dp[0] = 0;
    fw.update(lower_bound(times.begin(), times.end(), 0) - times.begin() + 1, 0);
    for (auto [c, t] : customers) {
        int i = upper_bound(times.begin(), times.end(), t - p[c]) - times.begin();
        auto v = max(fw.range_query(i), dp[c]) + 1;
        if (v < 0) continue;

        i = lower_bound(times.begin(), times.end(), t + r[c]) - times.begin();
        dp[c] = max(dp[c], v);
        fw.update(i + 1, v);
    }
    cout << *max_element(dp.begin(), dp.end());
}