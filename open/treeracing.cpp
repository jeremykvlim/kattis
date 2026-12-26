#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct KineticPURQSegmentTree {
    static inline int time, limit;

    struct Monoid {
        int index, melt, count, slope, start;

        Monoid() : index(-1), melt(INT_MAX), count(0), slope(0), start(0) {}

        bool operator==(const Monoid &) const = default;

        auto & operator=(const T &v) {
            index = v[0];
            count = ~index ? 1 : 0;
            slope = v[1];
            start = v[2];
            return *this;
        }

        pair<long long, int> eval(int t) const {
            if (!~index) return {LLONG_MAX, 0};
            return {(long long) -slope * (t - start), -slope};
        }

        bool stable(int t) const {
            return t < melt;
        }

        void schedule(const Monoid &m) {
            int r = min(limit, melt - 1);
            if (r <= time || m.eval(r) >= eval(r)) return;
            auto d = m.eval(time).first - eval(time).first;
            int gap = m.slope - slope;
            melt = time + (d + gap - 1) / gap;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            *this = ml.eval(time) > mr.eval(time) ? mr : ml;
            count = ml.count + mr.count;
            melt = min(ml.melt, mr.melt);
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
        ST[i].schedule(ST[i << 1]);
        ST[i].schedule(ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void advance(int t, int i = 1) {
        time = t;
        if (i < size && !ST[i].stable(t)) {
            advance(t, i << 1);
            advance(t, i << 1 | 1);
            pull(i);
        }
    }

    void point_update(int i, const T &v) {
        i += size;
        auto prev = ST[i];
        for (ST[i] = v; i > 1 && ST[i] != prev; i >>= 1) {
            prev = ST[i >> 1];
            pull(i >> 1);
        }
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

    KineticPURQSegmentTree(int n, int t) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {
        time = 0;
        limit = t;
    }

    template <template <typename...> typename Container, typename... Args>
    KineticPURQSegmentTree(int n, int t, const Container<T, Args...> &a) : KineticPURQSegmentTree(n, t) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> adj_list(n + 1);
    for (int _ = 0; _ < n - 1; _++) {
        int a, b;
        cin >> a >> b;

        adj_list[a].emplace_back(b);
        adj_list[b].emplace_back(a);
    }

    vector<int> p(m), t(m);
    for (int i = 0; i < m; i++) cin >> p[i] >> t[i];

    int e, c;
    cin >> e >> c;

    vector<int> x(c);
    for (int &xi : x) cin >> xi;

    vector<int> depth(n + 1, 0), in(n + 1), out(n + 1);
    int count = 0;
    auto dfs = [&](auto &&self, int v, int prev = -1) -> void {
        in[v] = count++;
        for (int u : adj_list[v])
            if (u != prev) {
                depth[u] = depth[v] + 1;
                self(self, u, v);
            }
        out[v] = count;
    };
    dfs(dfs, e);

    vector<array<int, 3>> racers(n, {-1, 0, 0});
    for (int i = 0; i < m; i++) racers[in[p[i]]] = {i, t[i], n - depth[p[i]]};

    KineticPURQSegmentTree kst(n, n, racers);
    sort(x.begin(), x.end(), [&](int a, int b) { return depth[a] > depth[b]; });
    for (int v : x) {
        kst.advance(n - depth[v]);
        for (;;) {
            auto monoid = kst.range_query(in[v], out[v]);
            if (monoid.count <= k) break;
            kst.point_update(in[p[monoid.index]], {-1, 0, 0});
        }
    }

    for (int i = 0; i < m; i++) cout << (~kst.point_query(in[p[i]]).index ? (long long) t[i] * depth[p[i]] : -1) << "\n";
}