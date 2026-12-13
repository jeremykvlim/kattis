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

    int n, q;
    cin >> n >> q;

    vector<pair<int, int>> x(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i].first;

        x[i].second = i;
    }
    sort(x.begin(), x.end());

    vector<int> rank(n), pos(n);
    for (int i = 0; i < n; i++) {
        rank[x[i].second] = i;
        pos[i] = x[i].second;
    }

    vector<int> pref1(n + 1, 0), pref2(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref1[i + 1] = rank[i] == i ? pref1[i] : i + 1;
        pref2[i + 1] = pref2[i] + (rank[i] > i) - (pos[i] < i);
    }

    vector<array<int, 2>> queries(q);
    vector<vector<pair<int, int>>> sweep(n + 1);
    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;

        b = n - b;
        queries[i] = {a, b};
        if (!pref1[n]) queries[i] = {0, 0};
        else if (!pref1[b] || pref1[n] <= a) queries[i] = {0, 1};
        else if (a <= b) queries[i] = {0, pref1[b] <= a && !pref2[a] && !pref2[b] ? 2 : -1};
        else {
            sweep[a].emplace_back(b, 2 * i);
            sweep[b].emplace_back(a, 2 * i + 1);
        }
    }

    FenwickTree<int> fw(n);
    vector<int> count(2 * q);
    for (int a = 0; a <= n; a++) {
        if (a) fw.update(rank[a - 1], 1);
        for (auto [b, i] : sweep[a]) count[i] = fw.prefix_sum(b);
    }

    for (int i = 0; i < q; i++) {
        auto [a, b] = queries[i];
        if (!a) {
            cout << b << "\n";
            continue;
        }

        int d = a - b;
        auto ops = [&](int c1, int c2) {
            return max((c1 + d - 1) / d * 2, (c2 + d - 1) / d * 2 + 1);
        };
        cout << max(2, min(ops(pref2[a], b - count[2 * i]), ops(pref2[b], b - count[2 * i + 1]))) << "\n";
    }
}
