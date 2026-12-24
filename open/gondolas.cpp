#include <bits/stdc++.h>
using namespace std;

template <typename T>
vector<pair<T, int>> smawk(int n, int m, auto &&get, auto &&cmp) {
    int lg = __lg(n);
    vector<pair<T, int>> dp(n);
    static vector<int> cols, offset;
    if (cols.size() < n) cols.resize(n);
    if (offset.size() < lg + 1) offset.resize(lg + 1);
    offset[0] = 0;
    for (int b = 0; b < lg; b++) {
        int size = 0;
        auto push = [&](int col, int limit = 0) {
            int temp = size;
            for (; size > limit; size--) {
                int row = (size << (b + 1)) - 1;
                pair<T, int> p{get(row, col), col};
                if (!cmp(dp[row], p)) break;
                dp[row] = p;
            }
            if (size == n >> (b + 1)) return;

            if (size == temp) {
                int row = ((size + 1) << (b + 1)) - 1;
                dp[row] = {get(row, col), col};
            }
            cols[offset[b] + size++] = col;
        };

        if (!b)
            for (int col = 0; col < m; col++) push(col);
        else
            for (int i = offset[b - 1]; i < offset[b]; i++) push(cols[i], (i - offset[b - 1]) >> 1);
        offset[b + 1] = offset[b] + size;
    }

    for (int b = lg; b; b--)
        for (int row = (1 << b) - 1, i = offset[b - 1]; row < n; row += 2 << b) {
            int stop = row + (1 << b) < n ? dp[row + (1 << b)].second : -1, col = cols[i];
            dp[row] = {get(row, col), col};
            if (col == stop) continue;
            for (i++; i < offset[b]; i++) {
                col = cols[i];
                pair<T, int> p{get(row, col), col};
                if (cmp(dp[row], p)) dp[row] = p;
                if (col == stop) break;
            }
        }

    for (int row = 0, col = 0; row < n; row += 2) {
        int stop = row + 1 < n ? dp[row + 1].second : -1;
        dp[row] = {get(row, col), col};
        if (col == stop) continue;
        for (col++; col < m; col++) {
            pair<T, int> p{get(row, col), col};
            if (cmp(dp[row], p)) dp[row] = p;
            if (col == stop) break;
        }
    }
    return dp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t, g;
    cin >> n >> t >> g;
    t <<= 1;

    vector<int> x(n);
    for (int &xi : x) {
        cin >> xi;

        xi %= t;
    }
    sort(x.begin(), x.end());

    auto deduped = x;
    deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());
    if (deduped.size() <= g) {
        cout << 0;
        exit(0);
    }

    x.resize(3 * n);
    for (int i = n; i < 3 * n; i++) x[i] = x[i - n] + t;

    vector<int> pref(3 * n + 1, 0);
    for (int i = 0; i < 3 * n; i++) pref[i + 1] = pref[i] + x[i];

    auto cost = [&](int l, int r) {
        return (long long) (r - l) * x[r - 1] - (pref[r] - pref[l]);
    };

    vector<long long> dp(3 * n + 1), temp(3 * n + 1);
    vector<vector<int>> split(g + 1, vector<int>(3 * n + 1));
    auto sum = [&](int s, const vector<int> &left, const vector<int> &right) -> pair<long long, vector<int>> {
        dp[s] = 0;
        for (int i = 1, cl = s, cr = s; i <= g; i++) {
            int rl = i < g ? max(left[i], i + s) : n + s, rr = i < g ? min(right[i], n + s + i - g) : n + s;
            auto get = [&](int row, int col) {
                if (cl + col >= rl + row) return LLONG_MAX;
                return dp[cl + col] + cost(cl + col, rl + row);
            };

            auto cmp = [&](const auto &p1, const auto &p2) {
                return p1.first > p2.first;
            };

            auto rows = smawk<long long>(rr - rl + 1, cr - cl + 1, get, cmp);
            for (int v = rl; v <= rr; v++) {
                temp[v] = min(rows[v - rl].first, LLONG_MAX / 4);
                split[i][v] = cl + rows[v - rl].second;
            }
            for (int v = rl; v <= rr; v++) dp[v] = temp[v];
            cl = rl;
            cr = rr;
        }

        vector<int> borders(g + 1);
        borders[g] = s + n;
        for (int i = g; i; i--) borders[i - 1] = split[i][borders[i]];
        return {dp[s + n], borders};
    };

    vector<int> left(g + 1, 0), right(g + 1, 3 * n);
    auto [wait, borders] = sum(0, left, right);

    int j = 0;
    for (int i = 1; i < g; i++)
        if (borders[i + 1] - borders[i] < borders[j + 1] - borders[j]) j = i;

    for (int i = 0; i <= g; i++) {
        left[i] = borders[(i + j) % g] + (i + j) / g * n;
        right[i] = borders[(i + j + 1) % g] + (i + j + 1) / g * n;
    }

    auto dnc = [&](auto &&self, int l, int r, const vector<int> &left, const vector<int> &right) -> void {
        if (l + 1 == r) return;

        int m = l + (r - l) / 2;
        auto [w, mid] = sum(m, left, right);
        wait = min(wait, w);
        self(self, l, m, left, mid);
        self(self, m, r, mid, right);
    };
    dnc(dnc, left[0] - 1, right[0] + 1, left, right);
    cout << wait;
}