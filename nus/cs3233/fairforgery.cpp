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

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> p(m, vector<int>(n)), count(n, vector<int>(n));
    for (auto &pi : p)
        for (int j = 0; j < n; j++) {
            cin >> pi[j];

            count[--pi[j]][j]++;
        }

    vector<vector<int>> forged(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int l = 0, t = 0, sum = 0; l < n; l++) {
            sum += count[i][l];
            while (t + 1 <= k && ((t + 1) * m + k - 1) / k <= sum) t++;
            forged[i][l] = t;
        }

    vector<int> used(n, 0);
    vector<vector<int>> indices(k, vector<int>(n, -1));
    for (int j = 0; j < n; j++)
        for (int l = j, tl = 0; l < n && tl < k; l++)
            for (int i = 0; i < n && tl < k; i++) {
                int tr = tl + max(min(k - tl, forged[i][l] - used[i]), 0);
                for (int t = tl; t < tr; t++) indices[t][j] = i;
                used[i] += tr - tl;
                tl = tr;
            }

    vector<vector<int>> adj_list(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int t = 0; t < k; t++)
                if (indices[t][j] == i) adj_list[i].emplace_back(j);

    vector<vector<int>> q(k, vector<int>(n, -1));
    for (int t = 0; t < k; t++) {
        auto [l, r, matches] = hopcroft_karp(n, n, adj_list);
        q[t] = r;

        for (int i = 0; i < n; i++)
            for (int j = 0; j < adj_list[i].size(); j++)
                if (q[t][adj_list[i][j]] == i) {
                    adj_list[i].erase(adj_list[i].begin() + j);
                    break;
                }
    }

    for (auto qi : q) {
        for (int j : qi) cout << j + 1 << " ";
        cout << "\n";
    }
}
