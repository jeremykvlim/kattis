#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PersistentPURQSegmentTree {
    struct Monoid {
        T sum;

        Monoid() : sum(0) {}

        auto & operator=(const T &v) {
            sum += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            sum = ml.sum + mr.sum;
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<int> roots;
    vector<Monoid> ST;
    vector<pair<int, int>> children;

    void pull(int i) {
        auto [cl, cr] = children[i];
        ST[i].combine(ST[cl], ST[cr]);
    }

    void build() {
        for (int i = size - 1; i; i--) {
            children[i] = {i << 1, i << 1 | 1};
            pull(i);
        }
    }

    int point_update(int i, const int &v, int pos) {
        i = roots[i];
        int root = ST.size();
        roots.emplace_back(root);

        for (int k = size >> 1; k; k >>= 1) {
            auto [cl, cr] = children[i];
            ST.emplace_back();
            i = exchange(pos & k ? cr : cl, ST.size());
            children.emplace_back(cl, cr);
        }

        children.emplace_back(0, 0);
        ST.emplace_back(ST[i]);
        i = ST.size() - 1;
        for (ST[i] = v; i > root; i--) pull(i - 1);
        return roots.size() - 1;
    }

    Monoid & point_query(int i, int pos) {
        i = roots[i];
        for (int k = size >> 1; i && k; k >>= 1) i = pos & k ? children[i].second : children[i].first;
        return ST[i];
    }

    Monoid range_query(int i, int l, int r) {
        l = max(l, 0);
        r = min(r, n);
        if (l >= r) return {};

        i = roots[i];
        if (!l && r == n) return ST[i];

        int k = size >> 1;
        for (; i && k && !((l ^ (r - 1)) & k); k >>= 1) {
            auto [cl, cr] = children[i];
            i = l & k ? cr : cl;
        }
        if (!i || !k || r - l == 2 * k) return ST[i];

        auto [cl, cr] = children[i];
        Monoid ml, mr;
        for (int b = k >> 1; b && cl && (l & (2 * b - 1)); b >>= 1) {
            auto [cll, clr] = children[cl];
            if (l & b) cl = clr;
            else {
                ml = ST[clr] + ml;
                cl = cll;
            }
        }
        for (int b = k >> 1; b && cr && (r & (2 * b - 1)); b >>= 1) {
            auto [crl, crr] = children[cr];
            if ((r - 1) & b) {
                mr = mr + ST[crl];
                cr = crr;
            } else cr = crl;
        }

        ml = ST[cl] + ml;
        mr = mr + ST[cr];
        return ml + mr;
    }

    Monoid prefix_query(int i, int r) {
        return range_query(i, 0, r);
    }

    Monoid suffix_query(int i, int l) {
        return range_query(i, l, n);
    }

    Monoid & root_query(int i) {
        return ST[roots[i]];
    }

    template <typename F>
    pair<int, Monoid> max_right(int i, int l, F valid) {
        if (l == n) return {n, {}};

        i = roots[i];
        array<int, 32> right;
        int k = size;
        while (l & (k - 1)) {
            k >>= 1;
            auto [cl, cr] = children[i];
            if (l & k) i = cr;
            else {
                right[countr_zero((unsigned) k)] = cr;
                i = cl;
            }
        }

        Monoid monoid;
        for (;;) {
            auto m = monoid + ST[i];
            if (!valid(m)) {
                for (k >>= 1; k; k >>= 1) {
                    auto [cl, cr] = children[i];
                    m = monoid + ST[cl];
                    if (valid(m)) {
                        monoid = m;
                        l += k;
                        i = cr;
                    } else i = cl;
                }
                return {l, monoid};
            }

            monoid = m;
            l += k;
            if (l >= n) return {n, monoid};
            k = l & -l;
            i = right[countr_zero((unsigned) k)];
        }
    }

    template <typename F>
    pair<int, Monoid> min_left(int i, int r, F valid) {
        if (!r) return {0, {}};

        i = roots[i];
        array<int, 32> left;
        int k = size;
        while (r & (k - 1)) {
            k >>= 1;
            auto [cl, cr] = children[i];
            if ((r - 1) & k) {
                left[countr_zero((unsigned) k)] = cl;
                i = cr;
            } else i = cl;
        }

        Monoid monoid;
        for (;;) {
            auto m = ST[i] + monoid;
            if (!valid(m)) {
                for (k >>= 1; k; k >>= 1) {
                    auto [cl, cr] = children[i];
                    m = ST[cr] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r -= k;
                        i = cl;
                    } else i = cr;
                }
                return {r, monoid};
            }

            monoid = m;
            r -= k;
            if (!r) return {0, monoid};
            k = r & -r;
            i = left[countr_zero((unsigned) k)];
        }
    }

    PersistentPURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), roots{0}, ST(1), children{{0, 0}} {}

    template <template <typename...> typename Container, typename... Args>
    PersistentPURQSegmentTree(int n, const Container<T, Args...> &a) : PersistentPURQSegmentTree(n) {
        roots[0] = 1;
        ST.resize(2 * size);
        children.resize(2 * size);
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

template <typename T>
struct BottleneckTree {
    vector<int> parent;
    vector<pair<T, int>> weight;

    BottleneckTree(int n) : parent(n, -1), weight(n, {numeric_limits<T>::max(), -1}) {}

    void rotate(int v) {
        int p = parent[v];
        swap(weight[v], weight[p]);
        parent[v] = parent[p];
        parent[p] = v;
    }

    void skip(int v) {
        int p = parent[v];
        parent[v] = parent[p];
    }

    int access(int v) {
        int root = v;
        while (~parent[v]) {
            int p = parent[v], g = parent[p];
            root = p;

            if (weight[v] <= weight[p]) rotate(v);
            else {
                if (weight[p] > weight[g]) skip(p);
                else if (weight[g] <= weight[v]) rotate(p);
                skip(v);
            }
        }
        return root;
    }

    bool connected(int u, int v) {
        if (u == v) return true;
        access(u);
        return access(v) == u;
    }

    int add(int u, int v, pair<T, int> w) {
        if (u == v) return w.second;

        if (connected(u, v)) {
            if (w < weight[u]) swap(w, weight[u]);
            return w.second;
        }

        parent[u] = v;
        weight[u] = w;
        return -1;
    }

    bool remove(int u, int v, pair<T, int> w) {
        if (u == v || !connected(u, v) || weight[u] != w) return false;

        parent[u] = -1;
        weight[u] = {numeric_limits<T>::max(), -1};
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<array<int, 3>> edges(m);
        vector<int> weights(m);
        for (int i = 0; i < m; i++) {
            cin >> edges[i][0] >> edges[i][1] >> edges[i][2];

            weights[i] = edges[i][2];
        }
        sort(edges.begin(), edges.end(), [](auto a1, auto a2) { return a1[2] > a2[2]; });
        sort(weights.begin(), weights.end());

        BottleneckTree<int> bt(n + 1);
        PersistentPURQSegmentTree<int> pst(m);
        vector<int> version(m + 1, 0);
        for (int i = 0; i < m; i++) {
            auto [xi, yi, wi] = edges[i];
            version[i + 1] = pst.point_update(version[i], wi, m - i - 1);

            int j = bt.add(xi, yi, {wi, i});
            if (j != -1) {
                auto [xj, yj, wj] = edges[j];
                version[i + 1] = pst.point_update(version[i + 1], -wj, m - j - 1);
            }
        }

        int q;
        cin >> q;

        int c = 0;
        while (q--) {
            int l, h;
            cin >> l >> h;

            int i = weights.end() - lower_bound(weights.begin(), weights.end(), l - c);
            c = pst.range_query(version[i], 0, upper_bound(weights.begin(), weights.end(), h - c) - weights.begin()).sum;
            cout << c << "\n";
        }
    }
}
