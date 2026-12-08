#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FlowNetwork {
    struct Arc {
        int u, rev;
        T cap, initial_cap;
        Arc(int u, int rev, T cap) : u(u), rev(rev), cap(cap), initial_cap(cap) {}
    };

    int n;
    vector<vector<Arc>> network;
    vector<int> dist;
    vector<typename vector<Arc>::iterator> it;

    FlowNetwork(int n) : n(n), network(n), dist(n), it(n) {}

    void add_arc(int u, int v, T cap_uv, T cap_vu = 0) {
        if (u == v) return;

        network[u].emplace_back(v, network[v].size(), cap_uv);
        network[v].emplace_back(u, network[u].size() - 1, cap_vu);
    }

    bool bfs(int s, int t) {
        fill(dist.begin(), dist.end(), -1);
        dist[s] = 0;
        queue<int> q;
        q.emplace(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (auto [u, _, cap, __] : network[v])
                if (cap > 0 && !~dist[u]) {
                    dist[u] = dist[v] + 1;
                    q.emplace(u);
                }
        }
        return ~dist[t];
    }

    T dfs(int v, int t, T flow) {
        if (v == t) return flow;

        for (; it[v] != network[v].end(); it[v]++) {
            auto &[u, rev, cap, _] = *it[v];
            if (cap > 0 && dist[u] == dist[v] + 1) {
                T f = dfs(u, t, min(flow, cap));
                if (f > 0) {
                    cap -= f;
                    network[u][rev].cap += f;
                    return f;
                }
            }
        }
        return (T) 0;
    }

    T max_flow(int s, int t) {
        T flow = 0, f;
        while (bfs(s, t)) {
            for (int v = 0; v < n; v++) it[v] = network[v].begin();
            while ((f = dfs(s, t, numeric_limits<T>::max())) > 0) flow += f;
        }
        return flow;
    }

    vector<tuple<int, int, T>> flow_decomposition() {
        vector<tuple<int, int, T>> path;
        for (int v = 0; v < n; v++)
            for (auto [u, _, cap, initial_cap] : network[v])
                if (cap > 0 && cap > initial_cap) path.emplace_back(u, v, cap - initial_cap);

        return path;
    }
};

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

    vector<string> buttons(n);
    for (auto &line : buttons) cin >> line;

    FlowNetwork<int> fn(2 * n + 2);
    vector<int> degree_r(n, 0), degree_c(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (buttons[i][j] == 'Y') {
                fn.add_arc(i, j + n, 1);
                degree_r[i]++;
                degree_c[j]++;
            }

    auto temp = fn;
    int l = 0, r = min(*min_element(degree_r.begin(), degree_r.end()), *min_element(degree_c.begin(), degree_c.end())) + 1, m;
    while (l + 1 < r) {
        m = l + (r - l) / 2;

        for (int i = 0; i < n; i++) {
            fn.add_arc(2 * n, i, m);
            fn.add_arc(i + n, 2 * n + 1, m);
        }

        if (fn.max_flow(2 * n, 2 * n + 1) == m * n) l = m;
        else r = m;

        fn = temp;
    }

    int k = l;
    cout << k << "\n";
    if (!k) exit(0);

    for (int i = 0; i < n; i++) {
        fn.add_arc(2 * n, i, k);
        fn.add_arc(i + n, 2 * n + 1, k);
    }
    fn.max_flow(2 * n, 2 * n + 1);

    vector<vector<bool>> adj_matrix(n, vector<bool>(n, false));
    for (auto [u, v, f] : fn.flow_decomposition())
        if (0 <= u && u < n && n <= v && v < 2 * n && f) adj_matrix[u][v - n] = true;

    while (k--) {
        vector<vector<int>> adj_list(n);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (adj_matrix[u][v]) adj_list[u].emplace_back(v);

        auto [L, R, matches] = hopcroft_karp(n, n, adj_list);
        for (int v = 0; v < n; v++) {
            cout << R[v] + 1 << " ";
            adj_matrix[R[v]][v] = false;
        }
        cout << "\n";
    }
}
