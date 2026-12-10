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

template <typename T>
struct AffineFunction {
    T m, c;

    AffineFunction(T m = 0, T c = 0) : m(m), c(c) {}

    T operator()(T x) {
        return m * x + c;
    }

    AffineFunction & operator+=(const AffineFunction &f) {
        m += f.m;
        c += f.c;
        return *this;
    }

    AffineFunction & operator-=(const AffineFunction &f) {
        m -= f.m;
        c -= f.c;
        return *this;
    }

    friend AffineFunction operator+(AffineFunction f1, const AffineFunction &f2) {
        return f1 += f2;
    }

    friend AffineFunction operator-(AffineFunction f1, const AffineFunction &f2) {
        return f1 -= f2;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> order(m, -1);
    vector<vector<int>> indices(n, vector<int>(n, -1));
    vector<pair<int, int>> changes;
    for (int i = 0; i < m; i++) {
        char type;
        cin >> type;

        if (type == '!') {
            int r, c;
            cin >> r >> c;
            r--;
            c--;

            if (!~indices[r][c]) {
                changes.emplace_back(r, c);
                indices[r][c] = changes.size() - 1;
            }
            order[i] = indices[r][c];
        }
    }

    int k = changes.size();
    vector<array<int, 3>> links;
    vector<vector<int>> link_indices(k);
    for (int a = 0; a < k; a++) {
        auto [r, c] = changes[a];

        if (c + 1 < n) {
            int b = indices[r][c + 1];
            if (~b) {
                links.push_back({a, b, -1});
                link_indices[a].emplace_back(links.size() - 1);
                link_indices[b].emplace_back(links.size() - 1);
            }
        }

        if (r + 1 < n) {
            int b = indices[r + 1][c];
            if (~b) {
                links.push_back({a, b, -1});
                link_indices[a].emplace_back(links.size() - 1);
                link_indices[b].emplace_back(links.size() - 1);
            }
        }
    }

    vector<array<int, 5>> blocks;
    vector<vector<int>> block_indices(k);
    for (int a = 0; a < k; a++) {
        auto [row, col] = changes[a];
        if (row + 1 < n && col + 1 < n) {
            int b = indices[row][col + 1], c = indices[row + 1][col], d = indices[row + 1][col + 1];
            if (!~b || !~c || !~d) continue;
            blocks.push_back({a, b, c, d, -1});
            block_indices[a].emplace_back(blocks.size() - 1);
            block_indices[b].emplace_back(blocks.size() - 1);
            block_indices[c].emplace_back(blocks.size() - 1);
            block_indices[d].emplace_back(blocks.size() - 1);
        }
    }

    vector<AffineFunction<int>> value(k + 1 + links.size() + blocks.size());
    for (int i = 0; i < k; i++) value[i] = {1, 1};
    value[k] = {0, -k - 1};
    for (int i = 0; i < links.size(); i++) value[i + k + 1] = {-1, 0};
    for (int i = 0; i < blocks.size(); i++) value[i + k + 1 + links.size()] = {1, 0};

    OfflineDynamicGraph<AffineFunction<int>> odg(value);
    int x = k, y = k;
    auto update = [&](const AffineFunction<int> &f, int d) {
        if (f.c <= 0) return;
        x += d;
        if (f.m == 1) y += d;
    };

    auto add = [&](int u, int v) {
        odg.query([&, u, v](auto &bt) {
            if (bt.connected(u, v)) return;
            auto s1 = bt.sum[u], s2 = bt.sum[v];
            update(s1, -1);
            update(s2, -1);
            update(s1 + s2, 1);
        });
        return odg.add_edge(u, v);
    };

    auto remove = [&](int e) {
        auto [u, v, w] = odg.edges[e];
        odg.delete_edge(e);
        odg.query([&, u, v](auto &bt) {
            if (bt.connected(u, v)) return;
            auto s1 = bt.sum[u], s2 = bt.sum[v];
            update(s1 + s2, -1);
            update(s1, 1);
            update(s2, 1);
        });
    };

    vector<int> edge_id(k);
    vector<bool> land(k, false);
    for (int i = 0; i < k; i++) edge_id[i] = add(i, k);
    for (int i : order) {
        if (~i) {
            if (!land[i]) {
                remove(edge_id[i]);
                land[i] = true;

                for (int j : link_indices[i]) {
                    auto &[a, b, e] = links[j];
                    if (land[a] && land[b]) {
                        e = add(a, j + k + 1);
                        add(j + k + 1, b);
                    }
                }

                for (int j : block_indices[i]) {
                    auto &[a, b, c, d, e] = blocks[j];
                    if (land[a] && land[b] && land[c] && land[d]) e = add(a, j + k + 1 + links.size());
                }
            } else {
                for (int j : link_indices[i]) {
                    auto &[a, b, e] = links[j];
                    if (~e) {
                        remove(e);
                        remove(e + 1);
                        e = -1;
                    }
                }

                for (int j : block_indices[i]) {
                    auto &[a, b, c, d, e] = blocks[j];
                    if (~e) {
                        remove(e);
                        e = -1;
                    }
                }

                land[i] = false;
                edge_id[i] = add(i, k);
            }
        } else odg.query([&](auto &) { cout << x << " " << y << "\n"; });
    }
    odg.process();
}
