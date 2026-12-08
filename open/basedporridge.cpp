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

    vector<int> a(k);
    for (int &ai : a) cin >> ai;

    vector<int> pref(k + 1, 0);
    for (int i = 0; i < k; i++) pref[i + 1] = pref[i] + a[i];

    int m = pref.back();
    vector<int> happiness;
    vector<vector<int>> h(n), nodes(n), adj_list(n);
    for (int i = 0; i < n; i++) {
        vector<pair<int, int>> sorted;
        for (int j = 0; j < k; j++) {
            int hij;
            cin >> hij;

            happiness.emplace_back(hij);
            sorted.emplace_back(hij, j);
        }
        sort(sorted.begin(), sorted.end());

        for (auto [hij, j] : sorted)
            for (int p = pref[j]; p < pref[j + 1]; p++) {
                h[i].emplace_back(hij);
                nodes[i].emplace_back(p);
            }
    }
    sort(happiness.begin(), happiness.end());
    happiness.erase(unique(happiness.begin(), happiness.end()), happiness.end());

    int diff = INT_MAX;
    for (int l = 0, r = 0; l < happiness.size(); l++) {
        auto valid = [&](int hl, int hr) {
            for (int i = 0; i < n; i++) {
                int l = lower_bound(h[i].begin(), h[i].end(), hl) - h[i].begin(), r = upper_bound(h[i].begin(), h[i].end(), hr) - h[i].begin();
                if (l == r) return false;
                adj_list[i].assign(nodes[i].begin() + l, nodes[i].begin() + r);
            }
            auto [_, __, matches] = hopcroft_karp(n, m, adj_list);
            return matches == n;
        };

        for (; r < happiness.size() && !valid(happiness[l], happiness[r]); r++);
        if (r == happiness.size()) break;
        diff = min(diff, happiness[r] - happiness[l]);
        if (!diff) break;
    }
    cout << diff;
}
