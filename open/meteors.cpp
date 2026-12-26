#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        pair<long long, int> xll, xlr, xrl, xrr, weight;

        Monoid() : xll{1e18, -1}, xlr{-1e18, -1}, xrl{1e18, -1}, xrr{-1e18, -1}, weight{1e18, -1} {}

        auto & operator=(const T &v) {
            auto [t, x, i] = v;
            *this = Monoid();
            if (i < 0) {
                xlr = {x - t, ~i};
                xrr = {x + t, ~i};
                weight = {-2LL * (x - t), -1};
            } else {
                xll = {x - t, i};
                xrl = {x + t, i};
                weight = {2LL * (x + t), i};
            }
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            xll = min(ml.xll, mr.xll);
            xlr = max(ml.xlr, mr.xlr);
            xrl = min(ml.xrl, mr.xrl);
            xrr = max(ml.xrr, mr.xrr);
            weight = min(ml.weight, mr.weight);
            if (~ml.xll.second && ~mr.xlr.second) weight = min(weight, {ml.xll.first - mr.xlr.first, ml.xll.second});
            if (~ml.xrr.second && ~mr.xrl.second) weight = min(weight, {mr.xrl.first - ml.xrr.first, mr.xrl.second});
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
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

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) {
        return range_query(l, n);
    }

    Monoid & root_query() {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) {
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
    pair<int, Monoid> min_left(int r, F valid) {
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

    PURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}

    template <template <typename...> typename Container, typename... Args>
    PURQSegmentTree(int n, const Container<T, Args...> &a) : PURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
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

    vector<array<int, 3>> a(n);
    for (int i = 0; i < n; i++) {
        auto [t, x] = meteors[i];
        a[i] = {t, x, i};
    }

    PURQSegmentTree st(n, a);
    auto dist = 0LL;
    for (;;) {
        auto [d, i] = st.root_query().weight;
        dist = max(dist, d);
        if (!~i) break;
        a[i][2] = ~i;
        st.point_update(i, a[i]);
    }
    cout << dist / 2 << (dist & 1 ? ".5" : ".0");
}
