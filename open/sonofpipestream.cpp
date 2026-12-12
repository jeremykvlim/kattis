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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    double V, a;
    cin >> n >> p >> V >> a;

    vector<array<int, 3>> pipes(p);
    FlowNetwork<int> fn1(n + 1);
    for (auto &[j, k, c] : pipes) {
        cin >> j >> k >> c;

        fn1.add_arc(j, k, c, c);
    }
    fn1.add_arc(0, 1, INT_MAX);
    fn1.add_arc(0, 2, INT_MAX);

    auto flow = fn1.max_flow(0, 3);
    vector<vector<double>> delta1(n + 1, vector<double>(n + 1, 0));
    for (auto [u, v, f] : fn1.flow_decomposition()) {
        delta1[u][v] += f;
        delta1[v][u] -= f;
    }

    auto FV = delta1[0][1], target = flow * a;
    if (FV != target) {
        FlowNetwork<double> fn2(n + 1);
        for (auto [j, k, c] : pipes) fn2.add_arc(j, k, c - delta1[j][k], c + delta1[j][k]);

        if (target > FV) {
            fn2.add_arc(0, 1, target - FV);
            FV += fn2.max_flow(0, 2);
        } else {
            fn2.add_arc(0, 2, FV - target);
            FV -= fn2.max_flow(0, 1);
        }

        for (auto [u, v, f] : fn2.flow_decomposition()) {
            delta1[u][v] += f;
            delta1[v][u] -= f;
        }
    }

    FlowNetwork<double> fn2(n + 1);
    for (auto [j, k, c] : pipes) fn2.add_arc(j, k, max(0., delta1[j][k]), max(0., -delta1[j][k]));
    fn2.add_arc(0, 1, FV);

    fn2.max_flow(0, 3);
    vector<vector<double>> delta2(n + 1, vector<double>(n + 1, 0));
    for (auto [u, v, f] : fn2.flow_decomposition()) {
        delta2[u][v] += f;
        delta2[v][u] -= f;
    }

    for (auto [j, k, c] : pipes) cout << fixed << setprecision(6) << delta2[j][k] / V << " " << delta1[j][k] - delta2[j][k] << "\n";
    cout << fixed << setprecision(6) << pow(FV / V, a) * pow(flow - FV, 1 - a) << "\n";
}