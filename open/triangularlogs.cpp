#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        int y, h;

        Monoid() : y(0), h(0) {}

        auto & operator=(const T &v) {
            tie(y, h) = v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            *this = ml.y >= mr.y ? ml : mr;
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

    int n, Q;
    cin >> n >> Q;

    vector<array<int, 3>> trees(n);
    for (auto &[x, y, h] : trees) cin >> x >> y >> h;
    sort(trees.begin(), trees.end());

    vector<int> xs(n);
    for (int i = 0; i < n; i++) xs[i] = exchange(trees[i][0], i);
    sort(trees.begin(), trees.end(), [&](auto &a1, auto &a2) { return a1[1] < a2[1]; });

    vector<array<int, 5>> queries(Q);
    for (int qi = 0; qi < Q; qi++) {
        auto &[yh, xl, yl, xh, q] = queries[qi];
        cin >> xl >> yl >> xh >> yh;
        q = qi;
    }
    sort(queries.begin(), queries.end());

    PURQSegmentTree<pair<int, int>> st(n);
    vector<bool> can(Q, false);
    for (int i = 0; auto [yh, xl, yl, xh, q] : queries) {
        for (; i < n && trees[i][1] <= yh; i++) {
            auto [x, y, h] = trees[i];
            st.point_update(x, {y, h});
        }

        vector<int> hs;
        for (int l = lower_bound(xs.begin(), xs.end(), xl) - xs.begin(); hs.size() < 45; l++) {
            l = st.max_right(l, [&](const auto &m) { return m.y < yl; }).first;
            if (l == n || xs[l] > xh) break;
            hs.emplace_back(st.point_query(l).h);
        }
        if (hs.size() == 45) {
            can[q] = true;
            continue;
        }

        sort(hs.begin(), hs.end());
        for (int j = 2; j < hs.size(); j++)
            if (hs[j - 2] + hs[j - 1] > hs[j]) {
                can[q] = true;
                break;
            }
    }

    for (bool b : can) cout << b << "\n";
}