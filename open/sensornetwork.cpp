#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct BottleneckTree {
    vector<int> parent;
    vector<T> weight;
    multiset<T> weights;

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
            if (w < weight[u]) {
                weights.erase(weights.find(weight[u]));
                weights.emplace(w);
                swap(w, weight[u]);
            }
            return w;
        }

        parent[u] = v;
        weight[u] = w;
        weights.emplace(w);
        return numeric_limits<T>::max();
    }

    bool remove(int u, int v, T w) {
        if (u == v || !connected(u, v) || weight[u] != w) return false;

        parent[u] = -1;
        weight[u] = numeric_limits<T>::max();
        weights.erase(weights.find(w));
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n) {
        int m;
        cin >> m;

        vector<array<int, 3>> edges(m);
        for (auto &[w, a, b] : edges) cin >> a >> b >> w;
        sort(edges.rbegin(), edges.rend());

        BottleneckTree<int> bt(n);
        int margin = INT_MAX, count = 0;
        for (auto [w, u, v] : edges) {
            count += (bt.add(u, v, w) == INT_MAX);
            if (count == n - 1) margin = min(margin, *bt.weights.rbegin() - w);
        }
        cout << margin << "\n";
    }
}