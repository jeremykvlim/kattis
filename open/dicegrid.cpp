#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    int k;
    cin >> n >> m >> k;

    vector<array<long long, 2>> forbidden(k);
    for (auto &[r, c] : forbidden) {
        cin >> r >> c;
        r--;
        c--;
    }
    sort(forbidden.begin(), forbidden.end());
    forbidden.push_back({n, m});

    vector<array<int, 3>> states{{6, 2, 4}};
    vector<vector<int>> masks(4, vector<int>(24));
    for (int i = 0; i < 24; i++) {
        auto [top, front, right] = states[i];
        auto mask = [&](const array<int, 3> &s) {
            int i = find(states.begin(), states.end(), s) - states.begin();
            if (i == states.size()) states.emplace_back(s);
            return 1 << i;
        };

        masks[0][i] = mask({7 - front, top, right});
        masks[1][i] = mask({top, 7 - right, front});
        masks[2][i] = mask({front, 7 - top, right});
        masks[3][i] = mask({top, right, 7 - front});
    }

    vector<pair<long long, int>> dp, temp;
    for (auto row = 0LL, l = 0LL; row < n; row++) {
        dp.emplace_back(m, 0);
        temp.clear();

        int m1 = 0, m2 = 0;
        if (!row) temp.emplace_back(0, m1 = 1);
        for (auto cl = 0LL; auto [cr, m3] : dp) {
            while (cl < cr) {
                auto c = cl;
                cl = forbidden[l][0] == row ? min(cr, forbidden[l][1]) : cr;
                for (int _ = 0; _ < 4 && c < cl; _++, c++) {
                    int m4 = m1;
                    for (int m5 = m2; m5; m5 &= m5 - 1) m1 |= masks[c & 3][countr_zero((unsigned) m5)];
                    if (m1 != m4) temp.emplace_back(c, m1);
                }

                if (cl < cr) {
                    if (m1) temp.emplace_back(cl, m1 = 0);
                    l++;
                    cl++;
                }
            }
            m2 = m3;
        }
        dp = temp;
        if (dp.empty()) break;

        for (int r = l + 1; forbidden[l][0] < n - 1; l = r++) {
            auto dr = forbidden[l][0] - row, dc = forbidden[l][1] - dp.front().first;
            if (dr < 2 || dc < 3 + (dr == 2)) break;

            for (; forbidden[l][0] == forbidden[r][0]; r++);
            if (forbidden[l][0] + 1 == forbidden[r][0]) break;
        }

        auto dr = forbidden[l][0] - row;
        if (dr > 8) row += (dr - 5) / 4 * 4;
    }

    int sum = 0;
    for (int mask = dp.empty() ? 0 : dp.back().second; mask; mask &= mask - 1) {
        auto [top, front, right] = states[countr_zero((unsigned) mask)];
        for (int _ = 0; _ < (m - 1) % 4; _++) top = 7 - exchange(right, top);
        sum = max(sum, top + front + right);
    }

    if (sum) cout << (7 * (n + m - 2) + sum) / 2;
    else cout << "impossible";
}
