#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c;
    cin >> n >> c;

    vector<int> a(n);
    vector<vector<int>> indices(c + 1);
    for (int i = 0; i < n; i++) {
        cin >> a[i];

        indices[a[i]].emplace_back(i);
    }

    int m;
    cin >> m;

    mt19937 rng(random_device{}());
    vector<int> seen(c + 1, -1);
    while (m--) {
        int l, r;
        cin >> l >> r;

        int x = 0;
        uniform_int_distribution<int> dist(l - 1, r - 1);
        for (int _ = 0; _ < 20; _++) {
            int ai = a[dist(rng)];
            if (seen[ai] != m) {
                seen[ai] = m;
                if (lower_bound(indices[ai].begin(), indices[ai].end(), r) - lower_bound(indices[ai].begin(), indices[ai].end(), l - 1) > (r - l + 1) / 2) {
                    x = ai;
                    break;
                }
            }
        }

        if (x) cout << "yes " << x << "\n";
        else cout << "no\n";
    }
}