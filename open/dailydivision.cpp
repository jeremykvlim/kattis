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

    auto sum = 0LL;
    vector<long long> a(n);
    for (auto &ai : a) {
        cin >> ai;

        sum += ai;
    }

    FenwickTree<long long> fw(a);
    while (q--) {
        int i, x;
        cin >> i >> x;

        auto diff = x - a[i];
        a[i] = x;
        sum += diff;
        fw.update(i, diff);

        int l = -1, r = n, m;
        long long pref_l, pref_r;
        while (l + 1 < r) {
            m = l + (r - l) / 2;

            pref_l = fw.prefix_sum(m), pref_r = sum - a[m] - pref_l;

            if (pref_l < pref_r) l = m;
            else r = m;
        }

        if (!~l) cout << "0\n";
        else {
            pref_l = fw.prefix_sum(l + 1);
            pref_r = sum - a[l + 1] - pref_l;
            auto diff1 = (pref_l - pref_r) + ((a[l + 1] & 1) * (pref_l == pref_r ? 1 : -1));
            pref_l -= a[l];
            pref_r += a[l + 1];
            auto diff2 = (pref_r - pref_l) + ((a[l] & 1) * (pref_l == pref_r ? 1 : -1));
            cout << (diff1 < diff2 ? l + 1 : l) << "\n";
        }
    }
}
