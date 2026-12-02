#include <bits/stdc++.h>
using namespace std;

template <typename T>
auto rerooting_dp(int n, const vector<tuple<int, int, T>> &edges, const vector<pair<int, int>> &auxiliary) {
    vector<vector<pair<int, T>>> adj_list(n);
    for (auto [u, v, w] : edges) {
        adj_list[u].emplace_back(v, w);
        adj_list[v].emplace_back(u, w);
    }

    vector<int> order, parent(n, -1);
    vector<T> parent_w(n, 0);
    auto dfs = [&](auto &&self, int v = 0) -> void {
        order.emplace_back(v);
        for (auto [u, w] : adj_list[v])
            if (u != parent[v]) {
                parent[u] = v;
                parent_w[u] = w;
                self(self, u);
            }
    };
    parent[0] = -2;
    dfs(dfs);

    using State = pair<int, int>;
    auto base = [&]() -> State {
        return {INT_MIN, 0};
    };

    auto merge = [&](const State &s1, const State &s2) -> State {
        return {max(s1.first, s2.first), max(s1.second, s2.second)};
    };

    auto finalize = [&](vector<pair<State, int>> &states, int v) -> State {
        auto t = base();
        for (auto [s, _] : states) t = merge(t, s);

        auto [delta, len] = auxiliary[v];
        if (!v) t.first = delta;
        else if (t.first != INT_MIN) t.first += delta;
        else t.second = max(t.second, len);
        return t;
    };

    auto climb = [&](State s, T w) -> State {
        return s;
    };

    reverse(order.begin(), order.end());
    vector<State> up(n, base());
    for (int v : order) {
        vector<pair<State, int>> states;
        for (auto [u, w] : adj_list[v])
            if (u != parent[v]) states.emplace_back(climb(up[u], w), u);
        up[v] = finalize(states, v);
    }

    reverse(order.begin(), order.end());
    vector<State> down(n, base()), dp(n, base());
    for (int v : order) {
        vector<pair<State, int>> states;
        if (parent[v] != -2) states.emplace_back(climb(down[v], parent_w[v]), -1);
        for (auto [u, w] : adj_list[v])
            if (u != parent[v]) states.emplace_back(climb(up[u], w), u);
        dp[v] = finalize(states, v);

        int m = states.size();
        vector<State> pref(m), suff(m);
        for (int i = 0; i < m; i++) pref[i] = (!i ? states[i].first : merge(pref[i - 1], states[i].first));
        for (int i = m - 1; ~i; i--) suff[i] = (i == m - 1 ? states[i].first : merge(suff[i + 1], states[i].first));

        for (int k = 0; k < m; k++)
            if (~states[k].second) {
                vector<pair<State, int>> s;
                if (k) s.emplace_back(pref[k - 1], -1);
                if (k + 1 < m) s.emplace_back(suff[k + 1], -1);
                down[states[k].second] = finalize(s, v);
            }
    }
    return dp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj_list_regular(n), adj_list_transpose(n);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;

        adj_list_regular[u - 1].emplace_back(v - 1, w);
        adj_list_transpose[v - 1].emplace_back(u - 1, w);
    }

    auto dijkstra = [&](const auto &adj_list) -> tuple<vector<long long>, vector<int>, vector<int>> {
        vector<long long> dist(n, LLONG_MAX);
        dist[0] = 0;
        vector<int> len(n, 0), prev(n, -1);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.emplace(0, 0);
        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();

            if (d != dist[v]) continue;

            for (auto [u, w] : adj_list[v])
                if (dist[u] > d + w) {
                    dist[u] = d + w;
                    len[u] = len[v] + 1;
                    prev[u] = v;
                    pq.emplace(dist[u], u);
                } else if (dist[u] == d + w && len[u] < len[v] + 1) {
                    len[u] = len[v] + 1;
                    prev[u] = v;
                }
        }
        return {dist, len, prev};
    };
    auto [dist, len, prev] = dijkstra(adj_list_regular);
    auto [dist_transpose, len_transpose, prev_transpose] = dijkstra(adj_list_transpose);

    vector<vector<int>> adj_list(n);
    vector<tuple<int, int, int>> edges;
    for (int v = 1; v < n; v++) {
        adj_list[prev_transpose[v]].emplace_back(v);
        edges.emplace_back(prev_transpose[v], v, 0);
    }

    int count = 0;
    vector<int> in(n), out(n);
    auto dfs = [&](auto &&self, int v = 0) -> void {
        in[v] = count++;
        for (int u : adj_list[v]) self(self, u);
        out[v] = count;
    };
    dfs(dfs);

    auto ancestor = [&](int v, int u) {
        return in[v] <= in[u] && in[u] < out[v];
    };

    vector<pair<int, int>> delta(n);
    for (int v = 0; v < n; v++) {
        for (auto [u, w] : adj_list_regular[v])
            if (dist[u] + dist_transpose[v] > w && !ancestor(u, v)) {
                delta[v].first++;
                if (ancestor(v, u)) delta[u].first--;
            }
        delta[v].second = len[v];
    }

    auto dp = rerooting_dp(n, edges, delta);
    vector<int> attractions;
    for (int v = 0; v < n; v++) {
        auto [d, longest] = dp[v];
        if (!d && len_transpose[v] + longest == n - 1) attractions.emplace_back(v);
    }

    cout << attractions.size() << "\n";
    for (int v : attractions) cout << v + 1 << " ";
}