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

struct PURQSegmentTree {
    struct Monoid {
        long long value, sum, pref, suff;

        Monoid() : value(0), sum(0), pref(0), suff(0) {}

        auto &operator=(const long long &v) {
            sum = v;
            value = pref = suff = max(0LL, v);
            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            Monoid m;
            m.value = max(max(value, monoid.value), suff + monoid.pref);
            m.sum = sum + monoid.sum;
            m.pref = max(pref, sum + monoid.pref);
            m.suff = max(monoid.suff, monoid.sum + suff);
            return *this = m;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void build() {
        for (int i = n - 1; i; i--) pull(i);
    }

    void point_update(int i, const long long &v) {
        for (ST[i += n] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }
        
        return ml + mr;
    }

    auto & operator[](int i) {
        return ST[i];
    }

    PURQSegmentTree(int n, const vector<long long> &a) : n(n), ST(2 * n) {
        for (int i = 0; i < a.size(); i++) ST[i + n] = a[i];
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> h(n + 1);
    for (int i = 0; i <= n; i++) cin >> h[i];

    auto fun = [&](int i) {
        auto d = h[i] - h[i + 1];
        return h[i] >= h[i + 1] ? d * d : -d * d;
    };
    vector<long long> f(n);
    for (int i = 0; i < n; i++) f[i] = fun(i);

    vector<long long> cost(n);
    for (int i = 0; i < n; i++) cost[i] = h[i] + h[i + 1];
    FenwickTree<long long> fw(cost);
    PURQSegmentTree st(n, f);
    while (q--) {
        int t;
        cin >> t;

        if (!t) {
            int i;
            long long v;
            cin >> i >> v;

            auto d = v - h[i];
            h[i] = v;
            if (i) {
                st.point_update(i - 1, f[i - 1] = fun(i - 1));
                fw.update(i - 1, d);
            }
            if (i < n) {
                st.point_update(i, f[i] = fun(i));
                fw.update(i, d);
            }
        } else {
            int x;
            long long k;
            cin >> x >> k;
            cout << st.range_query(0, fw.upper_bound(fw.prefix_sum(x) + k)).value << "\n";
        }
    }
}