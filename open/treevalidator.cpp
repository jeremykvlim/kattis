#include <bits/stdc++.h>
using namespace std;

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

    int n;
    cin >> n;

    vector<vector<int>> adj_list(n + 1);
    for (int i = 1; i < n; i++) {
        int s;
        cin >> s;

        while (s--) {
            int v;
            cin >> v;

            adj_list[v].emplace_back(i);
        }
    }

    string assessment;
    cin >> assessment;

    auto correct = [&]() {
        auto [l, r, matches] = hopcroft_karp(n + 1, n + 1, adj_list);
        if (matches != n - 1) return false;

        int root = 1;
        for (; ~l[root]; root++);

        int count = 0;
        vector<bool> visited(n + 1, false);
        visited[root] = true;
        queue<int> q;
        q.emplace(root);
        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (int u : adj_list[v])
                if (!visited[r[u]]) {
                    visited[r[u]] = true;
                    q.emplace(r[u]);
                    count++;
                }
        }
        return count == n - 1;
    };

    if (!correct()) {
        if (assessment == "NO") cout << "WHO IS A GOOD KITTY?";
        else cout << "CORIANDER FOUND A SOLUTION BUT THERE ARE NONE";
    } else {
        if (assessment == "NO") cout << "CORIANDER FOUND NO SOLUTIONS BUT THERE ARE SOME";
        else {
            DisjointSets dsu(n + 1);
            vector<vector<int>> adj_list_tree(n + 1);
            vector<int> seen(n, 0);
            for (int j = 1; j < n; j++) {
                int a, b;
                cin >> a >> b;

                if (!dsu.unite(a, b)) {
                    cout << "CORIANDER'S OUTPUT IS NOT ONE OF THE CORRECT TREES";
                    exit(0);
                }

                for (int i : adj_list[a]) seen[i] = j;
                for (int i : adj_list[b])
                    if (seen[i] == j) adj_list_tree[j].emplace_back(i);
            }

            auto [l, r, matches] = hopcroft_karp(n + 1, n + 1, adj_list_tree);
            if (matches == n - 1) cout << "WHO IS A GOOD KITTY?";
            else cout << "CORIANDER'S OUTPUT IS NOT ONE OF THE CORRECT TREES";
        }
    }
}
