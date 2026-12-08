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

    int R, C;
    cin >> R >> C;
    cout << R << " " << C << "\n";

    vector<string> shape(R);
    for (auto &row : shape) cin >> row;

    vector<pair<int, int>> o, x;
    vector<vector<int>> x_id(R, vector<int>(C, -1));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (shape[i][j] == 'o') o.emplace_back(i, j);
            else if (shape[i][j] == 'x') {
                x.emplace_back(i, j);
                x_id[i][j] = x.size() - 1;
            }

    int n = 2 * o.size(), m = x.size();
    vector<vector<int>> adj_list(n);
    vector<vector<pair<int, char>>> dirs(n);
    for (int k = 0; k < o.size(); k++) {
        auto [i, j] = o[k];
        int v = 2 * k, h = 2 * k + 1;
        if (i && ~x_id[i - 1][j]) adj_list[v].emplace_back(x_id[i - 1][j]);
        if (i + 1 < R && ~x_id[i + 1][j]) adj_list[v].emplace_back(x_id[i + 1][j]);
        if (j && ~x_id[i][j - 1]) adj_list[h].emplace_back(x_id[i][j - 1]);
        if (j + 1 < C && ~x_id[i][j + 1]) adj_list[h].emplace_back(x_id[i][j + 1]);
    }
    auto [l, r, matches] = hopcroft_karp(n, m, adj_list);

    for (int k = 0; k < m; k++)
        if (~r[k]) {
            auto [i, j] = x[k];
            auto [a, b] = o[r[k] / 2];
            shape[i][j] = i < a ? 'v' : i > a ? '^' : j < b ? '>' : '<';
        }
    for (auto &row : shape) cout << row << "\n";
}
