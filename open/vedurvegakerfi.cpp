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

    BottleneckTree<int> bt(n + 1);
    while (m--) {
        int u, v, t;
        cin >> u >> v >> t;

        bt.add(u, v, -t);
    }

    int x = 0;
    while (q--) {
        int ap, bp, hp;
        cin >> ap >> bp >> hp;

        int a = ap ^ x, b = bp ^ x, h = hp ^ x;
        if (a == b) {
            cout << "Jebb\n";
            x++;
            continue;
        }

        if (bt.path_max(a, b) <= -h) {
            cout << "Jebb\n";
            x++;
        } else cout << "Neibb\n";
    }
}