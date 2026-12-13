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

    long long b, p;
    int d, n;
    cin >> b >> p >> d >> n;

    vector<long long> a(n + 1, 0), r(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];

        r[i] = a[i] % p;
    }
    sort(r.rbegin(), r.rend());
    r.erase(unique(r.begin(), r.end()), r.end());

    int m = r.size();
    FenwickTree<long long> fw(m, [](auto x, auto y) { return min(x, y); }, LLONG_MAX);
    vector<long long> dp(n + 1, 0);
    auto damage = LLONG_MAX, lowest = LLONG_MAX;
    for (int i = 0; i <= n; i++) {
        if (i) {
            int j = r.rend() - lower_bound(r.rbegin(), r.rend(), (a[i] - 1) % p + 1);
            dp[i] = min(lowest, fw.prefix_query(j) - (d + p)) + (a[i] - 1) / p * (d + p) + p;
        }
        auto v = dp[i] - (a[i] / p) * (d + p);
        lowest = min(lowest, v);
        int j = r.rend() - upper_bound(r.rbegin(), r.rend(), a[i] % p);
        fw.update(j, v);
    }
    for (int i = 0; i <= n; i++) damage = min(damage, dp[i] + b - a[i] + (b - a[i] - 1) / p * d);
    cout << damage;
}