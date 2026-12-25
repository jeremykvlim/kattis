#include <bits/stdc++.h>
using namespace std;

template <int BLOCK_SIZE = 32>
struct KineticSegmentTree {
    static inline int time, limit;

    struct Monoid {
        int index, melt, count, slope, start;

        Monoid() : index(-1), melt(INT_MAX), count(0), slope(0), start(0) {}

        bool operator==(const Monoid &) const = default;

        auto & operator=(const array<int, 3> &v) {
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

        void schedule(const Monoid &m) {
            int r = min(limit, melt - 1);
            if (r <= time || m.eval(r) >= eval(r)) return;
            auto d = m.eval(0).first - eval(0).first;
            int gap = m.slope - slope;
            melt = (d + gap - 1) / gap;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            *this = ml.eval(time) > mr.eval(time) ? mr : ml;
            count = ml.count + mr.count;
            melt = min(ml.melt, mr.melt);
        }

        bool remove(const Monoid &m) {
            if (index == m.index) return false;
            count -= m.count;
            return true;
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST, leaves;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
        ST[i].schedule(ST[i << 1]);
        ST[i].schedule(ST[i << 1 | 1]);
    }

    void pull_block(int k) {
        int l = k * BLOCK_SIZE, r = min(n, l + BLOCK_SIZE);
        auto &m = ST[k + size] = Monoid();
        for (int i = l; i < r; i++) m = m + leaves[i];
        for (int i = l; i < r; i++) m.schedule(leaves[i]);
    }

    void build() {
        for (int k = 0; k * BLOCK_SIZE < n; k++) pull_block(k);
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const array<int, 3> &v) {
        leaves[i] = v;
    }

    void advance(int t, int i = 1) {
        time = t;
        if (ST[i].melt > time) return;
        if (i >= size) {
            pull_block(i - size);
            return;
        }
        advance(t, i << 1);
        advance(t, i << 1 | 1);
        pull(i);
    }

    void point_update(int i, const array<int, 3> &v) {
        int k = i / BLOCK_SIZE + size;
        auto leaf = leaves[i], prev = ST[k];
        apply(i, v);

        auto &m = ST[k];
        if (~leaf.index && !m.remove(leaf)) pull_block(k - size);
        else {
            auto temp = m;
            m = m + leaves[i];
            m.schedule(temp);
            m.schedule(leaves[i]);
        }

        for (; k > 1 && ST[k] != prev; k >>= 1) {
            prev = ST[k >> 1];
            pull(k >> 1);
        }
    }

    Monoid & point_query(int i) {
        return leaves[i];
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (; l < r && l % BLOCK_SIZE; l++) ml = ml + leaves[l];
        for (; l < r && r % BLOCK_SIZE; r--) mr = leaves[r - 1] + mr;
        for (l = l / BLOCK_SIZE + size, r = r / BLOCK_SIZE + size; l < r; l >>= 1, r >>= 1) {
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
        Monoid monoid;
        auto scan = [&](int r) {
            for (; l < r; l++) {
                auto m = monoid + leaves[l];
                if (!valid(m)) return true;
                monoid = m;
            }
            return false;
        };
        if (scan(min(n, (l + BLOCK_SIZE - 1) / BLOCK_SIZE * BLOCK_SIZE)) || l == n) return {l, monoid};

        l = l / BLOCK_SIZE + size;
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
                l = (l - size) * BLOCK_SIZE;
                scan(n);
                return {l, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) {
        Monoid monoid;
        auto scan = [&](int l) {
            for (; l < r; r--) {
                auto m = leaves[r - 1] + monoid;
                if (!valid(m)) return true;
                monoid = m;
            }
            return false;
        };
        if (scan(r / BLOCK_SIZE * BLOCK_SIZE) || !r) return {r, monoid};

        r = r / BLOCK_SIZE + size;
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
                r = min(n, (r - size + 1) * BLOCK_SIZE);
                scan(0);
                return {r, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    KineticSegmentTree(int n, int t, const vector<array<int, 3>> &a) : n(n), size(bit_ceil((unsigned) (n + BLOCK_SIZE - 1) / BLOCK_SIZE)), leaves(n), ST(2 * size) {
        time = 0;
        limit = t;
        for (int i = 0; i < a.size(); i++) apply(i, a[i]);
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

    KineticSegmentTree<8> kst(n, n, racers);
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