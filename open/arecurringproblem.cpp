#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<array<long long, 3>> dp{{1, 0, 0}};
    vector<vector<array<int, 3>>> dag(1);
    auto add_edge = [&](const array<int, 3> &e) {
        dag.back().emplace_back(e);
        dp.back()[0] += dp[e[0]][0];
    };

    int x = 1;
    for (;; x++) {
        dp.push_back({0, x, 0});
        dag.emplace_back();
        for (int ci = 1; ci <= x; ci++)
            for (int ai = 1; ci * ai <= x; ai++) add_edge({x - ci * ai, ci, ai});
        if (n <= dp[x][0]) break;
        n -= dp[x][0];
    }

    vector<vector<array<long long, 3>>> memo(dp.size());
    vector<pair<long long, array<int, 3>>> temp;
    auto dfs1 = [&](auto &&self, int v, long long a) -> pair<int, int> {
        if (!v) return {0, 1};
        for (auto [b, l, r] : memo[v])
            if (a == b) return {l, r};

        int s = temp.size();
        for (auto [u, ci, ai] : dag[v]) {
            auto [l, r] = self(self, u, v <= x ? ai : dp[v][2]);
            for (int t = l; t < r; t++) temp.emplace_back(dp[t][1] + ci * a, array{t, ci, ai});
        }
        sort(temp.begin() + s, temp.end());

        int l = dp.size();
        for (int i = s; i < temp.size(); i++) {
            auto [y, edge] = temp[i];
            if (dp.size() == l || dp.back()[1] != y) {
                dp.push_back({0, y, a});
                dag.emplace_back();
            }
            add_edge(edge);
        }
        temp.resize(s);
        int r = dp.size();
        memo.resize(r);
        memo[v].push_back({a, l, r});
        return {l, r};
    };

    int v = x;
    for (int remaining = 2 * x - 2; remaining && dp[v][0] > 1; remaining--) {
        auto [l, r] = dfs1(dfs1, v, dp[v][1]);
        for (v = l; n > dp[v][0]; v++) n -= dp[v][0];
    }

    vector<pair<vector<int>, vector<int>>> rec;
    auto dfs2 = [&](auto &&self, int v) -> void {
        if (!v) rec.emplace_back();

        for (auto [u, ci, ai] : dag[v]) {
            int s = rec.size();
            self(self, u);
            for (int i = s; i < rec.size(); i++) {
                rec[i].first.emplace_back(ci);
                rec[i].second.emplace_back(ai);
            }
        }
    };
    dfs2(dfs2, v);

    nth_element(rec.begin(), rec.begin() + n - 1, rec.end());
    auto &[c, a] = rec[n - 1];

    cout << c.size() << "\n";
    for (auto ci : c) cout << ci << " ";
    cout << "\n";
    for (auto ai : a) cout << ai << " ";
    cout << "\n";

    vector<long long> s(a.begin(), a.end());
    for (int i = 0; i < 10; i++) {
        s.emplace_back(inner_product(c.begin(), c.end(), s.begin() + i, 0LL));
        cout << s.back() << " ";
    }
}