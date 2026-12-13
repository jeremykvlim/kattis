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

    int n, k;
    cin >> n >> k;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<vector<int>> adj_list(n + 1);
    for (int i = 2; i <= n; i++) {
        int b;
        cin >> b;

        adj_list[b].emplace_back(i);
    }

    vector<int> in(n + 1), out(n + 1);
    int count = 0;
    auto dfs = [&](auto &&self, int v = 1) -> void {
        in[v] = count++;
        for (int u : adj_list[v]) self(self, u);
        out[v] = count;
    };
    dfs(dfs);

    FenwickTree<int> fw(n);
    int slack = 0, j = 1;
    for (int i = n; i; i--) {
        if (a[i] < fw.range_sum_query(in[i] + 1, out[i])) slack++;
        else fw.update(in[i], 1);

        if (slack == n - k) {
            j = i;
            break;
        }
    }

    if (slack < n - k) {
        cout << -1;
        exit(0);
    }

    for (int i = 1; i < j; i++) cout << i << " ";
    for (int i = n; i >= j; i--) cout << i << " ";
}
