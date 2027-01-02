#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, b;
    cin >> n >> b;

    vector<pair<double, double>> troops(n);
    for (auto &[x, y] : troops) {
        int c;
        double h, p;
        cin >> c >> h >> p;

        x = h / c;
        y = p / c;
    }

    double l = -50, r = 50, m, efficacy;
    while (l + 1e-9 < r) {
        m = l + (r - l) / 2;

        auto e = exp(m), slope = 0.;
        efficacy = 0;
        for (auto [x, y] : troops)
            if (efficacy < x * e + y / e) {
                efficacy = x * e + y / e;
                slope = x * e - y / e;
            }

        if (slope > 0) r = m;
        else l = m;
    }

    efficacy *= b / 2.;
    cout << fixed << setprecision(4) << efficacy * efficacy;
}