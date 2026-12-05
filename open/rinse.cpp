#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    while (cin >> k && k) {
        double vb, vw, vr, vc;
        cin >> vb >> vw >> vr >> vc;

        double first = 0, rest = 0;
        if (vw + vb > vr) {
            if (k == 1) first = min(vb, vc - vw);
            else {
                first = clamp((vb + vw + (k - 1) * vr) / k - vw, 0., vc - vw);
                rest = min((vb - first) / (k - 1), vc - vr);
            }
        }

        cout << fixed << setprecision(8) << k << " " << first;
        while (--k) cout << " " << rest;
        cout << "\n";
    }
}
