#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        array<array<int, 32>, 3> pos;

        Monoid() : pos{} {}

        auto & operator=(const T &v) {
            auto &[a, p] = v;
            array<int, 32> parity;
            for (int b = 0; b < 32; b++) parity[b] = (a >> b) & 1;

            for (int k = 0; k < 3 && p[k]; k++)
                for (int b = 0; b < 32; b++) pos[k][b] = max(pos[k][b], p[k] & -parity[b]);
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            for (int k = 0; k < 3; k++)
                for (int b = 0; b < 32; b++) pos[k][b] = max(ml.pos[k][b], mr.pos[k][b]);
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

template <typename T>
struct WaveletMatrix {
    int lg;
    vector<int> mid;
    vector<vector<int>> pref;
    vector<pair<T, int>> order;

    WaveletMatrix(int n, vector<T> a) : lg(__lg(*max_element(a.begin(), a.end()) + 1) + 1), order(n) {
        mid.resize(lg);
        pref.assign(lg, vector<int>(n + 1, 0));

        vector<pair<T, int>> temp(n);
        for (int i = 0; i < n; i++) order[i] = {a[i], i};
        for (int b = lg - 1; ~b; b--) {
            for (int i = 0; i < n; i++) pref[b][i + 1] = pref[b][i] + ((order[i].first >> b) & 1);

            int zeroes = 0, ones = mid[b] = n - pref[b][n];
            for (int i = 0; i < n; i++) temp[((order[i].first >> b) & 1) ? ones++ : zeroes++] = order[i];
            order.swap(temp);
        }
    }

    tuple<T, int, int, int> quantile(int l, int r, int k) {
        T v = 0;
        for (int b = lg - 1; ~b; b--) {
            int zeroes = (r - pref[b][r]) - (l - pref[b][l]);
            if (k >= zeroes) {
                k -= zeroes;
                v |= ((T) 1) << b;
                l = pref[b][l] + mid[b];
                r = pref[b][r] + mid[b];
            } else {
                l -= pref[b][l];
                r -= pref[b][r];
            }
        }
        return {v, k, r - l, order[l + k].second};
    }

    int freq_less(int l, int r, T x) {
        int f = 0;
        for (int b = lg - 1; ~b; b--) {
            if ((x >> b) & 1) {
                f += (r - pref[b][r]) - (l - pref[b][l]);
                l = pref[b][l] + mid[b];
                r = pref[b][r] + mid[b];
            } else {
                l -= pref[b][l];
                r -= pref[b][r];
            }
        }
        return f;
    }

    int freq(int l, int r, T x) {
        if ((((T) 1) << lg) <= x) return 0;
        for (int b = lg - 1; ~b; b--) {
            if ((x >> b) & 1) {
                l = pref[b][l] + mid[b];
                r = pref[b][r] + mid[b];
            } else {
                l -= pref[b][l];
                r -= pref[b][r];
            }
        }
        return r - l;
    }

    T lower_bound(int l, int r, T x) {
        int f = freq_less(l, r, x);
        return f == r - l ? -1 : get<0>(quantile(l, r, f));
    }

    T predecessor(int l, int r, T x) {
        int f = freq_less(l, r, x);
        return !f ? -1 : get<0>(quantile(l, r, f - 1));
    }

    T successor(int l, int r, T x) {
        int f = freq_less(l, r, x) + freq(l, r, x);
        return f == r - l ? -1 : get<0>(quantile(l, r, f));
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, q;
        cin >> n >> q;

        vector<int> a(n);
        for (int &ai : a) cin >> ai;

        auto deduped = a;
        sort(deduped.begin(), deduped.end());
        deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());
        for (int &ai : a) ai = lower_bound(deduped.begin(), deduped.end(), ai) - deduped.begin();

        WaveletMatrix<int> wm(n, a);
        vector<array<int, 3>> OR(q, {0, 0, 0});
        vector<vector<array<int, 4>>> queries(n + 1);
        for (int i = 0; i < q; i++) {
            int l, r, u, v;
            cin >> l >> r >> u >> v;

            auto [x, o1, len1, _] = wm.quantile(l - 1, r, u - 1);
            auto [y, o2, len2, __] = wm.quantile(l - 1, r, v - 1);
            if (x == y) {
                for (int j = 0; j < min(3, v - u + 1); j++) OR[i][j] |= deduped[x];
                continue;
            }
            for (int j = 0; j < min(3, len1 - o1); j++) OR[i][j] |= deduped[x];
            for (int j = 0; j < min(3, o2 + 1); j++) OR[i][j] |= deduped[y];
            if (x + 1 < y) queries[r].push_back({l, x + 1, y, i});
        }

        int m = deduped.size(), size = 100;
        vector<array<int, 3>> p(m, {0, 0, 0});
        PURQSegmentTree<pair<int, array<int, 3>>> st((m + size - 1) / size);
        for (int r = 1; r <= n; r++) {
            int z = a[r - 1];
            st.point_update(z / size, {deduped[z], p[z] = {r, p[z][0], p[z][1]}});
            for (auto [l, x, y, i] : queries[r]) {
                auto add = [&](int z) {
                    for (int k = 0; k < 3 && p[z][k] >= l; k++) OR[i][k] |= deduped[z];
                };
                while (x < y && x % size) add(x++);
                while (x < y && y % size) add(--y);
                if (x == y) continue;

                auto pos = st.range_query(x / size, y / size).pos;
                for (int k = 0; k < 3; k++)
                    for (int b = 0; b < 30; b++) OR[i][k] |= (pos[k][b] >= l) << b;
            }
        }
        for (auto [ft1, ft2, ft3] : OR) cout << (long long) ft1 + ft2 + ft3 << "\n";
    }
}
