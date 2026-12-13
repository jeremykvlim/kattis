#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] += v;
    }

    T prefix_sum(int i) {
        T sum = 0;
        for (; i; i &= i - 1) sum += BIT[i - 1];
        return sum;
    }

    T range_sum_query(int l, int r) {
        if (l >= r) return 0;
        return prefix_sum(r) - prefix_sum(l);
    }

    int lower_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] < k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    int upper_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] <= k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), 0);
    }

    FenwickTree(int n) : BIT(n, 0) {}
    FenwickTree(const vector<T> &a) : BIT(a) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] += BIT[i];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<int>> adj_list(n);
    for (int _ = 0; _ < n - 1; _++) {
        int u, v;
        cin >> u >> v;

        adj_list[u - 1].emplace_back(v - 1);
        adj_list[v - 1].emplace_back(u - 1);
    }

    vector<int> degree(n, 0);
    vector<pair<int, int>> edges(m);
    for (auto &[u, v] : edges) {
        cin >> u >> v;
        u--;
        v--;

        degree[u]++;
        degree[v]++;
    }

    auto lsb = [&](int x) {
        return x & -x;
    };

    vector<pair<int, int>> tour;
    vector<int> depth(n, 0), in(n), out(n), inlabel(n), ascendant(n, 0), head(n + 1);
    vector<long long> degree_sum(n, 0);
    int count = 0;
    auto dfs1 = [&](auto &&self, int v = 0, int p = 0) -> void {
        tour.emplace_back(v, p);
        inlabel[v] = tour.size();
        in[v] = count++;

        for (int u : adj_list[v])
            if (u != p) {
                depth[u] = depth[v] + 1;
                degree_sum[u] = degree_sum[v] + degree[u];
                self(self, u, v);
                head[inlabel[u]] = v;
                if (lsb(inlabel[v]) < lsb(inlabel[u])) inlabel[v] = inlabel[u];
            }
        out[v] = count;
    };
    dfs1(dfs1);
    for (auto [v, p] : tour) ascendant[v] = ascendant[p] | lsb(inlabel[v]);

    auto lca = [&](int u, int v) -> int {
        if (unsigned above = inlabel[u] ^ inlabel[v]; above) {
            above = (ascendant[u] & ascendant[v]) & -bit_floor(above);
            if (unsigned below = ascendant[u] ^ above; below) {
                below = bit_floor(below);
                u = head[(inlabel[u] & -below) | below];
            }
            if (unsigned below = ascendant[v] ^ above; below) {
                below = bit_floor(below);
                v = head[(inlabel[v] & -below) | below];
            }
        }

        return depth[u] < depth[v] ? u : v;
    };

    vector<pair<int, int>> queries(q);
    vector<int> lcas(q);
    vector<long long> pipes(q);
    vector<vector<int>> indices(n);
    for (int i = 0; i < q; i++) {
        auto &[a, b] = queries[i];
        cin >> a >> b;
        a--;
        b--;

        lcas[i] = lca(a, b);
        pipes[i] = degree_sum[a] + degree_sum[b] - 2 * degree_sum[lcas[i]] + degree[lcas[i]];
        indices[a].emplace_back(i);
        indices[b].emplace_back(i);
    }

    vector<vector<int>> sweep(n);
    for (auto [u, v] : edges) {
        if (depth[u] >= depth[v]) swap(u, v);
        sweep[v].emplace_back(u);
    }

    FenwickTree<long long> fw(n);
    vector<int> visits(n, 0);
    auto dfs2 = [&](auto &&self, int v = 0, int prev = -1) -> void {
        for (int u : sweep[v]) {
            fw.update(in[u], 1);
            fw.update(out[u], -1);
            visits[u]++;
        }

        for (int i : indices[v]) {
            auto [a, b] = queries[i];
            pipes[i] -= 2 * (fw.range_sum_query(in[lcas[i]] + 1, in[a] + 1) + fw.range_sum_query(in[lcas[i]] + 1, in[b] + 1) + visits[lcas[i]]);
        }

        for (int u : adj_list[v])
            if (u != prev) self(self, u, v);

        for (int u : sweep[v]) {
            fw.update(in[u], -1);
            fw.update(out[u], 1);
            visits[u]--;
        }
    };
    dfs2(dfs2);

    for (auto p : pipes) cout << p << "\n";
}
