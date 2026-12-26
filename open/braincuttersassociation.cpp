#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        T l, r;

        Monoid() : l(numeric_limits<T>::max()), r(numeric_limits<T>::lowest()) {}

        auto & operator=(const T &v) {
            if (!~v) *this = Monoid();
            else l = r = v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            l = min(ml.l, mr.l);
            r = max(ml.r, mr.r);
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

    int q;
    cin >> q;

    vector<int> C, D;
    vector<array<int, 3>> queries(q);
    for (auto &[t, c, d] : queries) {
        cin >> t >> c >> d;

        if (t == 1 || t == 2) {
            C.emplace_back(c);
            D.emplace_back(d);
        } else if (t == 3) {
            C.emplace_back(c);
            C.emplace_back(d);
        } else {
            D.emplace_back(c);
            D.emplace_back(d);
        }
    }
    sort(C.begin(), C.end());
    C.erase(unique(C.begin(), C.end()), C.end());
    sort(D.begin(), D.end());
    D.erase(unique(D.begin(), D.end()), D.end());

    int n = C.size(), m = D.size();
    PURQSegmentTree<int> st_c(2 * n), st_d(2 * m);
    vector<map<int, int>> counts_c(n), counts_d(m);
    auto update = [&](const auto &counts, auto &st, int i) {
        if (counts[i].empty()) {
            st.point_update(2 * i, -1);
            st.point_update(2 * i + 1, -1);
        } else {
            st.point_update(2 * i, counts[i].begin()->first);
            st.point_update(2 * i + 1, counts[i].rbegin()->first);
        }
    };

    for (auto [t, c, d] : queries) {
        auto query = [&](const auto &v, auto &st) {
            auto [l, r] = st.range_query(2 * (lower_bound(v.begin(), v.end(), c) - v.begin()), 2 * (upper_bound(v.begin(), v.end(), d) - v.begin()));
            if (l == INT_MAX) cout << "Enginn!\n";
            else cout << l << " " << r << "\n";
        };

        if (t == 1) {
            int i = lower_bound(C.begin(), C.end(), c) - C.begin();
            counts_c[i][d]++;
            update(counts_c, st_c, i);

            int j = lower_bound(D.begin(), D.end(), d) - D.begin();
            counts_d[j][c]++;
            update(counts_d, st_d, j);
        } else if (t == 2) {
            int i = lower_bound(C.begin(), C.end(), c) - C.begin();
            counts_c[i][d]--;
            if (!counts_c[i][d]) counts_c[i].erase(d);
            update(counts_c, st_c, i);

            int j = lower_bound(D.begin(), D.end(), d) - D.begin();
            counts_d[j][c]--;
            if (!counts_d[j][c]) counts_d[j].erase(c);
            update(counts_d, st_d, j);
        } else if (t == 3) query(C, st_c);
        else query(D, st_d);
    }
}
