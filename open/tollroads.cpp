#include <bits/stdc++.h>
using namespace std;

struct DisjointSets {
    vector<int> sets;

    int find(int v) {
        while (sets[v] >= 0) {
            int p = sets[v];
            if (sets[p] >= 0) sets[v] = sets[p];
            v = p;
        }
        return v;
    }

    bool unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return false;

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return true;
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
};

template <typename T>
struct BottleneckTree {
    vector<int> parent;
    vector<T> weight;

    BottleneckTree(int n) : parent(n, -1), weight(n, numeric_limits<T>::max()) {}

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

    T add(int u, int v, T w) {
        if (u == v) return w;

        if (connected(u, v)) {
            if (w < weight[u]) swap(w, weight[u]);
            return w;
        }

        parent[u] = v;
        weight[u] = w;
        return numeric_limits<T>::max();
    }

    bool remove(int u, int v, T w) {
        if (u == v || !connected(u, v) || weight[u] != w) return false;

        parent[u] = -1;
        weight[u] = numeric_limits<T>::max();
        return true;
    }

    T path_max(int u, int v) {
        if (u == v) return numeric_limits<T>::min();
        return connected(u, v) ? weight[u] : numeric_limits<T>::max();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    BottleneckTree<int> bt(n);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;

        bt.add(u - 1, v - 1, w);
    }

    vector<vector<pair<int, int>>> edges(2e5 + 1);
    for (int v = 0; v < n; v++)
        if (~bt.parent[v]) edges[bt.weight[v]].emplace_back(v, bt.parent[v]);

    vector<int> a(q), w(q), k(q);
    vector<vector<int>> queries(2e5 + 1);
    for (int i = 0; i < q; i++) {
        int b;
        cin >> a[i] >> b;
        a[i]--;
        b--;

        queries[w[i] = bt.path_max(a[i], b)].emplace_back(i);
    }

    DisjointSets dsu(n);
    for (int t = 0; t <= 2e5; t++) {
        for (auto [u, v] : edges[t]) dsu.unite(u, v);
        for (int i : queries[t]) k[i] = dsu.size(a[i]);
    }
    for (int i = 0; i < q; i++) cout << w[i] << " " << k[i] << "\n";
}
