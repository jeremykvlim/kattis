#include <bits/stdc++.h>
using namespace std;

template <typename T>
vector<T> min_max_subset_convolve(const vector<T> &a, const vector<T> &b, size_t truncate = INT_MAX) {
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
                for (auto [j, k] : pairs[i]) c[i + s] = min(c[i + s], max(a[j + t], b[k + (s ^ t)]));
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

    vector<vector<long long>> dist(n + 2, vector<long long>(n + 2, INT_MAX));
    while (m--) {
        int u, v;
        long long w;
        cin >> u >> v >> w;

        dist[u][v] = dist[v][u] = min(dist[v][u], w);
    }

    for (int i = 0; i < n + 2; i++) dist[i][i] = 0;
    for (int i = 0; i < n + 2; i++)
        for (int j = 0; j < n + 2; j++)
            for (int k = 0; k < n + 2; k++) dist[j][k] = min(dist[j][k], dist[j][i] + dist[i][k]);

    vector<long long> time(1 << n, INT_MAX);
    for (int p1 = 1; p1 < n + 1; p1++)
        for (int p2 = 1; p2 < n + 1; p2++)
            for (int p3 = 1; p3 < n + 1; p3++)
                for (int p4 = 1; p4 < n + 1; p4++)
                    for (int p5 = 1; p5 < n + 1; p5++)
                        time[((1 << p1) | (1 << p2) | (1 << p3) | (1 << p4) | (1 << p5)) >> 1] =
                                min(time[((1 << p1) | (1 << p2) | (1 << p3) | (1 << p4) | (1 << p5)) >> 1],
                                    dist[0][p1] + dist[p1][p2] + dist[p2][p3] + dist[p3][p4] + dist[p4][p5] + dist[p5][n + 1] +
                                    5 * (1 + (p1 != p2) + (p2 != p3) + (p3 != p4) + (p4 != p5)));

    time[0] = 0;
    auto mul = [&](const auto &a, const auto &b) {
        return min_max_subset_convolve(a, b);
    };

    auto pow = [&](auto base, unsigned exponent) {
        auto value = base;
        
        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };
    cout << pow(time, (n + 4) / 5).back();
}
