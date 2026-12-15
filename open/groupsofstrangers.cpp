#include <bits/stdc++.h>
using namespace std;

struct TwoSATSystem {
    int n;
    vector<vector<int>> adj_list;

    TwoSATSystem(int n = 0) : n(n), adj_list(2 * n) {}

    int add_variable() {
        adj_list.emplace_back();
        adj_list.emplace_back();
        return n++;
    }

    void add_clause(int i, int j) {
        i = max(i << 1, -(i << 1 | 1));
        j = max(j << 1, -(j << 1 | 1));
        adj_list[i ^ 1].emplace_back(j);
        adj_list[j ^ 1].emplace_back(i);
    }

    void assign(int i) {
        add_clause(i, i);
    }

    void add_at_most_one(const vector<int> &literals) {
        if (literals.size() < 2) return;

        int prev = ~literals[0];
        for (int i = 2; i < literals.size(); i++) {
            int curr = add_variable();
            add_clause(prev, ~literals[i]);
            add_clause(prev, curr);
            add_clause(~literals[i], curr);
            prev = ~curr;
        }
        add_clause(prev, ~literals[1]);
    }

    vector<int> tarjan() {
        vector<int> order(2 * n, 0), low(2 * n, 0), component(2 * n, 0);
        vector<bool> stacked(2 * n, false);
        stack<int> st;
        int count = 0, sccs = 0;

        auto dfs = [&](auto &&self, int v) -> void {
            order[v] = low[v] = ++count;
            st.emplace(v);
            stacked[v] = true;

            for (int u : adj_list[v])
                if (!order[u]) {
                    self(self, u);
                    low[v] = min(low[v], low[u]);
                } else if (stacked[u]) low[v] = min(low[v], order[u]);

            if (order[v] == low[v]) {
                sccs++;
                int u;
                do {
                    u = st.top();
                    st.pop();
                    stacked[u] = false;
                    component[u] = sccs;
                } while (u != v);
            }
        };

        for (int v = 0; v < 2 * n; v++)
            if (!order[v]) dfs(dfs, v);

        return component;
    }

    pair<bool, vector<int>> solve() {
        vector<int> assignment(n), component = tarjan();
        for (int i = 0; i < n; i++) {
            if (component[i << 1] == component[i << 1 | 1]) return {false, {}};
            assignment[i] = component[i << 1] < component[i << 1 | 1];
        }
        return {true, assignment};
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> edges(m);
    vector<vector<int>> adj_list(n);
    vector<bitset<1000>> coverage(n, bitset<1000>(0));
    for (auto &[u, v] : edges) {
        cin >> u >> v;
        u--;
        v--;

        adj_list[u].emplace_back(v);
        adj_list[v].emplace_back(u);
        coverage[u][v] = coverage[v][u] = true;
    }

    bitset<1000> target(0);
    for (int v = 0; v < n; v++) coverage[v][v] = target[v] = true;

    int s = 0;
    vector<int> managers;
    for (; s < n; s++) {
        int d = adj_list[s].size();
        if (!d || d > 15) continue;

        auto covers = [&](unsigned mask) {
            bitset<1000> covered(0);
            for (; mask; mask &= mask - 1) covered |= coverage[adj_list[s][countr_zero(mask)]];
            return covered == target;
        };
        if (!covers((1U << d) - 1)) continue;

        for (auto mask = 1U; mask < 1U << d; mask++)
            if (popcount(mask) == min(d, 8) && covers(mask)) {
                for (int i = 0; i < d; i++)
                    if (((mask >> i) & 1) && covers(mask ^ (1U << i))) mask ^= 1U << i;

                for (int i = 0; i < d; i++)
                    if ((mask >> i) & 1) managers.emplace_back(adj_list[s][i]);
                break;
            }
        if (!managers.empty()) break;
    }

    int k = managers.size();
    for (int assign = 0; assign < 1 << (k - 1); assign++) {
        vector<unsigned> colors(n, 7);
        colors[s] = 4;
        for (int v : adj_list[s]) colors[v] &= 3;

        for (int i = 0; i < k; i++) {
            int v = managers[i];
            auto mask = 1U << ((assign >> i) & 1);
            colors[v] &= mask;
            for (int u : adj_list[v]) colors[u] &= ~mask;
        }
        if (find(colors.begin(), colors.end(), 0) != colors.end()) continue;

        TwoSATSystem sat(n);
        for (int v = 0; v < n; v++)
            if (has_single_bit(colors[v])) sat.assign(~v);

        for (auto [u, v] : edges)
            for (auto mask = colors[u] & colors[v]; mask; mask &= mask - 1) {
                int c = countr_zero(mask);
                sat.add_clause(c == countr_zero(colors[u]) ? u : ~u, c == countr_zero(colors[v]) ? v : ~v);
            }

        auto [satisfiable, assignment] = sat.solve();
        if (!satisfiable) continue;

        for (int v = 0; v < n; v++) cout << (assignment[v] ? bit_width(colors[v]) : countr_zero(colors[v]) + 1) << " ";
        exit(0);
    }
    cout << "Impossible";
}
