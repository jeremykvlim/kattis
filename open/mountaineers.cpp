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

    int n, m, q;
    cin >> n >> m >> q;

    auto index = [&](int x, int y) {
        return (x - 1) * m + y;
    };

    int k = n * m;
    vector<int> h(k + 1);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) cin >> h[index(i, j)];

    BottleneckTree<int> bt(k + 1);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            int u = index(i, j), v;
            if (i < n) {
                v = index(i + 1, j);
                bt.add(u, v, max(h[u], h[v]));
            }
            if (j < m) {
                v = index(i, j + 1);
                bt.add(u, v, max(h[u], h[v]));
            }
        }

    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int u = index(x1, y1), v = index(x2, y2);
        if (u == v) cout << h[u] << "\n";
        else cout << bt.path_max(u, v) << "\n";
    }
}