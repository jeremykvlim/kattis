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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> u(m), v(m);
    vector<long long> w(m);
    for (int i = 0; i < m; i++) {
        cin >> u[i] >> v[i] >> w[i];
        u[i]--;
        v[i]--;
        w[i] = w[i] * m + i;
    }

    BottleneckTree<long long> bt(n);
    for (int i = 0; i < n - 1; i++) bt.add(u[i], v[i], w[i]);

    vector<int> order(m - n + 1);
    iota(order.begin(), order.end(), n - 1);
    sort(order.begin(), order.end(), [&](int i, int j) { return w[i] < w[j]; });

    vector<pair<int, int>> swaps;
    for (int i : order) {
        auto max_w = bt.add(u[i], v[i], w[i]);
        if (w[i] < max_w) swaps.emplace_back(max_w % m, i);
    }

    cout << swaps.size() << "\n";
    for (auto [a, b] : swaps) cout << a + 1 << " " << b + 1 << "\n";
}
