#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        static constexpr long long unit = LLONG_MIN / 4;
        array<array<long long, 5>, 5> M;

        Monoid() {
            for (int i = 0; i < 5; i++) {
                M[i].fill(unit);
                M[i][i] = 0;
            }
        }

        auto & operator=(const T &v) {
            auto [d, c] = v;
            for (auto &row : M) row.fill(unit);

            auto set = [&](int l, int r) {
                M[l][r] = (l || r ? max(c, 0) : 0) - d * (!r ? 0 : r < 3 ? 1 : 2);
            };

            set(0, 0);
            set(0, 2);
            set(0, 4);
            set(1, 0);
            set(1, 1);
            set(2, 2);
            set(3, 0);
            set(3, 3);
            set(4, 4);

            if (!~c) {
                set(0, 1);
                set(0, 3);
                set(2, 0);
                set(2, 3);
                set(4, 0);
                set(4, 1);
            }

            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            for (int i = 0; i < 5; i++) {
                M[i].fill(unit);
                for (int k = 0; k < 5; k++)
                    if (ml.M[i][k] != unit)
                        for (int j = 0; j < 5; j++)
                            if (mr.M[k][j] != unit) M[i][j] = max(M[i][j], ml.M[i][k] + mr.M[k][j]);
            }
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

    vector<int> x(n), c(n, -1);
    for (int i = 0; i < n; i++) {
        int t;
        cin >> t >> x[i];

        if (t == 2) cin >> c[i];
    }
    auto sorted = x;
    sort(sorted.begin(), sorted.end());

    vector<int> dist(n);
    for (int i = 0; i + 1 < n; i++) dist[i] = sorted[i + 1] - sorted[i];

    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) a[i] = {dist[i], 0};

    PURQSegmentTree st(n, a);
    for (int i = 0; i < n; i++) {
        int j = lower_bound(sorted.begin(), sorted.end(), x[i]) - sorted.begin();
        st.point_update(j, {dist[j], c[i]});
        cout << st.root_query().M[0][0] << "\n";
    }
}
