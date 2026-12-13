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

    int n, m, g;
    cin >> n >> m >> g;

    int max_x_h = -1, max_y_h = -1, max_x_s = -1, max_y_s = -1;
    vector<pair<int, int>> h(n), s(m);
    for (auto &[x, y] : h) {
        cin >> x >> y;

        max_x_h = max(max_x_h, x);
        max_y_h = max(max_y_h, y);
    }
    for (auto &[x, y] : s) {
        cin >> x >> y;

        max_x_s = max(max_x_s, x);
        max_y_s = max(max_y_s, y);
    }

    vector<int> y_h(max_x_h + 1, 0);
    for (int i = 1; i < n; i += 2)
        for (int x = h[i - 1].first + 1; x <= h[i].first; x++) y_h[x] = h[i].second;

    vector<vector<int>> y_s(max_x_s + 1);
    for (int i = 0; i < m; i++) y_s[s[i].first].emplace_back(s[i].second);

    int w = h[n - 1].first;
    FenwickTree<int> fw_count(max(max_y_h, max_y_s) + 1);
    FenwickTree<long long> fw_sum(max(max_y_h, max_y_s) + 1);
    vector<pair<int, int>> p(w + 1);
    vector<int> indices(max_y_s + 1, -1), lower_count(max_y_s + 1, 0), upper_count(max_y_s + 1, 0);
    vector<long long> d(w + 1, 1e18), lower_sum(max_y_s + 1, 0), upper_sum(max_y_s + 1, 0);
    d[0] = 0;
    for (int y : y_s[0]) indices[y] = 0;
    for (int x = 1; x <= w; x++) {
        fw_count.update(y_h[x], 1);
        fw_sum.update(y_h[x], y_h[x]);

        for (int y : y_s[x]) {
            int lc = fw_count.prefix_sum(y), uc = fw_count.range_sum_query(y + 1, max_y_h + 1);
            auto ls = fw_sum.prefix_sum(y), us = fw_sum.range_sum_query(y + 1, max_y_h + 1);
            if (~indices[y]) {
                long long delta = g & 1 ? lc - lower_count[y] + uc - upper_count[y]
                                        : us - upper_sum[y] - ls + lower_sum[y] + (long long) y * (lc - lower_count[y]) - (long long) y * (uc - upper_count[y]);

                int X = indices[y];
                if (d[x] > d[X] + delta) {
                    d[x] = d[X] + delta;
                    p[x] = {X, y};
                }
            }
            tie(indices[y], lower_count[y], upper_count[y], lower_sum[y], upper_sum[y]) = tie(x, lc, uc, ls, us);
        }
    }

    cout << d[w] << "\n";
    vector<pair<int, int>> h_;
    for (pair<int, int> curr{w, 0}, prev; curr.first; curr = prev) {
        prev = p[curr.first];
        if (curr.second == prev.second) h_.back().first = prev.first;
        else {
            h_.emplace_back(curr.first, prev.second);
            h_.emplace_back(prev);
        }
    }
    reverse(h_.begin(), h_.end());
    cout << h_.size() << "\n";
    for (auto [x, y] : h_) cout << x << " " << y << "\n";
}