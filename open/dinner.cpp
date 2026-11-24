#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c;
    cin >> n >> c;

    vector<vector<pair<int, int>>> adj_list(60);
    while (c--) {
        int a, b, y;
        cin >> a >> b >> y;

        adj_list[y - 1948].emplace_back(a - 1, b - 1);
    }

    vector<int> degree(n, 0);
    for (int y = 1949; y <= 2008; y++) {
        for (auto [a, b] : adj_list[y - 1949]) {
            degree[a]++;
            degree[b]++;
        }

        vector<int> count(n, 0);
        for (int d : degree) count[d]++;

        vector<int> d;
        for (int i = n - 1; ~i; i--)
            while (count[i]--) d.emplace_back(i);

        int i = n - 1, total = accumulate(d.begin(), d.end(), 0), sum = total;
        for (; d[i] < i; i--) sum -= d[i];
        if (2 * sum != i * (i + 1) + total) continue;
        if (((n - 1) / 3 <= i && i < 2 * n / 3) || (i == 2 * n / 3 && d[i] == i)) {
            cout << y;
            exit(0);
        }
    }
    cout << "Impossible";
}