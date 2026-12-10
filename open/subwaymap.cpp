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

    vector<int> a(m), b(m), l(m, 1), c(m);
    vector<bool> unknown(m, false);
    for (int i = 0; i < m; i++) {
        string li;
        cin >> a[i] >> b[i] >> li >> c[i];

        if (li != "?") l[i] = stoi(li);
        else unknown[i] = true;
    }

    vector<int> len(m, 0);
    BottleneckTree<int> bt(n + 1);
    for (int i = 0; i < m; i++)
        if (c[i]) {
            bt.add(a[i], b[i], l[i]);
            if (unknown[i]) len[i] = 1;
        }

    for (int i = 0; i < m; i++)
        if (unknown[i]) {
            if (!c[i]) len[i] = bt.path_max(a[i], b[i]);
            cout << len[i] << "\n";
        }
}