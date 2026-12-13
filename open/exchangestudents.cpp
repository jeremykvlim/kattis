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

    int n;
    cin >> n;

    vector<int> g(n), h(n);
    for (int &gi : g) cin >> gi;
    for (int &hi : h) cin >> hi;

    vector<int> ones(n, 1);
    FenwickTree<int> fw_g(ones), fw_h(ones);

    vector<int> ranks_g(n), ranks_h(n);
    iota(ranks_g.begin(), ranks_g.end(), 0);
    iota(ranks_h.begin(), ranks_h.end(), 0);
    stable_sort(ranks_g.begin(), ranks_g.end(), [&](int i, int j) { return g[i] < g[j]; });
    stable_sort(ranks_h.begin(), ranks_h.end(), [&](int i, int j) { return h[i] < h[j]; });

    vector<int> indices(n);
    for (int i = 0; i < n; i++) indices[ranks_g[i]] = i;

    auto s = 0LL;
    for (int i = 0; i < n; i++) {
        s += abs(fw_g.prefix_sum(ranks_g[i]) - fw_h.prefix_sum(ranks_h[i]));
        fw_g.update(ranks_g[i], -1);
        fw_h.update(ranks_h[i], -1);
    }
    cout << s << "\n";
    s = min(s, (long long) 2e5);

    list<int> pos(n);
    iota(pos.begin(), pos.end(), 0);
    vector<list<int>::iterator> its(n);
    for (auto it = pos.begin(); it != pos.end(); it++) its[*it] = it;

    for (int k = 0; k < n; k++) {
        int gi = ranks_g[k], hi = ranks_h[k];

        auto exchange = [&](auto l) {
            while (*l != hi) {
                auto r = next(l);
                while (g[*l] == g[*r]) r++;
                while (l != r) {
                    int i = *prev(r), j = *r;
                    cout << i + 1 << " " << j + 1 << "\n";

                    swap(g[i], g[j]);
                    swap(indices[i], indices[j]);
                    swap(ranks_g[indices[i]], ranks_g[indices[j]]);
                    if (!--s) exit(0);
                    r--;
                }
                l++;
            }
        };

        if (gi < hi) exchange(its[gi]);
        else exchange(make_reverse_iterator(next(its[gi])));

        pos.erase(its[hi]);
    }
}
