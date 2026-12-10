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
};

struct OfflineDynamicGraph {
    BottleneckTree<int> bt;
    vector<array<int, 3>> edges;
    vector<pair<int, function<void(BottleneckTree<int> &)>>> queries;

    OfflineDynamicGraph(int n) : bt(n) {}

    int add_edge(int u, int v) {
        edges.push_back({u, v, 0});
        return edges.size() - 1;
    }

    void delete_edge(int e) {
        auto [u, v, w] = edges[e];
        edges[e][2] = -edges.size();
        edges.push_back({u, v, 1});
    }

    template <typename F>
    void query(F &&f) {
        queries.emplace_back(edges.size(), f);
    }

    void process() {
        int q = 0;
        for (int i = 0; i < edges.size(); i++) {
            for (; q < queries.size() && queries[q].first == i; q++) queries[q].second(bt);

            auto [u, v, w] = edges[i];
            if (w == 1) bt.remove(u, v, -i);
            else bt.add(u, v, w ? w : -edges.size() - 1);
        }
        for (; q < queries.size(); q++) queries[q].second(bt);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, t;
    cin >> n >> m >> k >> t;

    vector<array<int, 3>> edges(m);
    for (auto &[a, b, s] : edges) {
        string S;
        cin >> a >> b >> S;
        a--;
        b--;

        s = S == "imposter";
    }

    OfflineDynamicGraph odg(2 * n);
    vector<array<int, 2>> edge_id(m);
    auto link = [&](int i) {
        auto [u, v, x] = edges[i];
        edge_id[i][0] = odg.add_edge(u, v + x * n);
        edge_id[i][1] = odg.add_edge(u + n, v + (x ^ 1) * n);
    };

    auto cut = [&](int i) {
        odg.delete_edge(edge_id[i][0]);
        odg.delete_edge(edge_id[i][1]);
    };
    for (int i = t; i < m; i++) link(i);

    int j = -1;
    bool imposter = false;
    for (int i = 0; i <= m - t; i++) {
        odg.query([&, i](auto &bt) {
            if (~j) return;

            if (bt.connected(0, k - 1)) {
                j = i + 1;
                imposter = false;
            } else if (bt.connected(0, k - 1 + n)) {
                j = i + 1;
                imposter = true;
            }
        });
        if (i == m - t) break;

        link(i);
        cut(i + t);
    }
    odg.process();

    if (!~j) cout << -1;
    else cout << j << (imposter ? " imposter" : " crewmate");
}