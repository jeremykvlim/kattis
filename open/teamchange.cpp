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

pair<vector<int>, vector<int>> konig(int n, int m, const vector<vector<int>> &adj_list, const vector<int> &l, const vector<int> &r) {
    vector<bool> visited_l(n, false), visited_r(m, false);
    queue<pair<int, bool>> q;
    for (int v = 0; v < n; v++)
        if (!~l[v]) {
            visited_l[v] = true;
            q.emplace(v, true);
        }

    while (!q.empty()) {
        auto [v, left] = q.front();
        q.pop();

        if (left) {
            for (int u : adj_list[v])
                if (!visited_r[u] && l[v] != u) {
                    visited_r[u] = true;
                    q.emplace(u, false);
                }
        } else {
            int u = r[v];
            if (u != -1 && !visited_l[u]) {
                visited_l[u] = true;
                q.emplace(u, true);
            }
        }
    }

    vector<int> cover_l, cover_r;
    for (int v = 0; v < n; v++)
        if (!visited_l[v]) cover_l.emplace_back(v);
    for (int v = 0; v < m; v++)
        if (visited_r[v]) cover_r.emplace_back(v);

    return {cover_l, cover_r};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, R;
    string curr, req;
    cin >> n >> R >> curr >> req;

    vector<pair<int, int>> rivalries(R);
    for (auto &[a, b] : rivalries) {
        cin >> a >> b;
        a--;
        b--;
    }

    vector<bool> diff(n, false), same(n, false);
    for (int i = 0; i < n; i++) {
        if (req[i] != '?' && curr[i] != req[i]) diff[i] = true;
        if (req[i] != '?' && curr[i] == req[i]) same[i] = true;
    }

    vector<vector<int>> adj_list(n);
    for (auto [a, b] : rivalries) {
        if (!diff[a] && !same[b]) adj_list[a].emplace_back(b);
        if (!diff[b] && !same[a]) adj_list[b].emplace_back(a);
    }
    for (int i = 0; i < n; i++)
        if (!diff[i] && !same[i]) adj_list[i].emplace_back(i);

    auto [l, r, matches] = hopcroft_karp(n, n, adj_list);
    auto [cover_l, cover_r] = konig(n, n, adj_list, l, r);

    vector<bool> cl(n, false), cr(n, false);
    for (int v : cover_l) cl[v] = true;
    for (int v : cover_r) cr[v] = true;

    string teams(n, 'X');
    for (int i = 0; i < n; i++) {
        if (diff[i]) cl[i] = true;
        if (same[i]) cr[i] = true;

        if (cl[i] && !cr[i]) teams[i] = curr[i] == 'A' ? 'B' : 'A';
        else if (!cl[i] && cr[i]) teams[i] = curr[i];
    }
    cout << teams;
}
