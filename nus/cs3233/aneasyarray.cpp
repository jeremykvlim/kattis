#include <bits/stdc++.h>
using namespace std;

struct PURQSegmentTree {
    struct Monoid {
        int min1, min2, max1, max2;

        Monoid() : min1(INT_MAX), min2(INT_MAX), max1(INT_MIN), max2(INT_MIN) {}

        auto & operator=(const int &v) {
            min1 = max1 = v;
            min2 = INT_MAX;
            max2 = INT_MIN;
            return *this;
        }

        void merge(const Monoid &ml, const Monoid &mr) {
            min1 = min(ml.min1, mr.min1);
            min2 = min({max(ml.min1, mr.min1), ml.min2, mr.min2});
            max1 = max(ml.max1, mr.max1);
            max2 = max({min(ml.max1, mr.max1), ml.max2, mr.max2});
        }

        friend Monoid operator+(const Monoid &ml, const Monoid &mr) {
            Monoid m;
            m.merge(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i].merge(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const int &v) {
        ST[i] = v;
    }

    void point_update(int i, const int &v) {
        i += size;
        for (apply(i, v); i > 1; i >>= 1) pull(i >> 1);
    }

    const Monoid & point_query(int i) const {
        return ST[i + size];
    }

    Monoid range_query(int l, int r) const {
        Monoid ml, mr;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) const {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) const {
        return range_query(l, n);
    }

    const Monoid & root_query() const {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) const {
        if (l == n) return {n, {}};

        l += size;

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < size) {
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return {l - size, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) const {
        if (!r) return {0, {}};

        r += size;

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < size) {
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return {r + 1 - size, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    PURQSegmentTree(int n, const vector<int> &a) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {
        for (int i = 0; i < a.size(); i++) apply(i + size, a[i]);
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    for (int &ai : a) cin >> ai;

    PURQSegmentTree st(n, a);
    while (q--) {
        int l, r;
        cin >> l >> r;

        auto v = (long long) a[l - 1] * a[r - 1];
        auto s = st.range_query(l, r - 1);
        cout << max({v * s.min1 * s.min2, v * s.min1 * s.max1, v * s.max1 * s.max2}) << "\n";
    }
}
