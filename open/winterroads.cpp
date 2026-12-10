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

    void reset() {
        fill(parent.begin(), parent.end(), -1);
        fill(weight.begin(), weight.end(), numeric_limits<T>::max());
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

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> edges(m);
    for (auto &[a, b, c] : edges) cin >> a >> b >> c;

    int e;
    cin >> e;

    vector<bool> changed(m, false);
    vector<array<int, 4>> events(e, {0, 0, 0, 0});
    for (auto &[q, a, b, w] : events) {
        char ch;
        cin >> ch >> a >> b;

        q = ch;
        if (ch == 'S') cin >> w;
        else changed[--a] = true;
    }

    vector<int> candidates, indices;
    for (int i = 0; i < m; i++)
        if (changed[i]) candidates.emplace_back(i);
        else indices.emplace_back(i);
    sort(indices.begin(), indices.end(), [&](int i, int j) { return edges[i][2] != edges[j][2] ? edges[i][2] > edges[j][2] : i < j; });

    DisjointSets dsu(n + 1);
    for (int i : indices)
        if (dsu.unite(edges[i][0], edges[i][1])) candidates.emplace_back(i);

    int k = -m - 1;
    auto weight = [&](int i) {
        return (long long) edges[i][2] * k + i;
    };

    BottleneckTree<long long> bt(n + 1);
    for (int i : candidates) bt.add(edges[i][0], edges[i][1], weight(i));

    for (auto [q, a, b, w] : events) {
        if (q == 'S') {
            if (a == b) {
                cout << "1\n";
                continue;
            }

            cout << (bt.path_max(a, b) <= (long long) w * k + m - 1) << "\n";
            continue;
        }

        auto temp = weight(a);
        auto max_w = q == 'R' ? numeric_limits<long long>::max() : bt.path_max(edges[a][0], edges[a][1]);
        edges[a][2] = b;
        if (q == 'R') bt.add(edges[a][0], edges[a][1], weight(a));
        else if (max_w == temp) {
            bt.reset();
            for (int i : candidates) bt.add(edges[i][0], edges[i][1], weight(i));
        }
    }
}
