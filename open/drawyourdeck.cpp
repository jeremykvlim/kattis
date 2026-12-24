#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(k + 1);
    for (int &ai : a) cin >> ai;
    a.resize(4, 0);

    if (a[2] + 2 * a[3] < a[0]) {
        cout << fixed << setprecision(6) << (a[2] + 2 * a[3] - a[0] == -1 ? 1. / n : 0);
        exit(0);
    }

    int m = a[0] + a[2] + a[3];
    vector<double> lg_sum(m + 1);
    for (int i = 1; i <= m; i++) lg_sum[i] = lg_sum[i - 1] + log(i);

    auto base = lg_sum[a[0]] + lg_sum[a[2]] + lg_sum[a[3]] - lg_sum[m], p = 0.;
    for (int y = 0; y <= a[3]; y++)
        for (int x = 0; x <= a[2] && x + 2 * y + 1 <= a[0]; x++) {
            int z = x + 2 * y + 1, t = x + y + z;
            p += exp(base + lg_sum[t - 1] - lg_sum[x] - lg_sum[y] - lg_sum[z] + lg_sum[m - t] - lg_sum[a[2] - x] - lg_sum[a[3] - y] - lg_sum[a[0] - z]);
        }
    cout << 1 - p;
}
