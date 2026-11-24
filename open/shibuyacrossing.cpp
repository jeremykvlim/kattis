#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj_list(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        
        adj_list[a - 1].emplace_back(b - 1);
    }

    vector<int> dp(n, 1);
    for (int v = 0; v < n; v++)
        for (int u : adj_list[v]) dp[u] = max(dp[u], dp[v] + 1);
    cout << *max_element(dp.begin(), dp.end());
}