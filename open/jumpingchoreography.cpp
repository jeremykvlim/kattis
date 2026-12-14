#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t;
    cin >> n >> t;

    int a_max = t;
    vector<int> p(n);
    for (int &pi : p) {
        cin >> pi;

        a_max = max(a_max, pi);
    }

    int C;
    cin >> C;

    int ops = 0;
    vector<pair<char, int>> queries(C);
    for (auto &[c, a] : queries) {
        cin >> c >> a;

        a_max = max(a_max, a);
        ops += c != 't';
    }

    vector<int> lazy(a_max + 3, 0), min_jumps(a_max + 1, 0), total_jumps(a_max + 1, 0);
    auto update = [&](int p, int sign) {
        lazy[0] += sign * min_jumps[p];
        lazy[1] += sign * min_jumps[abs(p - 1)];

        int i = 0, l = p, r = p + 2, w = 3 * sign;
        for (; l >= 2 && r <= a_max; i++, l -= i, r += i, w = 4 * sign - w) {
            lazy[l] -= w;
            lazy[r] += w;
        }
        for (; l >= 2; i++, l -= i, w = 4 * sign - w) lazy[l] -= w;
        for (; r <= a_max; i++, r += i, w = 4 * sign - w) lazy[r] += w;
    };

    auto rebuild = [&]() {
        int i = 0, even = 0, odd = 0;
        for (; i + 1 <= a_max; i += 2) {
            even += lazy[i];
            odd += lazy[i + 1];
            total_jumps[i] += even;
            total_jumps[i + 1] += odd;
            lazy[i] = lazy[i + 1] = 0;
        }

        if (i <= a_max) {
            total_jumps[i] += even + lazy[i];
            lazy[i] = 0;
        }
    };

    min_jumps[1] = 1;
    for (int d = 2, i = 0; d <= a_max; d += ++i) min_jumps[d] = (i & 1) ? 1 : 3;
    for (int d = 2; d <= a_max; d++) min_jumps[d] += min_jumps[d - 2];
    for (int pi : p) update(pi, 1);
    rebuild();

    int size = ceil(sqrt(ops + 1)), sa = 0, sr = 0;
    vector<int> block_add(size), block_remove(size);
    for (auto [c, a] : queries) {
        if (c == 't') t = a;
        else if (c == '+') block_add[sa++] = a;
        else block_remove[sr++] = a;

        if (sa == size || sr == size) {
            for (int i = 0; i < sa; i++) update(block_add[i], 1);
            for (int i = 0; i < sr; i++) update(block_remove[i], -1);
            sa = sr = 0;
            rebuild();
        }

        int jumps = total_jumps[t];
        for (int i = 0; i < sa; i++) jumps += min_jumps[abs(block_add[i] - t)];
        for (int i = 0; i < sr; i++) jumps -= min_jumps[abs(block_remove[i] - t)];
        cout << jumps << "\n";
    }
}
