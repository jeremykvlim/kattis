#include <bits/stdc++.h>
using namespace std;

bool isprime(unsigned __int128 n) {
    if (n < 2) return false;
    if (n == 2 || n == 5 || n == 11) return true;
    if (n % 6 % 4 != 1) return (n | 1) == 3;

    auto inv = n, one = -n % n;
    while (n * inv != 1) inv *= 2 - n * inv;

    auto add = [&](auto x, auto y) {
        return x >= n - y ? x - (n - y) : x + y;
    };

    auto sub = [&](auto x, auto y) {
        return x >= y ? x - y : n - (y - x);
    };

    auto mul = [&](auto x, auto y) -> unsigned __int128 {
        auto product = [](auto a, auto b) -> pair<unsigned __int128, unsigned __int128> {
            unsigned long long al = a, ar = a >> 64, bl = b, br = b >> 64;
            auto p = (unsigned __int128) al * bl, q = (unsigned __int128) ar * bl + (p >> 64), r = (unsigned __int128) al * br + (unsigned long long) q;
            return {(r << 64) | (unsigned long long) p, (unsigned __int128) ar * br + (q >> 64) + (r >> 64)};
        };

        auto [zl, zr] = product(x, y);
        auto c = product(zl * inv, n).second;
        return zr >= c ? zr - c : n - (c - zr);
    };

    auto pow = [&](auto base, auto exponent) {
        if (!exponent) return one;

        auto value = base;
        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };

    auto two = add(one, one), three = add(two, one);
    auto miller_rabin = [&](auto a) {
        int s = countr_zero(n - 1);
        auto x = pow(a, (n - 1) >> s);
        if (x == one || x == n - one) return true;

        while (--s) {
            x = mul(x, x);
            if (x == n - one) return true;
        }
        return false;
    };
    if (!miller_rabin(two) || !miller_rabin(three)) return false;

    auto P = three;
    for (auto p = (unsigned __int128) 3;; p++, P = add(P, one)) {
        auto D = p * p - 4;
        auto jacobi_symbol = [&](auto n) {
            int j = 1;
            auto a = D;
            while (a) {
                int s = countr_zero(a);
                a >>= s;
                if ((s & 1) && (((n >> 1) ^ (n >> 2)) & 1)) j = -j;
                if ((a & 3) == 3 && (n & 3) == 3) j = -j;

                swap(a, n);
                a %= n;
            }
            return n == 1 ? j : 0;
        };
        int j = jacobi_symbol(n);
        if (j == -1) break;
        if (!j && D % n) return false;
    }

    int s = countr_zero(n + 1);
    auto k = (n + 1) >> s, V_k = P, V_kp1 = sub(mul(P, P), two);
    for (int i = bit_width(k) - 2; i >= 0; i--) {
        auto V_2kp1 = sub(mul(V_k, V_kp1), P);

        if ((k >> i) & 1) {
            V_k = V_2kp1;
            V_kp1 = sub(mul(V_kp1, V_kp1), two);
        } else {
            V_kp1 = V_2kp1;
            V_k = sub(mul(V_k, V_k), two);
        }
    }
    if ((V_k == two && V_kp1 == P) || (V_k == sub(0, two) && V_kp1 == sub(0, P))) return true;

    while (--s) {
        if (!V_k) return true;
        V_k = sub(mul(V_k, V_k), two);
    }
    return false;
}

unsigned __int128 pollard_brent(unsigned __int128 n) {
    if (!(n & 1)) return 2;

    auto inv = n, one = -n % n;
    while (n * inv != 1) inv *= 2 - n * inv;

    auto add = [&](auto x, auto y) {
        return x >= n - y ? x - (n - y) : x + y;
    };

    auto mul = [&](auto x, auto y) -> unsigned __int128 {
        auto product = [](auto a, auto b) -> pair<unsigned __int128, unsigned __int128> {
            unsigned long long al = a, ar = a >> 64, bl = b, br = b >> 64;
            auto p = (unsigned __int128) al * bl, q = (unsigned __int128) ar * bl + (p >> 64), r = (unsigned __int128) al * br + (unsigned long long) q;
            return {(r << 64) | (unsigned long long) p, (unsigned __int128) ar * br + (q >> 64) + (r >> 64)};
        };

        auto [zl, zr] = product(x, y);
        auto c = product(zl * inv, n).second;
        return zr >= c ? zr - c : n - (c - zr);
    };

    static mt19937_64 rng(random_device{}());
    for (;;) {
        auto x = add(one, one), y = x, z = one, xs = x, d = (unsigned __int128) 1, c = rng() % (n - 1) + 1;

        auto f = [&](auto x) {
            return add(mul(x, x), c);
        };

        for (int i = 1; d == 1; i <<= 1) {
            y = x;
            for (int _ = 0; _ < i - 1; _++) x = f(x);
            for (int j = 0; j < i && d == 1; j += 300) {
                xs = x;
                for (int k = 0; k < min(300, i - j); k++) {
                    x = f(x);
                    z = mul(z, max(x, y) - min(x, y));
                }
                d = gcd(z, n);
            }
        }

        if (d == n) d = 1;
        while (d == 1) {
            xs = f(xs);
            d = gcd(max(xs, y) - min(xs, y), n);
        }
        if (d != n) return d;
    }
}

template <typename T>
vector<T> factorize(T n) {
    vector<T> pfs;

    auto dfs = [&](auto &&self, T m) -> void {
        if (m < 2) return;
        if (isprime(m)) {
            pfs.emplace_back(m);
            return;
        }

        T d = pollard_brent(m);
        self(self, d);
        self(self, m / d);
    };
    dfs(dfs, n);

    return pfs;
}

istream & operator>>(istream &stream, __int128 &x) {
    string s;
    stream >> s;

    x = 0;
    for (int sgn = s[0] == '-' ? -1 : 1, i = sgn < 0; i < s.size(); i++) x = x * 10 + sgn * (s[i] - '0');
    return stream;
}

ostream & operator<<(ostream &stream, const __int128 &x) {
    auto temp = x;
    if (x < 0) stream << '-';
    else temp = -temp;

    string s;
    do {
        s += '0' - temp % 10;
        temp /= 10;
    } while (temp);

    reverse(s.begin(), s.end());
    return stream << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    __int128 n;
    cin >> n;

    for (int p = 2; p <= 10000; p == 2 ? p++ : p += 2)
        for (; !(n % p); n /= p) cout << p << " ";

    auto pfs = factorize(n);
    sort(pfs.begin(), pfs.end());
    for (auto pf : pfs) cout << pf << " ";
}