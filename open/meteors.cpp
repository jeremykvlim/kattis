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

        auto & operator+=(const Monoid &monoid) {
            weight = min({weight, monoid.weight, {xll.first - monoid.xlr.first, xll.second}, {monoid.xrl.first - xrr.first, monoid.xrl.second}});
            xll = min(xll, monoid.xll);
            xlr = max(xlr, monoid.xlr);
            xrl = min(xrl, monoid.xrl);
            xrr = max(xrr, monoid.xrr);
            return *this;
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

    void point_update(int i) {
        for (ST[i += n] = {ST[i + n].xll.first, ST[i + n].xrl.first, i, true}; i > 1; i >>= 1) pull(i >> 1);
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

    PURQSegmentTree(int n, const vector<pair<int, int>> &a) : n(n), ST(2 * n) {
        for (int i = 0; i < a.size(); i++) {
            auto [t, x] = a[i];
            ST[i + n] = {x - t, x + t, i};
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

    PURQSegmentTree st(bit_ceil((unsigned) n), meteors);
    auto dist = 0LL;
    for (;;) {
        auto [d, i] = st[1].weight;
        dist = max(dist, d);
        if (!~i) break;
        st.point_update(i);
    }
    cout << dist / 2 << (dist & 1 ? ".5" : ".0");
}