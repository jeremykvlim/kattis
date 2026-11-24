#include <bits/stdc++.h>
using namespace std;

template <typename T>
pair<T, vector<int>> jonker_volgenant(const vector<vector<T>> &C) {
    int n = C.size(), m = C[0].size();

    vector<T> dist(m), potential(m);
    vector<int> row_match(n, -1), col_match(m, -1), cols(m), prev(m);
    iota(cols.begin(), cols.end(), 0);
    T d = 0;
    for (int i = 0, c1 = -1, temp = 0; i < n; i++) {
        for (int c = 0; c < m; c++) {
            dist[c] = C[i][c] - potential[c];
            prev[c] = i;
        }

        int s = 0, t = 0;
        for (;;) {
            if (s == t) {
                temp = s;
                d = dist[cols[t++]];
                for (int j = t; j < m; j++) {
                    c1 = cols[j];
                    if (d < dist[c1]) continue;
                    if (d > dist[c1]) {
                        d = dist[c1];
                        t = s;
                    }
                    cols[j] = exchange(cols[t++], c1);
                }

                for (int j = s; j < t; j++)
                    if (!~col_match[c1 = cols[j]]) goto done;
            }

            int c2 = cols[s++], r = col_match[c2];
            for (int j = t; j < m; j++) {
                c1 = cols[j];
                if (dist[c1] > C[r][c1] - C[r][c2] + potential[c2] - potential[c1] + d) {
                    dist[c1] = C[r][c1] - C[r][c2] + potential[c2] - potential[c1] + d;
                    prev[c1] = r;

                    if (dist[c1] == d) {
                        if (!~col_match[c1]) goto done;
                        cols[j] = exchange(cols[t++], c1);
                    }
                }
            }
        }
        done:;

        for (int j = 0; j < temp; j++) potential[cols[j]] += dist[cols[j]] - d;
        for (int r = -1; r != i;) {
            r = col_match[c1] = prev[c1];
            swap(c1, row_match[r]);
        }
    }

    T cost = 0;
    for (int i = 0; i < n; i++) cost += C[i][row_match[i]];
    return {cost, row_match};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    auto sum = 0LL;
    vector<int> prev(n), curr(n);
    vector<vector<pair<int, int>>> indices(2001);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> curr[j];

            sum += curr[j];
            if (j) {
                int w = curr[j - 1] + curr[j];
                if (indices[w].size() <= 7 * (k - 1)) indices[w].emplace_back(i * n + j - 1, i * n + j);
            }

            if (i) {
                int w = prev[j] + curr[j];
                if (indices[w].size() <= 7 * (k - 1)) indices[w].emplace_back((i - 1) * n + j, i * n + j);
            }
        }
        swap(prev, curr);
    }

    vector<int> vertices;
    vector<array<int, 3>> edges;
    for (int w = 2e3; ~w && edges.size() <= 7 * (k - 1); w--)
        for (auto [u, v] : indices[w]) {
            edges.push_back({u, v, w});
            vertices.emplace_back(u);
            vertices.emplace_back(v);
            if (edges.size() > 7 * (k - 1)) break;
        }
    sort(vertices.begin(), vertices.end());
    vertices.erase(unique(vertices.begin(), vertices.end()), vertices.end());

    int m = vertices.size();

    auto parity = [&](int v) {
        return (v / n + v % n) & 1;
    };

    auto mid = stable_partition(vertices.begin(), vertices.end(), [&](int v) { return !parity(v); });
    int l = mid - vertices.begin(), r = m - l;
    vector<vector<int>> C(m - k, vector<int>(m - k, 1e5));
    for (auto [u, v, w] : edges) {
        if (parity(u)) swap(u, v);
        int i = lower_bound(vertices.begin(), mid, u) - vertices.begin(), j = lower_bound(mid, vertices.end(), v) - mid;
        C[i][j] = -w;
    }

    for (int i = 0; i < l; i++)
        for (int j = r; j < m - k; j++) C[i][j] = 0;

    for (int i = l; i < m - k; i++)
        for (int j = 0; j < r; j++) C[i][j] = 0;
    cout << sum + jonker_volgenant(C).first;
}