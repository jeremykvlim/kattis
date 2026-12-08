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

    int m;
    cin >> m;

    vector<vector<int>> adj_list1(1e3), adj_list2(1e3);
    while (m--) {
        int i, j;
        cin >> i >> j;
        i -= 1e3;
        j -= 2e3;

        adj_list1[i].emplace_back(j);
        if (i != 9) adj_list2[i].emplace_back(j);
    }
    auto [l1, r1, _] = hopcroft_karp(1e3, 1e3, adj_list1);
    auto [cover_l1, cover_r1] = konig(1e3, 1e3, adj_list1, l1, r1);
    auto [l2, r2, __] = hopcroft_karp(1e3, 1e3, adj_list2);
    auto [cover_l2, cover_r2] = konig(1e3, 1e3, adj_list2, l2, r2);

    vector<int> employees;
    if (cover_l1.size() + cover_r1.size() == cover_l2.size() + cover_r2.size() + 1) {
        employees.emplace_back(1009);
        for (int u : cover_l2)
            if (u != 9) employees.emplace_back(1e3 + u);
        for (int v : cover_r2) employees.emplace_back(2e3 + v);
    } else {
        for (int u : cover_l1) employees.emplace_back(1e3 + u);
        for (int v : cover_r1) employees.emplace_back(2e3 + v);
    }

    cout << employees.size() << "\n";
    for (int id : employees) cout << id << "\n";
}
