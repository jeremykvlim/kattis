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

    int R, C, n;
    cin >> R >> C >> n;

    vector<vector<char>> grid(R, vector<char>(C));
    vector<pair<int, int>> robots, people;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            cin >> grid[i][j];

            if (grid[i][j] == 'R') robots.emplace_back(i, j);
            else if (grid[i][j] == 'P') people.emplace_back(i, j);
        }

    int d = -1;
    vector<int> dx{1, 0, -1, 0}, dy{0, 1, 0, -1};
    vector<vector<int>> time(n, vector<int>(n, -1));
    queue<pair<int, int>> q;
    for (int i = 0; i < n; i++) {
        auto [sr, sc] = robots[i];
        vector<vector<int>> dist(R, vector<int>(C, -1));
        dist[sr][sc] = 0;
        q.emplace(sr, sc);
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (int k = 0; k < 4; k++) {
                int x = r + dx[k], y = c + dy[k];
                if (!(0 <= x && x < R && 0 <= y && y < C) || grid[x][y] == '#') continue;
                if (!~dist[x][y]) {
                    dist[x][y] = dist[r][c] + 1;
                    q.emplace(x, y);
                }
            }
        }

        for (int j = 0; j < n; j++) {
            auto [pr, pc] = people[j];
            if (dist[pr][pc] != -1) {
                time[i][j] = dist[pr][pc];
                d = max(d, dist[pr][pc]);
            }
        }
    }

    auto matchable = [&](int t) -> bool {
        vector<vector<int>> adj_list(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (time[i][j] != -1 && time[i][j] <= t) adj_list[i].emplace_back(j);

        auto [l, r, matches] = hopcroft_karp(n, n, adj_list);
        return matches == n;
    };

    int l = 0, r = d, mid;
    while (l + 1 < r) {
        mid = l + (r - l) / 2;

        if (matchable(mid)) r = mid;
        else l = mid;
    }
    cout << r;
}
