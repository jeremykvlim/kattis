#include <bits/stdc++.h>
using namespace std;

template <typename T>
array<T, 3> extended_gcd(const T &a, const T &b) {
    if (b == (T) 0) return {a, (T) 1, (T) 0};

    T q = a / b, r = a - q * b;
    auto [g, s, t] = extended_gcd(b, r);
    return {g, t, s - t * q};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x0, y0;
    cin >> n >> x0 >> y0;

    long long a = 0, b = 0, c = 0;
    while (--n) {
        long long x, y;
        cin >> x >> y;
        x -= x0;
        y -= y0;

        if (!x) {
            c = gcd(c, y);
            continue;
        }

        auto [g, s, t] = extended_gcd(a, abs(x));
        if (x < 0) t = -t;

        c = gcd(c, (a * y - b * x) / g);
        b = s * b + t * y;
        a = g;
        if (c) {
            b %= c;
            if (b > c / 2) b -= c;
            if (b < -c / 2) b += c;
        }
    }
    cout << (a && c ? a * c : -1);
}