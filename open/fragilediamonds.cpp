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

        auto & operator+=(const Monoid &monoid) {
            minimum = min(minimum, monoid.minimum);
            maximum = max(maximum, monoid.maximum);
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

    void point_update(int i, const pair<long long, long long> &v) {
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

    template <typename F>
    int min_left(int r, F valid) {
        if (!r) return 0;

        r += n;

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < n) {
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return r + 1 - n;
            }

            monoid = m;
        } while ((r & -r) != r);

        return 0;
    }

    template <typename F>
    int max_right(int l, F valid) {
        if (l == n) return n;

        l += n;

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < n) {
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return l - n;
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return n;
    }

    auto & operator[](int i) {
        return ST[i];
    }

    PURQSegmentTree(int n) : n(n), ST(2 * n) {}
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

    PURQSegmentTree st(bit_ceil(xs.size()));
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
            j = st.min_left(j, [&](const auto &m) { return m.maximum <= x[i]; }) - 1;
            if (j < ql) break;
            remove(j);
        }
        for (int j = p + 1; j < qr; j++) {
            j = st.max_right(j, [&](const auto &m) { return m.minimum >= x[i]; });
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