#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int R, w, h;
        cin >> R >> w >> h;
        if (h > w) swap(h, w);

        long long m = sqrtl(2LL * R * R) / w, panels = 0;
        auto valid = [&](auto m) {
            if (2 * R < m * w) return false;
            auto p = m * (long long) (sqrtl(4LL * R * R - m * m * w * w) / h);
            if (panels > p + m - 2) return false;
            panels = max(panels, p);
            return true;
        };
        for (auto l = m; valid(l); l--);
        for (auto r = m + 1; valid(r); r++);
        cout << panels << "\n";
    }
}