#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    int t = 0;
    vector<int> exposed;
    for (int _ = 0; _ < n; _++) {
        int ti;
        cin >> ti;

        t = max(t, ti);
        if (ti <= x) exposed.emplace_back(x - ti + 1);
    }

    if (exposed.size() <= 2) {
        cout << t;
        exit(0);
    }

    if (exposed.size() <= 4) {
        cout << max(t, x + 1);
        exit(0);
    }

    sort(exposed.begin(), exposed.end());
    for (int _ = 0; _ < 4; _++) exposed.pop_back();

    n -= 4;
    int sum = accumulate(exposed.begin(), exposed.end(), 0), half = sum / 2, i = 0, pref = 0;
    for (; i < n && pref + exposed[i] <= half; i++) pref += exposed[i];

    if (pref == half) {
        cout << max(t, x + 1 + sum - half);
        exit(0);
    }

    int w = exposed.back();
    vector<int> dp(2 * w + 1, -1), temp(w + 1, 0);
    dp[pref - half + w] = i;
    for (; i < n; i++) {
        for (int j = w - 1; j >= 0; j--) dp[j + exposed[i]] = max(dp[j + exposed[i]], dp[j]);

        for (int j = 2 * w; j > w; j--) {
            for (int k = dp[j] - 1; k >= temp[j - w]; k--) dp[j - exposed[k]] = max(dp[j - exposed[k]], k);
            temp[j - w] = max(0, dp[j]);
        }
        if (dp[w] >= 0) break;
    }

    for (int j = w; ~j; j--)
        if (~dp[j]) {
            cout << max(t, x + 1 + sum - half - j + w);
            exit(0);
        }
}
