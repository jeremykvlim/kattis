#include <bits/stdc++.h>
using namespace std;

template <typename T>
vector<vector<T>> dreyfus_wagner(int n, const vector<array<int, 3>> &edges, const vector<int> &terminals) {
    vector<vector<pair<int, int>>> adj_list(n);
    for (auto [u, v, w] : edges) adj_list[u].emplace_back(v, w);

    int t = terminals.size();
    T inf = numeric_limits<T>::max() >> 2;
    vector<vector<T>> dp(1 << t, vector<T>(n, inf));
    for (int i = 0; i < t; i++) dp[1 << i][terminals[i]] = 0;

    priority_queue<pair<T, int>, vector<pair<T, int>>, greater<>> pq;
    for (int m1 = 1; m1 < 1 << t; m1++) {
        for (int m2 = (m1 - 1) & m1; m2; --m2 &= m1)
            if ((m1 ^ m2) >= m2)
                for (int v = 0; v < n; v++) dp[m1][v] = min(dp[m1][v], dp[m2][v] + dp[m1 ^ m2][v]);

        auto &dist = dp[m1];
        for (int v = 0; v < n; v++)
            if (dist[v] != inf) pq.emplace(dist[v], v);

        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();

            if (d != dist[v]) continue;

            for (auto [u, w] : adj_list[v])
                if (dist[u] > d + w) {
                    dist[u] = d + w;
                    pq.emplace(d + w, u);
                }
        }
    }
    return dp;
}

template <typename T>
vector<T> min_plus_subset_convolve(const vector<T> &a, const vector<T> &b, size_t truncate = INT_MAX) {
    constexpr int size = 16;
    static const auto pairs = [] {
        array<vector<pair<int, int>>, size> pairs;
        for (int s = 0; s < size; s++)
            for (int t = s;; t = (t - 1) & s) {
                pairs[s].emplace_back(t, s ^ t);
                if (!t) break;
            }
        return pairs;
    }();

    int n = min(a.size(), truncate);
    vector<T> c(n, numeric_limits<T>::max() / 4);
    for (int s = 0; s < n; s += size) {
        int m = min(size, n - s);
        for (int t = s;; t = (t - size) & s) {
            for (int i = 0; i < m; i++)
                for (auto [j, k] : pairs[i]) c[i + s] = min(c[i + s], a[j + t] + b[k + (s ^ t)]);
            if (!t) break;
        }
    }
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    unordered_map<string, int> cities;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        cities[s] = i;
    }

    vector<array<int, 3>> edges(2 * m);
    for (int i = 0; i < m; i++) {
        string u, v;
        int c;
        cin >> u >> v >> c;

        edges[2 * i] = {cities[u], cities[v], c};
        edges[2 * i + 1] = {cities[v], cities[u], c};
    }

    vector<int> terminals(8);
    for (int &terminal : terminals) {
        string s;
        cin >> s;

        terminal = cities[s];
    }
    auto dp = dreyfus_wagner<int>(n, edges, terminals);

    vector<int> cost(1 << 4, 0);
    for (int m1 = 1; m1 < 1 << 4; m1++) {
        int m0 = 0;
        for (int i = 0; i < 4; i++)
            if ((m1 >> i) & 1) m0 |= (1 << (2 * i)) | (1 << (2 * i + 1));

        cost[m1] = dp[m0][terminals[__lg(m1 & -m1) << 1]];
    }

    auto mul = [&](const auto &a, const auto &b) {
        return min_plus_subset_convolve(a, b);
    };

    auto pow = [&](auto base, unsigned exponent) {
        auto value = base;

        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };

    cout << pow(cost, 4).back();
}
