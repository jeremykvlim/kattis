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

struct DisjointSets {
    vector<int> sets;

    int find(int v) {
        while (sets[v] >= 0) {
            int p = sets[v];
            if (sets[p] >= 0) sets[v] = sets[p];
            v = p;
        }
        return v;
    }

    bool unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return false;

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return true;
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> grid(n, string(4, ' '));
    for (int i = 3; ~i; i--)
        for (auto &row : grid) cin >> row[i];

    DisjointSets dsu(n);
    unordered_map<string, int> indices{{"", 0}};
    for (auto &row : grid)
        for (int i = 0; i < 4; i++) {
            dsu.unite(row[0] - 'a', row[i] - 'a');
            for (int k = 1; k <= 4; k++) {
                indices.emplace(string(k, row[i]), indices.size());
                if (i + k <= 4) indices.emplace(row.substr(0, i) + string(k, row[i]), indices.size());
            }
        }

    int m = indices.size();
    vector<int> color(m), saved(m), len(m);
    vector<vector<array<int, 3>>> moves(m, vector<array<int, 3>>(m));
    for (auto &[s, i] : indices) {
        if (!i) continue;
        color[i] = s[0] - 'a';
        saved[i] = 2 * min(s.size(), s.find_first_not_of(s[0])) - count(s.begin(), s.end(), s[0]);
        len[i] = s.size();
        int run = len[i] - s.find_last_not_of(s.back()) - 1;
        for (auto &[t, j] : indices) {
            if (t.size() == 4 || (j ? t.back() != s.back() : run == len[i])) continue;
            int w = min(run, 4 - (int) t.size());
            moves[i][j] = {indices[s.substr(0, len[i] - w)], indices[t + string(w, s.back())], w};
        }
    }

    int water = 0;
    for (int root = 0; root < n; root++) {
        if (dsu.find(root) != root || dsu.size(root) == 1) continue;
        array<int, 18> src{};
        int size = 2;
        for (auto &row : grid)
            if (dsu.find(row[0] - 'a') == root) src[size++] = indices[row];

        unordered_map<array<int, 18>, int, Hash> dist;
        vector<deque<pair<int, array<int, 18>>>> buckets(9);
        int d = 0;
        auto relax = [&](auto &u, int du) {
            sort(u.begin(), u.begin() + size);
            auto [it, inserted] = dist.emplace(u, du);
            if (!inserted && it->second <= du) return;

            it->second = du;
            array<int, 16> temp{};
            for (int i : u) temp[color[i]] = max(temp[color[i]], saved[i]);
            int h = 4 * (size - 2) - accumulate(temp.begin(), temp.end(), 0);
            if (!du) d = h;
            auto &dq = buckets[(du + h) % 9];
            if (dq.empty() || du >= dq.front().first) dq.emplace_front(du, u);
            else dq.emplace_back(du, u);
        };

        relax(src, 0);
        for (;;) {
            for (; buckets[d % 9].empty(); d++);

            auto [dv, v] = buckets[d % 9].front();
            buckets[d % 9].pop_front();

            if (dist[v] != dv) continue;
            if (dv == d) break;

            for (int j = 0; j < size; j++) {
                if (len[v[j]] == 4 || (j && v[j] == v[j - 1])) continue;
                for (int i = 0; i < size; i++) {
                    auto [s, t, w] = moves[v[i]][v[j]];
                    if (!w || i == j) continue;
                    auto u = v;
                    tie(u[i], u[j]) = tie(s, t);
                    relax(u, dv + w);
                }
            }
        }
        water += d;
    }
    cout << water;
}