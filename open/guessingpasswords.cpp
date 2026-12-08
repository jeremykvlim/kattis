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

    int n, m;
    cin >> n >> m;

    vector<vector<bool>> game(n, vector<bool>(m));
    int y = 0;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        for (int j = 0; j < m; j++) {
            game[i][j] = (s[j] == 'Y');
            if (!i) y += game[i][j];
        }
    }

    int sigma;
    cin >> sigma;

    if (y && n >= m || sigma < y + (n + 1) * (m - y)) {
        cout << "Bugged!\n";
        exit(0);
    }

    int c = m + y;
    vector<int> y_count(c, 0), extras;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            y_count[j] += game[i][j];

            if (y_count[j] > y) {
                cout << "Bugged!\n";
                exit(0);
            }

            if (i == n - 1 && y_count[j] < y) extras.emplace_back(j);
        }

    if (extras.size() < y) {
        cout << "Bugged!\n";
        exit(0);
    }

    vector<vector<bool>> g(max(c, n + 1), vector<bool>(c));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) g[i][j] = game[i][j];

    for (int i = 0; i < y; i++) {
        g[n][extras[i]] = true;
        y_count[extras[i]]++;
    }

    for (int i = n + 1; i < g.size(); i++) {
        vector<int> cols(c);
        iota(cols.begin(), cols.end(), 0);
        sort(cols.begin(), cols.end(), [&](int j, int k) { return y_count[j] < y_count[k]; });

        int temp = y;
        for (int j : cols)
            if (temp && y_count[j] < y) {
                g[i][j] = true;
                y_count[j]++;
                temp--;
            }
    }

    vector<vector<int>> sol(n + 1, vector<int>(m));
    int gray = y + 1;
    for (int i = 0; i <= n; i++)
        for (int j = 0; j < m; j++)
            if (!g[i][j]) sol[i][j] = gray++;

    for (int Y = 1; Y <= y; Y++) {
        vector<vector<int>> adj_list(c);
        for (int i = 0; i < c; i++)
            for (int j = 0; j < c; j++)
                if (g[i][j]) adj_list[i].emplace_back(j);

        auto [l, r, matches] = hopcroft_karp(c, c, adj_list);
        for (int i = 0; i < c; i++) {
            g[r[i]][i] = false;
            if (i < m && r[i] <= n) sol[r[i]][i] = Y;
        }
    }

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j < m; j++) cout << sol[i][j] << " ";
        cout << "\n";
    }
}
