#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U, typename V>
T mul(U x, V y, T mod) {
    return (unsigned __int128) x * y % mod;
}

template <typename T, typename U>
T pow(T base, U exponent, T mod) {
    if (!exponent) return 1 % mod;

    T value = base % mod;
    for (int i = bit_width((make_unsigned_t<U>) exponent) - 2; i >= 0; i--) {
        value = mul(value, value, mod);
        if ((exponent >> i) & 1) value = mul(value, base, mod);
    }
    return value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long b, d;
    cin >> b >> d;

    if (!(b % d)) {
        cout << "no";
        exit(0);
    }

    if (d == 2) {
        cout << "yes";
        exit(0);
    }

    auto order = d - 1;
    while (!(order & 1) && pow(b % d, order >> 1, d) == 1) order >>= 1;

    cout << (!(order & 1) ? "yes" : "no");
}
