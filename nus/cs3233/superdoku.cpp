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

    vector<vector<int>> grid(n + 1, vector<int>(n + 1));
    vector<vector<bool>> row(n + 1, vector<bool>(n + 1)), col(n + 1, vector<bool>(n + 1));
    for (int i = 1; i <= k; i++)
        for (int j = 1; j <= n; j++) {
            cin >> grid[i][j];

            if (row[grid[i][j]][i] || col[grid[i][j]][j]) {
                cout << "no";
                exit(0);
            }
            row[grid[i][j]][i] = col[grid[i][j]][j] = true;
        }

    for (int i = k + 1; i <= n; i++) {
        vector<vector<int>> adj_list(n);
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++)
                if (!col[u][v]) adj_list[u - 1].emplace_back(v - 1);

        auto [l, r, matches] = hopcroft_karp(n, n, adj_list);
        for (int u = 1; u <= n; u++) {
            int v = l[u - 1] + 1;
            grid[i][v] = u;
            col[u][v] = true;
        }
    }

    cout << "yes\n";
    for (int i = 1; i <= n; i++) {
        cout << grid[i][1];
        for (int j = 2; j <= n; j++) cout << " " << grid[i][j];
        cout << "\n";
    }
}
