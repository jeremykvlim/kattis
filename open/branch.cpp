#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct LARSCH {
    int n, lg, i;
    vector<pair<T, int>> dp, cols;
    vector<int> offset, size, pos;

    LARSCH(int n) : n(n), lg(__lg(n)), i(0), dp(lg), offset(lg + 1), size(lg), pos(lg) {
        for (int p2 = 0; p2 < lg; p2++) offset[p2 + 1] = offset[p2] + (n >> (p2 + 1));
        cols.resize(offset[lg]);
    }

    pair<T, int> query(auto &&get, auto &&cmp) {
        int p2 = 0;
        pair<T, int> optimum;
        for (;;) {
            int r = i >> p2, limit = (r + 1) >> 1, col = !p2 ? i : cols[offset[p2 - 1] + r].second;
            if (p2 == lg) {
                int row = ((r + 1) << p2) - 1;
                if (!p2) optimum = {get(row, col), col};
                else optimum = cols[offset[p2 - 1] + r];
                p2--;
                break;
            }

            if (r & 1) {
                int row = (limit << (p2 + 1)) - 1;
                pair<T, int> p;
                if (!p2) p = {get(row, col), col};
                else p = cols[offset[p2 - 1] + r];
                if (pos[p2] == r || cmp(dp[p2], p)) {
                    pos[p2] = r;
                    dp[p2] = p;
                }
            }

            if (pos[p2] == r) {
                size[p2] = limit;
                if (p2 + 1 < lg) pos[p2 + 1] = limit;
            }

            int temp = size[p2];
            for (; size[p2] > limit; size[p2]--) {
                int row = (size[p2] << (p2 + 1)) - 1;
                pair<T, int> p{get(row, col), col};
                if (!cmp(cols[offset[p2] + size[p2] - 1], p)) break;
                cols[offset[p2] + size[p2] - 1] = p;
            }

            if (temp != size[p2]) size[p2]++;
            else {
                int row = ((size[p2] + 1) << (p2 + 1)) - 1;
                if (row < n) cols[offset[p2] + size[p2]++] = {get(row, col), col};
            }

            if (r & 1) {
                optimum = dp[p2];
                p2--;
                break;
            }

            if ((limit + 1) << (p2 + 1) > n) {
                optimum.second = col;
                break;
            }

            p2++;
        }

        for (; ~p2; p2--) {
            dp[p2] = optimum;
            int r = i >> p2, row = ((r + 1) << p2) - 1, stop = dp[p2].second, col = !p2 ? pos[p2] : cols[offset[p2 - 1] + pos[p2]].second;
            auto next = [&]() -> pair<T, int> {
                if (!p2 || pos[p2] != r) return {get(row, col), col};
                return cols[offset[p2 - 1] + r];
            };
            optimum = next();
            if (col == stop) continue;
            for (pos[p2]++;; pos[p2]++) {
                col = !p2 ? pos[p2] : cols[offset[p2 - 1] + pos[p2]].second;
                auto p = next();
                if (cmp(optimum, p)) optimum = p;
                if (col == stop) break;
            }
        }
        i++;
        return optimum;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, b, s, R;
    cin >> n >> b >> s >> R;

    vector<vector<pair<int, int>>> adj_list_regular(n + 1), adj_list_transpose(n + 1);
    while (R--) {
        int u, v, l;
        cin >> u >> v >> l;

        adj_list_regular[u].emplace_back(v, l);
        adj_list_transpose[v].emplace_back(u, l);
    }

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    auto dijkstra = [&](const auto &adj_list) {
        vector<int> dist(n + 1, 1e9);
        dist[b + 1] = 0;
        pq.emplace(0, b + 1);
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
        return dist;
    };
    auto dist1 = dijkstra(adj_list_regular), dist2 = dijkstra(adj_list_transpose);

    vector<int> d(b);
    for (int i = 0; i < b; i++) d[i] = dist1[i + 1] + dist2[i + 1];
    sort(d.begin(), d.end());

    vector<long long> pref(b + 1, 0);
    for (int i = 0; i < b; i++) pref[i + 1] = pref[i] + d[i];

    auto cost = [&](int l, int r) {
        return (r - l - 1) * (pref[r] - pref[l]);
    };

    vector<pair<long long, int>> dp(b + 1);
    long long l = -1, r = cost(0, b) + 1, m;
    while (l + 1 < r) {
        m = l + (r - l) / 2;

        auto get = [&](int row, int col) -> pair<long long, int> {
            return {dp[col].first + cost(col, row + 1) + m, dp[col].second + 1};
        };

        auto cmp = [&](const auto &p1, const auto &p2) {
            return p1 > p2;
        };

        LARSCH<pair<long long, int>> larsch(b);
        for (int i = 1; i <= b; i++) dp[i] = larsch.query(get, cmp).first;

        if (dp[b].second > s) l = m;
        else r = m;
    }
    cout << dp[b].first - m * s + (r - m) * (dp[b].second - s);
}