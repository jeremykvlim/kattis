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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<vector<int>> square(n, vector<int>(n));
    vector<bool> seen(n + 1, false);
    for (auto &row : square)
        for (int &cell : row) {
            cin >> cell;

            seen[cell] = true;
        }

    for (int cell = 1; cell <= n; cell++)
        if (!seen[cell]) {
            vector<vector<int>> adj_list(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (!square[i][j]) adj_list[i].emplace_back(j);

            auto [l, r, matches] = hopcroft_karp(n, n, adj_list);
            for (int i = 0; i < n; i++) square[r[i]][i] = cell;
        }

    cout << "YES\n";
    for (auto row : square) {
        for (int cell : row) cout << cell << " ";
        cout << "\n";
    }
}
