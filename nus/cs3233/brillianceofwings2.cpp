#include <bits/stdc++.h>
using namespace std;

struct Hash {
    template <typename T>
    static inline void combine(size_t &h, const T &v) {
        h ^= Hash{}(v) + 0x9e3779b9 + (h << 6) + (h >> 2);
    }

    template <typename T>
    size_t operator()(const T &v) const {
        if constexpr (requires { tuple_size<T>::value; })
            return apply([](const auto &...e) {
                size_t h = 0;
                (combine(h, e), ...);
                return h;
            }, v);
        else if constexpr (requires { declval<T>().begin(); declval<T>().end(); } && !is_same_v<T, string>) {
            size_t h = 0;
            for (const auto &e : v) combine(h, e);
            return h;
        } else return hash<T>{}(v);
    }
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
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    unordered_set<pair<int, int>, Hash> t1, t2;
    auto read = [&](auto &t) {
        for (int _ = 0; _ < n - 1; _++) {
            int u, v;
            cin >> u >> v;

            t.emplace(minmax(u - 1, v - 1));
        }
    };
    read(t1);
    read(t2);

    BottleneckTree<int> bt(n);
    vector<pair<int, int>> edges;
    for (auto [u, v] : t1)
        if (t2.count({u, v})) bt.add(u, v, -1);
        else {
            edges.emplace_back(u, v);
            bt.add(u, v, edges.size() - 1);
        }

    cout << edges.size() << "\n";
    for (auto [c, d] : t2)
        if (!t1.count({c, d})) {
            int i = bt.add(c, d, -1);
            auto [a, b] = edges[i];
            cout << a + 1 << " " << b + 1 << " " << c + 1 << " " << d + 1 << "\n";
        }
}