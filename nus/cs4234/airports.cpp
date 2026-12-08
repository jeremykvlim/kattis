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

    vector<int> inspections(n);
    for (int &i : inspections) cin >> i;

    vector<vector<int>> time(n, vector<int>(n));
    for (auto &row : time) {
        for (int &t : row) cin >> t;

        for (int i = 0; i < n; i++) row[i] += inspections[i];
    }

    vector<array<int, 4>> flights(m);
    for (auto &fl : flights) {
        int s, f, t;
        cin >> s >> f >> t;

        fl = {s, f, t, t + time[s - 1][f - 1]};
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++) time[j][k] = min(time[j][k], time[j][i] + time[i][k]);

    vector<vector<int>> adj_list(n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            if (flights[i][1] == flights[j][0] && flights[i][3] <= flights[j][2] ||
                flights[i][3] + time[flights[i][1] - 1][flights[j][0] - 1] <= flights[j][2]) adj_list[i].emplace_back(j);

    auto [l, r, matches] = hopcroft_karp(m, m, adj_list);
    cout << m - matches;
}
