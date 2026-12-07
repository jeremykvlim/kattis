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

template <int S>
struct GaloisField2Matrix {
    int r, c;
    vector<bitset<S>> mat;

    GaloisField2Matrix(int rows, bool v = false) : r(rows), c(S), mat(rows, v ? ~bitset<S>() : bitset<S>()) {}
    GaloisField2Matrix(const vector<bitset<S>> &mat) : r(mat.size()), c(S), mat(mat) {}

    template <int T>
    friend auto operator*(const GaloisField2Matrix &A, const GaloisField2Matrix<T> &B) {
        GaloisField2Matrix<T> C(A.r);
        for (int i = 0; i < A.r; i++)
            for (int k = 0; k < B.r; k += 64)
                for (auto mask = ((A[i] >> k) & bitset<S>(~0ULL)).to_ullong(); mask; mask &= mask - 1) C[i] ^= B[k + countr_zero(mask)];

        return C;
    }

    auto & operator*=(const GaloisField2Matrix &B) {
        return *this = *this * B;
    }

    bool operator==(const GaloisField2Matrix &B) const {
        return mat == B.mat;
    }

    auto & operator[](int i) {
        return mat[i];
    }

    auto & operator[](int i) const {
        return mat[i];
    }
};

template <int S>
GaloisField2Matrix<S> I(int n) {
    GaloisField2Matrix<S> I(n);
    for (int i = 0; i < n; i++) I[i][i] = true;
    return I;
}

template <int S, typename T>
GaloisField2Matrix<S> matpow(const GaloisField2Matrix<S> &A, T exponent) {
    if (!exponent) return I<S>(A.r);

    auto B = A;
    for (int i = bit_width((make_unsigned_t<T>) exponent) - 2; i >= 0; i--) {
        B *= B;
        if ((exponent >> i) & 1) B *= A;
    }
    return B;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> m;

    int p2 = countr_zero((unsigned) m), odd = m >> p2, k = 1;
    if (odd > 1)
        for (int r = 2 % odd; r != 1; r = (r * 2) % odd) k++;

    GaloisField2Matrix<128> mat(2 * odd);
    for (int i = 0; i < odd; i++) mat[i][(i + 1) % odd] = mat[i][i + odd] = mat[i + odd][i] = true;

    auto identity = I<128>(2 * odd);
    auto rounds = ((unsigned __int128) 1 << (2 * k)) - 1;
    for (auto pf : factorize(rounds))
        for (; !(rounds % pf) && matpow(mat, rounds / pf) == identity; rounds /= pf);
    cout << (long long) (rounds << p2);
}