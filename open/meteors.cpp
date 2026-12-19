#include <bits/stdc++.h>
using namespace std;

struct PURQSegmentTree {
    struct Monoid {
        pair<long long, int> xll, xlr, xrl, xrr, weight;

        Monoid() : xll{1e18, -1}, xlr{-1e18, -1}, xrl{1e18, -1}, xrr{-1e18, -1}, weight{1e18, -1} {}

        Monoid(long long xl, long long xr, int i, bool active = false) : Monoid() {
            if (active) {
                xlr = {xl, i};
                xrr = {xr, i};
                weight = {-2 * xl, -1};
            } else {
                xll = {xl, i};
                xrl = {xr, i};
                weight = {2 * xr, i};
            }
        }

        void merge(const Monoid &ml, const Monoid &mr) {
            xll = min(ml.xll, mr.xll);
            xlr = max(ml.xlr, mr.xlr);
            xrl = min(ml.xrl, mr.xrl);
            xrr = max(ml.xrr, mr.xrr);
            weight = min(ml.weight, mr.weight);
            if (~ml.xll.second && ~mr.xlr.second) weight = min(weight, {ml.xll.first - mr.xlr.first, ml.xll.second});
            if (~ml.xrr.second && ~mr.xrl.second) weight = min(weight, {mr.xrl.first - ml.xrr.first, mr.xrl.second});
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

    void apply(int i) {
        auto &m = ST[i];
        m = {m.xll.first, m.xrl.first, i - size, true};
    }

    void point_update(int i) {
        i += size;
        for (apply(i); i > 1; i >>= 1) pull(i >> 1);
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

    PURQSegmentTree(int n, const vector<pair<int, int>> &a) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {
        for (int i = 0; i < a.size(); i++) {
            auto [t, x] = a[i];
            ST[i + size] = {(long long) x - t, (long long) x + t, i};
        }
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> meteors(n);
    for (auto &[t, x] : meteors) cin >> t >> x;
    sort(meteors.begin(), meteors.end());

    PURQSegmentTree st(n, meteors);
    auto dist = 0LL;
    for (;;) {
        auto [d, i] = st.root_query().weight;
        dist = max(dist, d);
        if (!~i) break;
        st.point_update(i);
    }
    cout << dist / 2 << (dist & 1 ? ".5" : ".0");
}
