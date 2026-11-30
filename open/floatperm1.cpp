#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<double> a(n);
    auto query = [&]() {
        cout << "? ";
        for (auto ai : a) cout << fixed << setprecision(17) << ai << " ";
        cout << "\n" << flush;

        string s;
        cin >> s;

        return stod(s);
    };

    double l = 1. - 1. / bit_ceil((unsigned) n), r = 1ULL << numeric_limits<double>::digits;
    vector<int> p(n, -1);
    for (int i = 0; i < n - 1; i++) {
        fill(a.begin(), a.end(), l);
        a[i] = r;

        int j = query() - r;
        if (p[j] != -1) j++;
        p[j] = i;
    }
    *find(p.begin(), p.end(), -1) = n - 1;

    for (int j = 2; j < n - 1; j += 2) {
        fill(a.begin(), a.end(), 1);
        a[p[0]] = 1e20;
        a[p[j]] = -1e20;
        if (n - 1 - (int) query() != j) swap(p[j], p[j + 1]);
    }

    fill(a.begin(), a.end(), 0.);
    a[p[0]] = numeric_limits<double>::quiet_NaN();
    a[p[1]] = -numeric_limits<double>::quiet_NaN();
    if (signbit(query())) swap(p[0], p[1]);

    cout << "! ";
    for (int pi : p) cout << pi << " ";
}
