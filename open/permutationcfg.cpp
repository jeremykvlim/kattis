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

    int n, s, Q;
    cin >> n >> s >> Q;

    vector<int> perm(n), indices(n + 1);
    for (int i = 0; i < n; i++) {
        cin >> perm[i];

        indices[perm[i]] = i;
    }

    int a_max = 0;
    vector<array<int, 3>> queries(Q);
    for (int q = 0; q < Q; q++) {
        int k, a;
        cin >> k >> a;

        a_max = max(a_max, a);
        queries[q] = {a, k, q};
    }
    sort(queries.begin(), queries.end());

    int a_curr = 0, i = 0;
    vector<int> answers(Q);
    FenwickTree<int> fw1(n + 1);
    vector<array<int, 4>> sweep;
    auto dfs = [&](auto &&self, int prev, int depth) -> void {
        if (depth == 1) {
            for (; i < Q && queries[i][0] <= a_curr + prev; i++) {
                auto [a, k, q] = queries[i];
                answers[q] += fw1.range_sum_query(k, n + 1);
                if (prev >= k) sweep.push_back({prev, a - a_curr, k, q});
            }
            fw1.update(prev, 1);
            a_curr += prev;
            return;
        }

        for (int p : perm)
            if (p <= prev) {
                self(self, p, depth - 1);
                if (a_curr >= a_max) return;
            }
    };
    dfs(dfs, n, s);

    FenwickTree<int> fw2(n + 1);
    sort(sweep.begin(), sweep.end());
    i = 0;
    for (int j = 1; j <= n; j++) {
        fw2.update(indices[j], 1);
        for (; i < sweep.size() && sweep[i][0] == j; i++) {
            auto [p, diff, k, q] = sweep[i];
            answers[q] += fw2.prefix_sum(indices[k] + 1) <= diff;
        }
    }
    for (int answer : answers) cout << answer << "\n";
}
