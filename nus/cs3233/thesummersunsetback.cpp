#include <bits/stdc++.h>
using namespace std;

struct ExtremeSetsTree {
    int n;
    vector<vector<int>> EST;
    vector<long long> cut;

    ExtremeSetsTree(int n, const vector<array<int, 3>> &edges) : n(n), EST(2 * n - 1), cut(n - 1) {
        build(edges);
    }

    void build(const vector<array<int, 3>> &edges) {
        vector<vector<array<int, 3>>> adj_list(n);
        vector<long long> degree(n, 0);
        for (auto [u, v, w] : edges) {
            int i = adj_list[u].size(), j = adj_list[v].size();
            adj_list[u].push_back({v, w, j});
            adj_list[v].push_back({u, w, i});
            degree[u] += w;
            degree[v] += w;
        }

        vector<int> order(n), label(n), state(n, 0);
        iota(order.begin(), order.end(), 0);
        iota(label.begin(), label.end(), 0);
        vector<long long> dist = degree, pref(n + 1, 0);
        for (int l = 0, phase = n, p = n; phase > 1; phase--, p++) {
            if (l < phase) {
                queue<int> pending;
                priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<>> pq;
                for (int i = l; i < phase; i++) {
                    int v = order[i];
                    pending.emplace(v);
                    if (!state[v]) pq.emplace(dist[v], label[v], v);
                    else state[v] = 1;
                }

                for (int i = l; i < phase; i++) {
                    while (!~state[pending.front()]) pending.pop();
                    while (!pq.empty() && !~state[get<2>(pq.top())]) pq.pop();

                    int next = pending.front(), v = next;
                    if (!pq.empty() && pq.top() < make_tuple(dist[next], label[next], next)) v = get<2>(pq.top());

                    for (auto [u, w, j] : adj_list[v]) {
                        if (!~state[u]) continue;
                        if (state[u]) {
                            if (v == next) continue;
                            state[u] = dist[u] = 0;
                            for (auto [t, c, k] : adj_list[u])
                                if (~state[t]) dist[u] += c;
                        }
                        dist[u] -= w;
                        pq.emplace(dist[u], label[u], u);
                    }

                    state[v] = -1;
                    order[i] = v;
                    pref[i + 1] = max(pref[i], dist[v]);
                }
            }

            int u = order[phase - 1], v = order[phase - 2];
            cut[p - n] = degree[u];
            EST[p] = {label[u], label[v]};

            if (adj_list[u].size() < adj_list[v].size()) swap(u, v);
            degree[u] += degree[v];
            for (auto [s, w, i] : adj_list[v])
                if (s == u) {
                    degree[u] -= 2LL * w;
                    adj_list[u][i] = adj_list[u].back();
                    auto [t, c, j] = adj_list[u][i];
                    adj_list[t][j][2] = i;
                    adj_list[u].pop_back();
                } else {
                    adj_list[s][i] = {u, w, (int) adj_list[u].size()};
                    adj_list[u].push_back({s, w, i});
                }
            label[u] = p;
            order[phase - 2] = u;

            l = phase - 1;
            auto sum = 0LL;
            for (int i = phase - 3; i >= 0 && sum < pref[i + 1]; i--) {
                for (auto [t, w, j] : adj_list[order[i]])
                    if (t == u) sum += w;

                if (dist[order[i]] > sum) {
                    l = i;
                    state[u] = 0;
                    dist[u] = sum;
                }
            }
        }
    }

    pair<long long, vector<bool>> global_min_cut() {
        if (n == 1) return {0, {true}};
        auto it = min_element(cut.begin(), cut.end());
        auto min_cut = *it;
        int i = it - cut.begin();
        vector<bool> side(n, false);
        auto dfs = [&](auto &&self, int v) -> void {
            if (v < n) {
                side[v] = true;
                return;
            }
            for (int u : EST[v]) self(self, u);
        };
        dfs(dfs, EST[i + n][0]);
        return {min_cut, side};
    }

    auto & operator[](int i) const {
        return EST[i];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, s;
    cin >> n >> s;

    vector<int> unassigned, parity(2 * s - 1, 1);
    vector<array<int, 3>> edges;
    for (int i = 1; i <= n; i++) {
        char ch;
        int a;
        cin >> ch >> a;

        parity[a - 1] ^= 1;
        if (ch == 'U') {
            int b;
            cin >> b;

            edges.push_back({a - 1, b - 1, 1});
            unassigned.emplace_back(i);
        }
    }

    ExtremeSetsTree est(s, edges);
    for (int i = 0; i < s - 1; i++) {
        int u = est[s + i][0], v = est[s + i][1];
        parity[s + i] = parity[u] ^ parity[v];
        if (!est.cut[i] && (parity[u] || parity[v])) {
            cout << 0;
            exit(0);
        }
    }
    if (parity.back()) {
        cout << 0;
        exit(0);
    }

    while (!est.cut.empty() && !est.cut.back()) est.cut.pop_back();
    if (est.cut.empty()) {
        cout << "IMPOSSIBLE";
        exit(0);
    }

    auto [min_cut, side] = est.global_min_cut();
    bool flip = true;
    for (int i = 0; i < s; i++)
        if (side[i]) flip ^= parity[i];

    cout << min_cut << "\n";
    for (int i = 0; i <  edges.size(); i++) {
        auto [u, v, w] = edges[i];
        if (side[u] == side[v]) continue;
        cout << unassigned[i] << " " << (flip ? v : u) + 1 << "\n";
        flip = false;
    }
}