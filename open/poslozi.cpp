#include <bits/stdc++.h>
using namespace std;

struct Hash {
    template <typename T>
    static inline void combine(size_t &h, const T &v) {
        h ^= Hash{}(v) + 0x9e3779b9 + (h << 6) + (h >> 2);
    }

    template <typename T>
    size_t operator()(const T &v) const {
        if constexpr (requires { tuple_size<T>::value; })
            return apply([](const auto &...e) {
                size_t h = 0;
                (combine(h, e), ...);
                return h;
            }, v);
        else if constexpr (requires { declval<T>().begin(); declval<T>().end(); } && !is_same_v<T, string>) {
            size_t h = 0;
            for (const auto &e : v) combine(h, e);
            return h;
        } else return hash<T>{}(v);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> p(n);
    for (int &pi : p) {
        cin >> pi;
        pi--;
    }

    vector<vector<int>> dist2D(n, vector<int>(n, n));
    for (int i = 0; i < n; i++) dist2D[i][i] = 0;

    vector<pair<int, int>> edges(m);
    for (auto &[a, b] : edges) {
        cin >> a >> b;
        a--;
        b--;

        dist2D[a][b] = dist2D[b][a] = 1;
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++) dist2D[j][k] = min(dist2D[j][k], dist2D[j][i] + dist2D[i][k]);

    vector<bool> visited(11);
    auto h = [&](const auto &v) {
        int d = 0, remaining = n;
        fill(visited.begin(), visited.end(), false);
        for (int i = 0; i < n; i++) {
            d += dist2D[i][v[i]];
            if (visited[i]) continue;
            remaining--;
            for (int j = i; !visited[j]; j = v[j]) visited[j] = true;
        }
        int r = max(remaining, (d + 1) / 2);
        return ((r - remaining) & 1) + r;
    };

    unordered_map<vector<int>, int, Hash> dist{{p, 0}};
    vector<deque<pair<vector<int>, int>>> buckets(2);
    buckets[0].emplace_back(p, 0);
    for (int b = 0, d = h(p);; b ^= 1, d += 2)
        while (!buckets[b].empty()) {
            auto [v, dv] = buckets[b].front();
            buckets[b].pop_front();

            if (dist[v] != dv) continue;
            if (dv == d) {
                cout << dv;
                exit(0);
            }

            for (auto [i, j] : edges) {
                swap(v[i], v[j]);
                auto [it, inserted] = dist.try_emplace(v, dv + 1);
                if (inserted || it->second > dv + 1) {
                    it->second = dv + 1;
                    auto &dq = buckets[b ^ (dv + 1 + h(v) == d)];
                    if (dq.empty() || dv + 1 >= dq.front().second) dq.emplace_front(v, dv + 1);
                    else dq.emplace_back(v, dv + 1);
                }
                swap(v[i], v[j]);
            }
        }
}