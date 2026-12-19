#include <bits/stdc++.h>
using namespace std;

struct PURQSegmentTree {
    struct Monoid {
        long long minimum, maximum;

        Monoid() : minimum(LLONG_MAX), maximum(LLONG_MIN) {}

        auto & operator=(const pair<long long, long long> &v) {
            minimum = v.first;
            maximum = v.second;
            return *this;
        }

        void merge(const Monoid &ml, const Monoid &mr) {
            minimum = min(ml.minimum, mr.minimum);
            maximum = max(ml.maximum, mr.maximum);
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

    void apply(int i, const pair<long long, long long> &v) {
        ST[i] = v;
    }

    void point_update(int i, const pair<long long, long long> &v) {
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

    PURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> x(n), y(n), xs;
    for (int i = 0; i < n; i++) {
        cin >> x[i] >> y[i];
        xs.emplace_back(x[i]);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());

    PURQSegmentTree st(xs.size());
    vector<int> indices(xs.size(), -1);
    for (int i = 0; i < n; i++) {
        auto l = x[i] - 2 * y[i], r = x[i] + 2 * y[i];
        int p = lower_bound(xs.begin(), xs.end(), x[i]) - xs.begin(), ql = upper_bound(xs.begin(), xs.end(), l) - xs.begin(), qr = lower_bound(xs.begin(), xs.end(), r) - xs.begin();

        vector<int> broken;
        auto remove = [&](int j) {
            broken.emplace_back(indices[j]);
            st.point_update(j, {LLONG_MAX, LLONG_MIN});
        };
        for (int j = p + 1; j > ql;) {
            j = st.min_left(j, [&](const auto &m) { return m.maximum <= x[i]; }).first - 1;
            if (j < ql) break;
            remove(j);
        }
        for (int j = p + 1; j < qr; j++) {
            j = st.max_right(j, [&](const auto &m) { return m.minimum >= x[i]; }).first;
            if (j >= qr) break;
            remove(j);
        }
        sort(broken.begin(), broken.end());
        cout << broken.size() << " ";
        for (int j : broken) cout << j << " ";
        cout << "\n";

        st.point_update(p, {l, r});
        indices[p] = i + 1;
    }
}
