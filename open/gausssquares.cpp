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

template <typename T>
T tonelli_shanks(T n, T p) {
    if (p == 2) return n;
    if (p % 4 == 3) return pow(n, p / 4 + 1, p);

    T q = p - 1;
    int s = 0;
    for (; !(q & 1); q >>= 1, s++);

    auto legendre = [&](T a, T p) -> int {
        if (!a) return 0;
        return pow(a, (p - 1) / 2, p) != p - 1 ? 1 : -1;
    };

    T z = 2;
    while (legendre(z, p) != -1) z++;

    int m = s;
    T c = pow(z, q, p), t = pow(n, q, p), r = pow(n, (q + 1) / 2, p);
    while (t != 1) {
        T temp = t;

        int i = 0;
        for (; temp != 1 && i < m; i++) temp = mul(temp, temp, p);

        T b = c;
        for (int j = 0; j < m - i - 1; j++) b = mul(b, b, p);
        m = i;
        c = mul(b, b, p);
        t = mul(t, c, p);
        r = mul(r, b, p);
    }
    return r;
}

template <typename T>
pair<T, T> cornacchia(T d, T m) {
    T r0 = m, r1 = tonelli_shanks(m - d % m, m);
    for (; r1 > sqrt(m); r0 = exchange(r1, r0 % r1));

    T x = r1;
    if (!d) return {x, 0};

    T y = sqrt((m - d * x * x) / d);
    return {x, y};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long p;
    cin >> p;

    auto [x, y] = cornacchia(1LL, p);
    cout << x << " " << y;
}
