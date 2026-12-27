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

template <typename T>
struct UnilateralPURQSegmentTree {
    struct Monoid {
        int h_max, len;
        long long value;

        Monoid(int h_max = 0, int len = 0, long long value = 0) : h_max(h_max), len(len), value(value) {}

        auto & operator=(const T &v) {
            h_max = value = v;
            len = 1;
            return *this;
        }

        bool covered(const Monoid &m) const {
            return h_max <= m.h_max;
        }

        void absorb(const Monoid &m) {
            value += (long long) max(h_max, m.h_max) * m.len;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            h_max = max(ml.h_max, mr.h_max);
            len = ml.len + mr.len;
        }
    };

    int n, size;
    vector<Monoid> ST;

    long long eval(Monoid m, int i) {
        auto value = 0LL;
        while (i < size && !ST[i].covered(m))
            if (ST[i << 1].covered(m)) {
                m.absorb(ST[i << 1]);
                i = i << 1 | 1;
            } else {
                value += ST[i].value - ST[i << 1].value;
                i <<= 1;
            }
        m.absorb(ST[i]);
        return value + m.value;
    }

    Monoid extend(const Monoid &ml, int i) {
        Monoid m;
        m.combine(ml, ST[i]);
        m.value = eval(ml, i);
        return m;
    }

    void pull(int i) {
        ST[i] = extend(ST[i << 1], i << 1 | 1);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void point_update(int i, const T &v) {
        i += size;
        for (ST[i] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid & point_query(int i) {
        return ST[i + size];
    }

    Monoid range_query(int l, int r, Monoid m = {}) {
        for (l += size, r += size; l < r;) {
            int b = min(countr_zero((unsigned) l), __lg(r - l));
            m = extend(m, l >> b);
            l += 1 << b;
        }
        return m;
    }

    Monoid prefix_query(int r, Monoid m = {}) {
        return range_query(0, r, m);
    }

    Monoid suffix_query(int l, Monoid m = {}) {
        return range_query(l, n, m);
    }

    Monoid & root_query() {
        return ST[1];
    }

    UnilateralPURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}

    template <template <typename...> typename Container, typename... Args>
    UnilateralPURQSegmentTree(int n, const Container<T, Args...> &a) : UnilateralPURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> h(n);
    for (auto &hi : h) cin >> hi;

    auto rev = h;
    reverse(rev.begin(), rev.end());

    FenwickTree<long long> fw(h);
    UnilateralPURQSegmentTree pref(n, h), suff(n, rev);
    while (q--) {
        int t;
        cin >> t;

        if (t == 1) {
            int l, r;
            cin >> l >> r;
            l--;

            auto ml = pref.range_query(l, r), mr = suff.range_query(n - r, n - l);
            cout << ml.value + mr.value - (long long) ml.h_max * ml.len - fw.range_sum_query(l, r) << "\n";
        } else {
            int i, w;
            cin >> i >> w;
            i--;

            h[i] += w;
            fw.update(i, w);
            pref.point_update(i, h[i]);
            suff.point_update(n - i - 1, h[i]);
        }
    }
}