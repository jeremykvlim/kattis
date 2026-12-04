#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int w;
    cin >> w;

    if (!w) {
        cout << 3;
        exit(0);
    }

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &ai : a) cin >> ai;

    vector<int> next(n);
    for (int i = 0; i < n; i++) next[a[i]] = i;
    for (int i = n - 1; ~i; i--) {
        a[next[i]] = a[i];
        next[a[i]] = next[i];
    }

    vector<int> b(n, 0);
    if (w == 1)
        for (int i = 0; i < n; i++) {
            cin >> b[i];
            cout << (b[i] ^ (a[i] < i ? b[a[i]] : 0)) << "\n" << flush;
        }
    else if (w == 2)
        for (int i = n - 1; ~i; i--) {
            int x;
            cin >> x;

            int y = x ^ b[i];
            if (i > next[i]) {
                y ^= b[next[i]];
                b[next[i]] ^= x;
            }
            cout << y << "\n" << flush;
        }
    else
        for (int i = 0; i < n; i++) {
            cin >> b[i];
            if (i > next[i]) b[i] ^= b[next[i]];
            cout << b[i] << "\n" << flush;
        }
}