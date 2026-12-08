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

    int n;
    cin >> n;

    vector<int> p(n);
    for (int &pi : p) cin >> pi;

    vector<int> cw(n), ccw(n);
    vector<vector<int>> adj_list(n);
    for (int i = 0; i < n; i++) {
        cw[i] = (i + p[i]) % n;
        ccw[i] = (i - p[i] + n) % n;

        adj_list[i].emplace_back(cw[i]);
        adj_list[i].emplace_back(ccw[i]);
    }

    auto [l, r, matches] = hopcroft_karp(n, n, adj_list);
    if (matches != n) {
        cout << "no dance";
        exit(0);
    }

    string s(n, 'L');
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    for (int i = 0; i < n; i++)
        if (l[i] == cw[i]) order[i] = r[ccw[i]];
        else {
            s[i] = 'R';
            order[i] = r[cw[i]];
        }

    vector<int> state(n, 0);
    for (int t = 0; t < n; t++)
        if (!state[t]) {
            vector<int> path;
            int v = t;
            while (~v && !state[v]) {
                state[v] = 1;
                path.emplace_back(v);
                v = order[v];
            }

            if (~v && state[v] == 1) {
                int i = v;
                for (int u = order[v]; u != v; u = order[u]) i = min(i, u);

                if (s[i] == 'R') {
                    int u = v;
                    do {
                        s[u] = s[u] == 'L' ? 'R' : 'L';
                        u = order[u];
                    } while (u != v);
                }
            }

            for (int u : path) state[u] = 2;
        }
    cout << s;
}