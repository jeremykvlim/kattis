#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int B, s;
    cin >> B >> s;

    vector<int> ops, ids(14, -1);
    int v = 0;
    string t;
    while (cin >> t)
        if (t[0] == 'E') ops.emplace_back(0);
        else if (t[0] == 'R') ops.emplace_back(-stoi(t.substr(1)));
        else {
            int i = stoi(t.substr(1));
            if (!~ids[i]) ids[i] = v++;
            ops.emplace_back(ids[i] + 1);
        }

    vector<int> indices(v);
    iota(indices.begin(), indices.end(), 0);

    int pos = 0;
    vector<vector<long long>> count(v, vector<long long>(v, 0));
    auto dfs1 = [&](auto &&self, long long reps = 1) -> pair<int, int> {
        int first = -1, last = -1;
        while (pos < ops.size()) {
            int x = ops[pos++];
            if (!x) break;

            int l, r;
            if (x > 0) l = r = indices[x - 1];
            else {
                tie(l, r) = self(self, reps * -x);
                if (~l) count[r][l] += reps * (-x - 1);
            }

            if (!~l) continue;
            if (!~first) first = l;
            if (~last) count[last][l] += reps;
            last = r;
        }
        return {first, last};
    };
    dfs1(dfs1);

    auto base = 1LL;
    for (auto &row : count) base += accumulate(row.begin(), row.end(), 0LL);
    if (v <= s) {
        cout << base;
        exit(0);
    }

    int k = v - s;
    if (k <= s) {
        cout << base + 1 << "\n";
        exit(0);
    }

    vector<int> zero(v, 0);
    fill(zero.end() - s, zero.end(), 1);

    auto c = LLONG_MAX;
    vector<long long> pref(k);
    vector<vector<int>> banks(B - 1);
    do {
        pos = 0;
        for (int i = 0, j = 0; i < v; i++) indices[i] = zero[i] ? -1 : j++;
        for (auto &row : count) fill(row.begin(), row.end(), 0LL);
        dfs1(dfs1);

        for (int i = 0; i < k; i++) {
            pref[i] = 0;
            for (int j = 0; j < i; j++) {
                count[i][j] += count[j][i];
                pref[i] += count[i][j];
            }
        }

        auto dfs2 = [&](auto &&self, int i = 0, int used = 0, long long cost = 1) -> void {
            if (c <= cost) return;
            if (i == k) {
                c = cost;
                return;
            }

            for (int b = 0; b <= used && b < B - 1; b++)
                if (banks[b].size() != s) {
                    auto sum = cost + pref[i];
                    for (int j : banks[b]) sum -= count[i][j];
                    banks[b].emplace_back(i);
                    self(self, i + 1, used + (b == used), sum);
                    banks[b].pop_back();
                }
        };
        dfs2(dfs2);
    } while (next_permutation(zero.begin(), zero.end()));
    cout << base + c;
}