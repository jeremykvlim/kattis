#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    mt19937 rng(random_device{}());
    while (T--) {
        int n;
        cin >> n;

        vector<int> order(n), a(n);
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        for (int i = 0; i < n; i++) a[order[i]] = order[(i + 1) % n];

        auto query = [&]() {
            cout << "? ";
            for (int ai : a) cout << ai + 1 << " ";
            cout << "\n" << flush;

            string s;
            cin >> s;

            return s;
        };
        auto s = query();

        auto z = find_if(order.begin(), order.end(), [&](int i) { return s[i] == '0'; });
        if (z == order.end()) {
            cout << "! 1" << "\n" << flush;
            continue;
        }

        rotate(order.begin(), z + 1, order.end());
        vector<pair<int, int>> runs;
        for (int l = 0, r; l < n; l = r) {
            for (r = l + 1; r < n && s[order[r - 1]] == '1'; r++);
            runs.emplace_back(l, r - l);
        }
        stable_sort(runs.begin(), runs.end(), [&](auto &p1, auto &p2) { return p1.second > p2.second; });

        int x = order[runs[0].first], k = min(4, (int) runs.size() - 1);
        fill(a.begin(), a.end(), x);
        for (auto [l, len] : runs)
            for (int i = 1, j = rng() % k; i <= min(len - 1, k); i++, j++) a[order[i + l]] = order[runs[j % k + 1].first];
        s = query();

        vector<int> score(n);
        int votes = 0;
        for (auto [l, len] : runs) {
            int v = order[l];
            if (s[v] == '1') {
                votes += len;
                continue;
            }

            score[v] += len;
            for (int i = 1; i <= min(len - 1, k); i++) {
                int u = order[i + l];
                if (s[u] == '1' && a[u] != v) score[a[u]] += len;
            }
        }

        if (2 * votes > n) {
            cout << "! " << x + 1 << "\n" << flush;
            continue;
        }

        x = -1;
        for (auto [l, len] : runs) {
            int v = order[l];
            if (s[v] == '0' && (!~x || score[x] < score[v])) x = v;
        }

        if (~x) {
            fill(a.begin(), a.end(), x);
            s = query();
            if (2 * count(s.begin(), s.end(), '1') <= n) x = -1;
        }
        cout << "! " << (!~x ? x : x + 1) << "\n" << flush;
    }
}