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

    int m, n;
    cin >> m >> n;

    vector<vector<int>> board(m, vector<int>(n));
    for (auto &row : board)
        for (int &color : row) cin >> color;

    auto rotate = [&](const array<int, 6> &die, int dir) -> array<int, 6> {
        auto [one, two, three, four, five, six] = die;
        if (!dir) return {five, one, three, four, six, two};
        else if (dir == 1) return {two, six, three, four, one, five};
        else if (dir == 2) return {four, two, one, six, five, three};
        else return {three, two, six, one, five, four};
    };
    vector<array<int, 6>> dice{{1, 2, 3, 4, 5, 6}};
    vector<array<int, 4>> next;
    for (int i = 0; i < dice.size(); i++) {
        next.push_back({0, 0, 0, 0});
        for (int dir = 0; dir < 4; dir++) {
            auto die = rotate(dice[i], dir);
            next[i][dir] = find(dice.begin(), dice.end(), die) - dice.begin();
            if (next[i][dir] == dice.size()) dice.emplace_back(die);
        }
    }

    vector<int> dr{-1, 1, 0, 0}, dc{0, 0, -1, 1}, colors(7, -1);
    vector<vector<vector<bool>>> visited(m, vector<vector<bool>>(n, vector<bool>(24, false)));
    unordered_set<vector<int>, Hash> seen;
    vector<vector<vector<array<int, 3>>>> blocked(30, vector<vector<array<int, 3>>>(7));
    blocked[board[0][0]][1].push_back({0, 0, 0});
    auto dfs = [&](auto &&self, int color1, int face = 1) -> void {
        colors[face] = color1;
        queue<array<int, 3>> q;
        vector<array<int, 3>> undo;
        auto enqueue = [&](int r, int c, int s) {
            visited[r][c][s] = true;
            q.push({r, c, s});
            undo.push_back({r, c, s});
        };

        if (seen.emplace(colors).second) {
            for (auto [r, c, s] : blocked[color1][face])
                if (!visited[r][c][s]) enqueue(r, c, s);

            while (!q.empty()) {
                auto [r, c, s] = q.front();
                q.pop();

                if (r == m - 1 && c == n - 1) {
                    cout << "YES";
                    exit(0);
                }

                for (int dir = 0; dir < 4; dir++) {
                    int row = r + dr[dir], col = c + dc[dir], state = next[s][dir];
                    if (0 <= row && row < m && 0 <= col && col < n && !visited[row][col][state]) {
                        int color2 = board[row][col], f = dice[state][0];
                        if (!~colors[f]) {
                            blocked[color2][f].push_back({row, col, state});
                            undo.push_back({row, col, state});
                        } else if (colors[f] == color2) enqueue(row, col, state);
                    }
                }
            }

            for (int f = 1; f <= 6; f++)
                if (!~colors[f])
                    for (int color2 = 0; color2 < 30; color2++)
                        if (!blocked[color2][f].empty()) self(self, color2, f);
        }

        for (auto [r, c, o] : undo)
            if (visited[r][c][o]) visited[r][c][o] = false;
            else blocked[board[r][c]][dice[o][0]].pop_back();
        colors[face] = -1;
    };
    dfs(dfs, board[0][0]);
    cout << "NO";
}