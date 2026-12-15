#include <bits/stdc++.h>
using namespace std;

template <typename T>
vector<vector<T>> held_karp(int n, const vector<vector<T>> &dist, int src = 0) {
    T inf = numeric_limits<T>::max() / 4;
    vector<vector<T>> dp(1 << n, vector<T>(n, inf));

    for (int i = 0; i < n; i++) dp[1 << i][i] = dist[src][i + 1];

    for (int m1 = 1; m1 < 1 << n; m1++)
        for (int i = 0; i < n; i++)
            if ((m1 >> i) & 1)
                if (dp[m1][i] != inf)
                    for (int m2 = m1 ^ ((1 << n) - 1); m2; m2 &= m2 - 1) {
                        int j = countr_zero((unsigned) m2), m3 = m1 | (1 << j);
                        dp[m3][j] = min(dp[m3][j], dp[m1][i] + dist[i + 1][j + 1]);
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

    int n, e, k, t, l, a_max;
    cin >> n >> e >> k >> t >> l >> a_max;

    vector<vector<pair<int, int>>> adj_list(n);
    while (e--) {
        int u, v, w;
        cin >> u >> v >> w;

        adj_list[u - 1].emplace_back(v - 1, w);
        adj_list[v - 1].emplace_back(u - 1, w);
    }

    vector<int> quests(k + 1), indices(n, -1);
    for (int i = 1; i <= k; i++) {
        cin >> quests[i];
        quests[i]--;

        indices[quests[i]] = i - 1;
    }

    int spell_mask = 0;
    while (l--) {
        int s;
        cin >> s;

        spell_mask |= 1 << indices[s - 1];
    }

    vector<long long> dist(n);
    vector<vector<long long>> d(k + 1, vector<long long>(k + 1));
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    for (int i = 0; i <= k; i++) {
        fill(dist.begin(), dist.end(), 1e18);
        dist[quests[i]] = 0;
        pq.emplace(0, quests[i]);
        while (!pq.empty()) {
            auto [dv, v] = pq.top();
            pq.pop();

            if (dv != dist[v]) continue;

            for (auto [u, w] : adj_list[v])
                if (dist[u] > dv + w) {
                    dist[u] = dv + w;
                    pq.emplace(dist[u], u);
                }
        }

        for (int j = 0; j <= k; j++) d[i][j] = dist[quests[j]];
    }

    long long time = 1e18;
    auto dp = held_karp(k, d);
    for (int i = 0; i < k; i++) time = min(time, dp.back()[i] + d[i + 1][0]);

    if (!spell_mask) {
        cout << time;
        exit(0);
    }

    int all = 1 << k;
    vector<long long> first(all, 1e18), middle(all, 1e18), last(all, 1e18);
    last[0] = 0;
    for (int m1 = 1; m1 < all; m1++) {
        for (int m2 = m1; m2; m2 &= m2 - 1) {
            int i = countr_zero((unsigned) m2);
            last[m1] = min(last[m1], dp[m1][i]);
        }

        for (int m2 = m1 & spell_mask; m2; m2 &= m2 - 1) {
            int i = countr_zero((unsigned) m2);
            first[m1] = min(first[m1], max((long long) t, dp[m1][i]));
        }
    }

    fill(d[0].begin(), d[0].end(), 0);
    dp = held_karp(k, d);
    for (int m1 = 1; m1 < all; m1++)
        for (int m2 = m1 & spell_mask; m2; m2 &= m2 - 1) {
            int i = countr_zero((unsigned) m2);
            middle[m1] = min(middle[m1], max((long long) t, dp[m1][i]));
        }

    for (int a = 1; a < a_max; a++)
        for (int m1 = all - 1; m1; m1--)
            for (int m2 = m1; m2; m2 &= m2 - 1) {
                int m3 = m1 ^ (m2 & -m2);
                first[m1] = min(first[m1], first[m3]);
                middle[m1] = min(middle[m1], middle[m3]);
            }
    time = min(time, first.back());

    auto mul = [&](const auto &a, const auto &b) {
        return min_plus_subset_convolve(a, b, all - 1);
    };

    auto pow = [&](auto base, unsigned exponent) {
        auto value = base;
        
        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };

    if (k > 2) {
        auto temp = middle;
        temp[0] = 0;
        first = mul(first, pow(temp, k - 2));
    }

    for (int m1 = 1; m1 < all - 1; m1++) {
        int m2 = (all - 1) ^ m1;
        time = min(time, first[m1] + last[m2]);
        if (m2 & (m2 - 1)) time = min(time, first[m1] + middle[m2]);
    }
    cout << time;
}