#include <bits/stdc++.h>
using namespace std;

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, W;
    cin >> n >> m >> k >> W;

    vector<bool> special(n + 1, false);
    while (k--) {
        int s;
        cin >> s;

        special[s] = true;
    }

    vector<array<int, 3>> edges, special_nonspecial;
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;

        if (special[a] ^ special[b]) special_nonspecial.push_back({c, a, b});
        else edges.push_back({c, a, b});
    }
    sort(edges.begin(), edges.end());
    sort(special_nonspecial.begin(), special_nonspecial.end());

    BottleneckTree<int> bt(n + 1);
    DisjointSets dsu(n + 1), special_dsu(n + 1);
    int components = n;
    auto total = 0LL;
    for (auto [w, u, v] : edges)
        if (dsu.unite(u, v)) {
            bt.add(u, v, w);
            total += w;
            components--;
        }

    vector<int> costs;
    for (auto [w, u, v] : special_nonspecial)
        if (special_dsu.unite(u, v)) {
            if (!bt.connected(u, v)) {
                bt.parent[u] = v;
                bt.weight[u] = -1;
                total += w;
                components--;
                W--;
            } else {
                costs.emplace_back(w - bt.weight[u]);
                bt.weight[u] = -1;
            }
        }

    if (components != 1 || W < 0 || W > costs.size()) {
        cout << -1;
        exit(0);
    }

    if (W && W < costs.size()) nth_element(costs.begin(), costs.begin() + W, costs.end());
    cout << accumulate(costs.begin(), costs.begin() + W, total);
}