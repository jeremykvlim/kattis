#include <bits/stdc++.h>
using namespace std;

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

    pair<int, int> unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return {u_set, -1};

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return {u_set, v_set};
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
};

vector<array<int, 3>> kruskal(int n, vector<array<int, 3>> edges) {
    DisjointSets dsu(n);
    sort(edges.begin(), edges.end());

    vector<array<int, 3>> mst;
    for (auto e : edges) {
        auto [w, u, v] = e;
        if (~dsu.unite(u, v).second) mst.emplace_back(e);
    }

    return mst;
}

tuple<vector<int>, vector<int>, int> hopcroft_karp(int n, int m, const vector<vector<int>> &adj_list) {
    vector<int> l(n, -1), r(m, -1), unmatched;
    int matches = 0;
    for (int v = 0; v < n; v++) {
        for (int u : adj_list[v])
            if (!~r[u]) {
                l[v] = u;
                r[u] = v;
                matches++;
                break;
            }

        if (!~l[v] && !adj_list[v].empty()) unmatched.emplace_back(v);
    }

    queue<int> q;
    vector<int> dist(n, 0);
    while (!unmatched.empty() && matches < m) {
        for (int v : unmatched) {
            q.emplace(v);
            dist[v] = 1;
        }

        bool found = false;
        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (int u : adj_list[v])
                if (!~r[u]) found = true;
                else if (!dist[r[u]]) {
                    dist[r[u]] = dist[v] + 1;
                    q.emplace(r[u]);
                }
        }
        if (!found) break;

        auto dfs = [&](auto &&self, int v) -> bool {
            int d = exchange(dist[v], 0) + 1;
            for (int u : adj_list[v])
                if (!~r[u] || (dist[r[u]] == d && self(self, r[u]))) {
                    l[v] = u;
                    r[u] = v;
                    return true;
                }
            return false;
        };

        int i = 0;
        for (int v : unmatched)
            if (dfs(dfs, v)) matches++;
            else unmatched[i++] = v;
        unmatched.resize(i);
        fill(dist.begin(), dist.end(), 0);
    }
    return {l, r, matches};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, r, g;
    cin >> n >> r >> g;

    vector<array<int, 3>> edges(r);
    for (auto &[w, u, v] : edges) {
        cin >> u >> v >> w;
        u--;
        v--;
    }
    auto mst = kruskal(n, edges);

    vector<bitset<300>> masks(n);
    vector<vector<int>> adj_list(g);
    for (int i = 0; i < g; i++) {
        int k;
        cin >> k;

        while (k--) {
            int v;
            cin >> v;

            masks[v - 1][i] = true;
            adj_list[i].emplace_back(v - 1);
        }
    }

    if (get<2>(hopcroft_karp(g, n, adj_list)) != g) {
        cout << -1;
        exit(0);
    }

    DisjointSets dsu(n);
    int count = 0, cost = 0;
    for (auto [w, u, v] : mst) {
        if (count == n - g) break;

        int u_set = dsu.find(u), v_set = dsu.find(v);
        if (u_set == v_set) continue;

        for (auto &neighbors : adj_list) neighbors.clear();

        for (int t = 0; t < n; t++)
            if (dsu.find(t) == t && t != v_set) {
                auto temp = masks[t];
                if (t == u_set) temp |= masks[v_set];
                for (int i = 0; i < g; i++)
                    if (temp[i]) adj_list[i].emplace_back(t);
            }

        if (get<2>(hopcroft_karp(g, n, adj_list)) == g) {
            auto [big, small] = dsu.unite(u_set, v_set);
            masks[big] |= masks[small];
            count++;
            cost += w;
        }
    }
    cout << (count == n - g ? cost : -1);
}