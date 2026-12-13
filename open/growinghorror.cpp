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

    auto total = 0LL;
    vector<int> w(n), count(n + 1, 0);
    vector<long long> sum(n + 1, 0);
    for (int &wi : w) {
        cin >> wi;

        total += wi;
        count[wi]++;
        sum[wi] += wi;
    }

    FenwickTree<int> fw_c(count);
    FenwickTree<long long> fw_s(sum);
    while (q--) {
        int i, x;
        cin >> i >> x;
        i--;

        fw_c.update(w[i], -1);
        fw_s.update(w[i], -w[i]);
        total -= w[i];
        w[i] = x;
        total += w[i];
        fw_s.update(w[i], w[i]);
        fw_c.update(w[i], 1);
        int l = fw_c.lower_bound(1), r = fw_c.lower_bound(n), m = l + (r - l) / 2, c = fw_c.prefix_sum(m + 1);
        auto s = fw_s.prefix_sum(m + 1);
        cout << (long long) c * r - s + total - s - (long long) (n - c) * l - (r - l) << "\n";
    }
}