#include <bits/stdc++.h>
using namespace std;

struct PersistentSegmentTree {
    struct Monoid {
        int sum;

        Monoid(int s = 0) : sum(s) {}

        void merge(const Monoid &ml, const Monoid &mr) {
            sum = ml.sum + mr.sum;
        }

        friend Monoid operator+(const Monoid &ml, const Monoid &mr) {
            Monoid m;
            m.merge(ml, mr);
            return m;
        }
    };

    int n;
    vector<int> roots;
    vector<Monoid> ST;
    vector<pair<int, int>> children;

    PersistentSegmentTree(int n) : n(n), roots{0}, ST(1), children{{0, 0}} {}

    int point_update(int i, const int &v, const int &pos) {
        roots.emplace_back(point_update(roots[i], v, pos, 0, n));
        return roots.size() - 1;
    }

    int point_update(int i, const int &v, const int &pos, int tl, int tr) {
        if (tl + 1 == tr) {
            children.emplace_back(0, 0);
            ST.emplace_back(ST[i] + v);
            return ST.size() - 1;
        }

        auto [cl, cr] = children[i];
        int tm = tl + (tr - tl) / 2;
        if (pos < tm) cl = point_update(cl, v, pos, tl, tm);
        else cr = point_update(cr, v, pos, tm, tr);

        children.emplace_back(cl, cr);
        ST.emplace_back();
        ST.back().merge(ST[cl], ST[cr]);
        return ST.size() - 1;
    }

    Monoid range_query(int i, int l, int r) const {
        return range_query(roots[i], l, r, 0, n);
    }

    Monoid range_query(int i, int l, int r, int tl, int tr) const {
        if (!i || r <= tl || tr <= l) return {};
        if (l <= tl && tr <= r) return ST[i];

        auto [cl, cr] = children[i];
        int tm = tl + (tr - tl) / 2;
        return range_query(cl, l, r, tl, tm) + range_query(cr, l, r, tm, tr);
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
        PersistentSegmentTree pst(m);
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
