#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<tuple<int, int, bool>>> adj_list(n);
    for (int _ = 0; _ < n - 1; _++) {
        int a, b, x;
        bool t;
        cin >> a >> b >> x >> t;

        adj_list[a - 1].emplace_back(b - 1, x, t);
        adj_list[b - 1].emplace_back(a - 1, x, t);
    }

    vector<long double> liquid(n);
    for (auto &k : liquid) cin >> k;

    auto dfs = [&](auto &&self, int v = 0, int prev = -1) -> long double {
        auto k = liquid[v];
        for (auto [u, x, t] : adj_list[v])
            if (u != prev) {
                auto l = self(self, u, v);
                if (t && l > 1) l = sqrtl(l);
                k = max(k, l * 100 / x);
            }
        return k;
    };
    cout << fixed << setprecision(3) << dfs(dfs);
}