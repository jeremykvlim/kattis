#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U>
struct BottleneckTree {
    vector<int> parent;
    vector<T> weight;
    vector<U> sum;

    BottleneckTree(const vector<U> &a) : parent(a.size(), -1), weight(a.size(), numeric_limits<T>::max()), sum(a) {}

    void rotate(int v) {
        int p = parent[v];
        sum[p] -= sum[v];
        sum[v] += sum[p];
        swap(weight[v], weight[p]);
        parent[v] = parent[p];
        parent[p] = v;
    }

    void skip(int v) {
        int p = parent[v];
        sum[p] -= sum[v];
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
        sum[v] += sum[u];
        return numeric_limits<T>::max();
    }

    bool remove(int u, int v, T w) {
        if (u == v || !connected(u, v) || weight[u] != w) return false;

        parent[u] = -1;
        weight[u] = numeric_limits<T>::max();
        sum[v] -= sum[u];
        return true;
    }

    U component_sum(int v) {
        access(v);
        return sum[v];
    }
};

template <typename V>
struct OfflineDynamicGraph {
    BottleneckTree<int, V> bt;
    vector<array<int, 3>> edges;
    vector<pair<int, function<void(BottleneckTree<int, V> &)>>> queries;

    OfflineDynamicGraph(const vector<V> &a) : bt(a) {}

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

    int n, m, q;
    cin >> n >> m >> q;

    vector<int> k(m + 1);
    vector<array<int, 10>> p(m + 1);
    vector<array<int, 3>> queries(q);
    vector<vector<int>> weeks(n + 1);
    for (auto &[b, t, x] : queries) {
        cin >> b >> t >> x;

        if (!b) {
            k[x] = t;
            for (int i = 0; i < t; i++) {
                cin >> p[x][i];

                weeks[p[x][i]].emplace_back(x);
            }
        }
    }

    int nodes = n;
    vector<vector<int>> id(n + 1);
    vector<array<pair<int, int>, 10>> links(m + 1);
    for (int pi = 1; pi <= n; pi++)
        if (!weeks[pi].empty()) {
            sort(weeks[pi].begin(), weeks[pi].end());
            int w = weeks[pi].size();
            id[pi].resize(w);
            for (int j = 0; j < w; j++) id[pi][j] = ++nodes;

            for (int j = 0; j < w;) {
                int x = weeks[pi][j], u = !j ? pi : id[pi][j - 1];
                for (; j < w && x == weeks[pi][j]; j++);
                int v = id[pi][j - 1];
                for (int i = 0; i < k[x]; i++)
                    if (p[x][i] == pi) links[x][i] = {u, v};
            }
        }

    vector<long long> a(nodes + 1, 0);
    iota(a.begin(), a.begin() + n + 1, 0);
    OfflineDynamicGraph<long long> odg(a);
    vector<int> edge_id(nodes + 1);
    for (int pi = 1; pi <= n; pi++)
        for (int j = 0; j < id[pi].size(); j++) {
            int v = id[pi][j];
            edge_id[v] = odg.add_edge(v, !j ? pi : id[pi][j - 1]);
        }

    for (auto [b, t, x] : queries)
        if (!b) {
            for (int i = 0; i < k[x]; i++) {
                int u = links[x][(i + 1) % k[x]].first, v = links[x][i].second;
                odg.delete_edge(edge_id[v]);
                if (u) edge_id[v] = odg.add_edge(u, v);
            }
        } else {
            int j = upper_bound(weeks[t].begin(), weeks[t].end(), x) - weeks[t].begin(), v = !j ? t : id[t][j - 1];
            odg.query([v](auto &bt) {
                cout << bt.component_sum(v) << "\n";
            });
        }

    odg.process();
}