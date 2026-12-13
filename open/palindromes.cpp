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

vector<int> manacher(const string &s) {
    int n = s.size();
    if (n <= 1) return {};

    vector<int> dp(2 * n - 1, 0);
    for (int k = 0, l = -1, r = -1; k < 2 * n - 1; k++) {
        int i = (k + 1) >> 1, j = k >> 1, p = i >= r ? 0 : min(r - i, dp[2 * (l + r) - k]);
        while (j + p + 1 < n && i - p - 1 >= 0 && s[j + p + 1] == s[i - p - 1]) p++;

        if (r < j + p) {
            r = j + p;
            l = i - p;
        }

        dp[k] = p;
    }
    return dp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    auto dp = manacher(s);
    vector<int> radius_odd(n, 0), radius_even(n, 0);
    if (n == 1) radius_odd[0] = 1;
    else
        for (int i = 0; i < n; i++) {
            radius_odd[i] = dp[2 * i] + 1;
            if (i) radius_even[i] = dp[2 * i - 1];
        }

    vector<long long> pref_odd(n + 1, 0), pref_even(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref_odd[i + 1] = pref_odd[i] + radius_odd[i];
        pref_even[i + 1] = pref_even[i] + radius_even[i];
    }

    int m;
    cin >> m;

    vector<int> sum(m);
    vector<vector<int>> indices_l(n), indices_r(n);
    for (int q = 0; q < m; q++) {
        int l, r;
        cin >> l >> r;
        l--;

        sum[q] = l + r + 1;
        indices_l[l].emplace_back(q);
        indices_r[r - 1].emplace_back(q);
    }

    vector<long long> count(m, 0);
    auto sweep_l = [&](auto &radius, auto &pref, bool parity) {
        vector<pair<int, int>> order;
        for (int i = 0; i < n; i++) {
            int r = radius[i];
            if (parity && !r) continue;
            order.emplace_back(i - r + 1 - parity, i);
        }
        sort(order.begin(), order.end());

        FenwickTree<long long> fw1(n), fw2(n);
        for (int l = 0, j = 0; l < n; l++) {
            for (; j < order.size() && order[j].first < l; j++) {
                int i = order[j].second;
                fw1.update(i, 1);
                fw2.update(i, radius[i] - i - 1 + parity);
            }

            for (int q : indices_l[l]) {
                int mid = (sum[q] + parity) / 2;
                if (l + parity < mid) count[q] += pref[mid] - pref[l + parity] - fw2.range_sum_query(l + parity, mid) - fw1.range_sum_query(l + parity, mid) * l;
            }
        }
    };

    auto sweep_r = [&](auto &radius, auto &pref, bool parity) {
        vector<pair<int, int>> order;
        for (int i = 0; i < n; i++) {
            int r = radius[i];
            if (parity && !r) continue;
            order.emplace_back(i + r, i);
        }
        sort(order.begin(), order.end(), [](const auto &p1, const auto &p2) {
            if (p1.first != p2.first) return p1.first > p2.first;
            return p1.second < p2.second;
        });

        FenwickTree<long long> fw1(n), fw2(n);
        for (int r = n, j = 0; r; r--) {
            for (; j < order.size() && order[j].first > r; j++) {
                int i = order[j].second;
                fw1.update(i, 1);
                fw2.update(i, radius[i] + i);
            }
            
            for (int qi : indices_r[r - 1]) {
                int mid = (sum[qi] + parity) / 2;
                if (mid < r) count[qi] += pref[r] - pref[mid] - fw2.range_sum_query(mid, r) + fw1.range_sum_query(mid, r) * r;
            }
        }
    };
    sweep_l(radius_odd, pref_odd, false);
    sweep_l(radius_even, pref_even, true);
    sweep_r(radius_odd, pref_odd, false);
    sweep_r(radius_even, pref_even, true);

    for (auto c : count) cout << c << "\n";
}
