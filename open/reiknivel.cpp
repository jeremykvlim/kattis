#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, x;
    cin >> a >> x;

    if (!x) {
        cout << 0;
        exit(0);
    }

    int g = 0, z = 0, cost = 0, sub = 0;
    vector<tuple<char, int, int>> ops;
    bool mul = false, div = false;
    while (a--) {
        char op;
        int y, c;
        cin >> op >> y >> c;

        if (!y || (y == 1 && (op == '*' || op == '/'))) continue;
        if (op == '*') mul = true;
        else if (op == '/') div = true;
        else {
            g = gcd(g, y);
            if (op == '+' && (!z || c * z < cost * y)) tie(z, cost) = tie(y, c);
            else if (op == '-') {
                if (!c) sub = y;
                op = '+';
                y = -y;
            }
        }
        ops.emplace_back(op, y, c);
    }

    if (!z || (!div && x % g)) {
        cout << "Engin leid!";
        exit(0);
    }

    int n = 1e8;
    auto apply = [&](int v, char op, int y) {
        if (op == '+') return v + y;
        if (op == '*') return v * y;
        return v / y;
    };

    auto apply_rev = [&](int l, int r, char op, int y) -> pair<int, int> {
        if (op == '+') {
            l -= y;
            r -= y;
        } else if (op == '*') {
            l = (l + y - 1) / y;
            r /= y;
        } else {
            l *= y;
            r = r * y + y - 1;
        }
        return {max(0, l), min(n - 1, r)};
    };

    int dir = mul && cost ? -1 : 1;
    if (dir == -1) {
        z = sub;
        cost = 0;
    }

    if (z) {
        vector<int> dp(z, INT_MAX);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.emplace(0, 0);
        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();

            int rem = v % z;
            if (dp[rem] <= dir * v) continue;

            dp[rem] = dir * v;
            if (x % z == rem && (dir == 1 ? v <= x : v >= x)) {
                cout << (d + (long long) x * cost) / z;
                exit(0);
            }

            for (auto [op, y, c] : ops) {
                int t = v;
                auto [l, r] = apply_rev(0, n - 1, op, y);

                if (dir == 1 && l > v) t += (l - v + z - 1) / z * z;
                if (dir == -1 && v > r) t -= (v - r + z - 1) / z * z;

                for (int _ = 0; _ < (op == '/' ? y : 1) && l <= t && t <= r; _++, t += dir * z) {
                    int u = apply(t, op, y);
                    if (dp[u % z] > dir * u) pq.emplace(d + z * c - (long long) (u - t) * cost, u);
                }
            }
        }
        cout << "Engin leid!";
        exit(0);
    }

    int d = INT_MAX;
    vector<array<char, 2>> state(n, {0, 0});
    state[0][0] = state[x][1] = 1;
    vector<array<queue<int>, 2>> buckets(4);
    buckets[0][0].emplace(0);
    buckets[0][1].emplace(x);
    array<int, 2> active{1, 1}, dist{0, 0};
    while (active[0] && active[1] && dist[0] + dist[1] < d) {
        dir = active[0] > active[1];
        for (; buckets[dist[dir] % 4][dir].empty(); dist[dir]++);

        int bv = dist[dir] % 4, v = buckets[bv][dir].front();
        buckets[bv][dir].pop();
        active[dir]--;

        if (state[v][dir] != bv + 1) continue;
        state[v][dir] = 5;

        auto relax = [&](int u, int c) {
            if (!(0 <= u && u < n) || d <= dist[dir] + c || state[u][dir] == 5 || (state[u][dir] && (state[u][dir] + 3 - bv) % 4 <= c)) return;

            int bu = (bv + c) % 4;
            state[u][dir] = bu + 1;
            buckets[bu][dir].emplace(u);
            active[dir]++;

            if (state[u][1 - dir] && state[u][1 - dir] != 5) d = min(d, dist[dir] + c + dist[1 - dir] + (state[u][1 - dir] + 3 - dist[1 - dir] % 4) % 4);
        };

        for (auto [op, y, c] : ops)
            if (!dir) relax(apply(v, op, y), c);
            else {
                auto [l, r] = apply_rev(v, v, op, y);
                for (int u = l; u <= r; u++) relax(u, c);
            }
    }

    if (d == INT_MAX) cout << "Engin leid!";
    else cout << d;
}
