#include <bits/stdc++.h>
using namespace std;

istream & operator>>(istream &stream, __int128 &x) {
    string s;
    stream >> s;

    x = 0;
    for (int sgn = s[0] == '-' ? -1 : 1, i = sgn < 0; i < s.size(); i++) x = x * 10 + sgn * (s[i] - '0');
    return stream;
}

template <typename T, typename U, typename V>
T mul(U x, V y, T mod) {
    return (unsigned __int128) x * y % mod;
}

template <typename T, typename U>
T pow(T base, U exponent, T mod) {
    T value = 1;
    while (exponent > 1) {
        if (exponent & 1) value = mul(base, value, mod);
        base = mul(base, base, mod);
        exponent >>= 1;
    }
    return mul(base, value, mod);
}

bool isprime(unsigned long long n) {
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

    auto mul = [&](auto x, auto y) -> unsigned long long {
        auto z = (unsigned __int128) x * y;
        unsigned long long q = z * inv;
        auto v = (z >> 64) + n - (((unsigned __int128) q * n) >> 64);
        return v >= n ? v - n : v;
    };

    auto pow = [&](auto base, auto exponent) {
        auto value = one;
        while (exponent > 1) {
            if (exponent & 1) value = mul(value, base);
            base = mul(base, base);
            exponent >>= 1;
        }
        return mul(value, base);
    };

    auto two = add(one, one);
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
    if (!miller_rabin(two) || !miller_rabin(add(two, one))) return false;

    auto P = 3ULL;
    for (;; P++) {
        auto D = P * P - 4;
        auto jacobi_symbol = [&](auto n) {
            int j = 1;
            auto a = D;
            while (a) {
                for (; !(a & 1); a >>= 1)
                    if ((n & 7) == 3 || (n & 7) == 5) j = -j;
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
    P = ((unsigned __int128) P * one % n);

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

unsigned long long pollard_brent(unsigned long long n) {
    if (!(n & 1)) return 2;

    auto inv = n, one = -n % n;
    while (n * inv != 1) inv *= 2 - n * inv;

    auto add = [&](auto x, auto y) {
        return x >= n - y ? x - (n - y) : x + y;
    };

    auto mul = [&](auto x, auto y) -> unsigned long long {
        auto z = (unsigned __int128) x * y;
        unsigned long long q = z * inv;
        auto v = (z >> 64) + n - (((unsigned __int128) q * n) >> 64);
        return v >= n ? v - n : v;
    };

    static mt19937_64 rng(random_device{}());
    for (;;) {
        auto x = add(one, one), y = x, z = one, xs = x, d = 1ULL, c = rng() % (n - 1) + 1;

        auto f = [&](auto x) {
            return add(mul(x, x), c);
        };

        for (int i = 1; d == 1; i <<= 1, y = x) {
            for (int _ = 0; _ < i - 1; _++) x = f(x);
            for (int j = 0; j < i && d == 1; j += 300) {
                xs = x;
                for (int k = 0; k < min(300, i - j); k++) {
                    x = f(x);
                    z = mul(z, max(x, y) - min(x, y));
                }
                d = __gcd(z, n);
            }
        }

        if (d == n) d = 1;
        while (d == 1) {
            xs = f(xs);
            d = __gcd(max(xs, y) - min(xs, y), n);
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

template <typename T>
T primitive_root_mod_m(T m) {
    if (m == 1 || m == 2 || m == 4) return m - 1;
    if (!(m & 3)) return m;

    auto pfs = factorize(m);
    sort(pfs.begin(), pfs.end());
    pfs.erase(unique(pfs.begin(), pfs.end()), pfs.end());
    if (pfs.size() > 2 || (pfs.size() == 2 && (m & 1))) return m;

    T phi = !(m & 1) ? m / 2 / pfs[1] * (pfs[1] - 1) : m / pfs[0] * (pfs[0] - 1);
    pfs = factorize(phi);
    sort(pfs.begin(), pfs.end());
    pfs.erase(unique(pfs.begin(), pfs.end()), pfs.end());
    for (auto g = 2LL; g < m; g++)
        if (gcd(g, m) == 1 && all_of(pfs.begin(), pfs.end(), [&](auto pf) { return pow((T) g, phi / pf, m) != 1; })) return g;

    return m;
}

template <auto M>
struct MontgomeryModInt {
    using T = conditional_t<__lg(M) < 30, unsigned int, unsigned long long>;
    using U = conditional_t<is_same_v<T, unsigned int>, unsigned long long, unsigned __int128>;
    using I = conditional_t<is_same_v<T, unsigned int>, int, long long>;
    using J = conditional_t<is_same_v<T, unsigned int>, long long, __int128>;

    T value;

    constexpr static T mod() {
        return M;
    }

    static constexpr int p2 = countr_zero((T) (mod() - 1));
    static inline pair<T, U> r = [] {
        pair<T, U> r{(T) M, -(U) M % (T) M};
        while ((T) M * r.first != 1) r.first *= (T) 2 - (T) M * r.first;
        return r;
    }();
    static constexpr int bit_length = sizeof(T) * 8;
    static inline bool prime_mod = mod() == 998244353 || mod() == 1000000007 || mod() == 1000000009 || mod() == 1000069 || mod() == 2524775926340780033 || mod() == 39582418599937 || mod() == 79164837199873 || isprime(mod());

    constexpr MontgomeryModInt() : value() {}

    MontgomeryModInt(const J &x) {
        J v = x % mod();
        if (v < 0) v += mod();
        value = reduce((U) v * r.second);
    }

    template <auto N>
    MontgomeryModInt(const MontgomeryModInt<N> &x) {
        value = reduce((U) (x() % mod()) * r.second);
    }

    static T reduce(const U &x) {
        T q = x * r.first, v = (x >> bit_length) + mod() - (((U) q * mod()) >> bit_length);
        return v >= mod() ? v - mod() : v;
    }

    T operator()() const {
        return reduce((U) value);
    }

    template <typename V>
    explicit operator V() const {
        return (V) (*this)();
    }

    I recover() const {
        T v = reduce((U) value);
        return v > mod() / 2 ? v - mod() : v;
    }

    static T primitive_root() {
        static const T g = primitive_root_mod_m(mod());
        return g;
    }

    static bool ntt_viable(int n) {
        return prime_mod && has_single_bit((unsigned) n) && __lg(n) <= p2;
    }

    inline auto & operator+=(const MontgomeryModInt &v) {
        if ((I) (value += v.value) >= mod()) value -= mod();
        return *this;
    }

    inline auto & operator-=(const MontgomeryModInt &v) {
        if ((I) (value -= v.value) < 0) value += mod();
        return *this;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    inline auto & operator+=(const V &v) {
        return *this += (MontgomeryModInt) v;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    inline auto & operator-=(const V &v) {
        return *this -= (MontgomeryModInt) v;
    }

    auto & operator++() {
        return *this += 1;
    }

    auto & operator--() {
        return *this -= 1;
    }

    auto operator++(int) {
        auto t = *this;
        *this += 1;
        return t;
    }

    auto operator--(int) {
        auto t = *this;
        *this -= 1;
        return t;
    }

    auto operator-() const {
        return (MontgomeryModInt) 0 - *this;
    }

    auto & operator*=(const MontgomeryModInt &v) {
        if constexpr (is_same_v<T, unsigned int>) value = reduce((unsigned long long) value * v.value);
        else value = reduce((unsigned __int128) value * v.value);
        return *this;
    }

    auto & operator/=(const MontgomeryModInt &v) {
        return *this *= inv(v);
    }

    friend bool operator==(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return lhs.value == rhs.value;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator==(const MontgomeryModInt &lhs, V rhs) {
        return lhs == MontgomeryModInt(rhs);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator==(V lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) == rhs;
    }

    friend bool operator!=(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return !(lhs == rhs);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator!=(const MontgomeryModInt &lhs, V rhs) {
        return !(lhs == rhs);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator!=(V lhs, const MontgomeryModInt &rhs) {
        return !(lhs == rhs);
    }

    friend bool operator>(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return lhs() > rhs();
    }

    friend bool operator<(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return lhs() < rhs();
    }

    friend bool operator>=(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return lhs > rhs || lhs == rhs;
    }

    friend bool operator<=(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return lhs < rhs || lhs == rhs;
    }

    friend MontgomeryModInt operator+(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) += rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator+(const MontgomeryModInt &lhs, V rhs) {
        return MontgomeryModInt(lhs) += rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator+(V lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) += rhs;
    }

    friend MontgomeryModInt operator-(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) -= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator-(const MontgomeryModInt &lhs, V rhs) {
        return MontgomeryModInt(lhs) -= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator-(V lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) -= rhs;
    }

    friend MontgomeryModInt operator*(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) *= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator*(const MontgomeryModInt &lhs, V rhs) {
        return MontgomeryModInt(lhs) *= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator*(V lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) *= rhs;
    }

    friend MontgomeryModInt operator/(const MontgomeryModInt &lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) /= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator/(const MontgomeryModInt &lhs, V rhs) {
        return MontgomeryModInt(lhs) /= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend MontgomeryModInt operator/(V lhs, const MontgomeryModInt &rhs) {
        return MontgomeryModInt(lhs) /= rhs;
    }

    template <typename S>
    friend S & operator<<(S &stream, const MontgomeryModInt &v) {
        return stream << v();
    }

    template <typename S>
    friend S & operator>>(S &stream, MontgomeryModInt &v) {
        J x;
        stream >> x;
        v = MontgomeryModInt(x);
        return stream;
    }

    template <typename V>
    static MontgomeryModInt pow(MontgomeryModInt base, V exponent) {
        MontgomeryModInt v = 1;
        while (exponent > 1) {
            if (exponent & 1) v *= base;
            base *= base;
            exponent >>= 1;
        }
        return v * base;
    }

    static MontgomeryModInt inv(const MontgomeryModInt &v) {
        if (prime_mod) return pow(v, mod() - 2);

        J x = 0, y = 1;
        T a = v(), m = mod();
        while (a) {
            T t = m / a;
            m -= t * a;
            swap(a, m);
            x -= (J) t * y;
            swap(x, y);
        }

        return (MontgomeryModInt) x;
    }
};

constexpr int MOD = 1e9 + 7;
using modint = MontgomeryModInt<MOD>;

template <typename T>
array<T, 3> extended_gcd(const T &a, const T &b) {
    if (b == (T) 0) return {a, (T) 1, (T) 0};

    T q = a / b, r = a - q * b;
    auto [g, s, t] = extended_gcd(b, r);
    return {g, t, s - t * q};
}

template <typename T>
pair<T, T> chinese_remainder_theorem(T a, T n, T b, T m) {
    T g = __gcd(m, n);
    if ((b - a) % g) return {0, -1};

    T n0 = n / g, m0 = m / g, lcm = n0 * m;
    auto [_, x, y] = extended_gcd(n0, m0);
    T r = ((__int128) n * (((__int128) ((b - a) / g) * x % m0 + m0) % m0) + a) % lcm;
    if (r < 0) r += lcm;
    return {r, lcm};
}

template <typename T, typename R>
void cooley_tukey(int n, vector<T> &v, R root) {
    static vector<int> rev;
    static vector<T> twiddles;

    if (rev.size() != n) {
        rev.resize(n);
        for (int i = 0; i < n; i++) rev[i] = (rev[i >> 1] | (i & 1) << __lg(n)) >> 1;
    }

    if (twiddles.size() < n) {
        int m = max(2, (int) twiddles.size());
        twiddles.resize(n, 1);

        for (int k = m; k < n; k <<= 1) {
            T w = root(k);
            for (int i = k; i < k << 1; i++) twiddles[i] = i & 1 ? twiddles[i >> 1] * w : twiddles[i >> 1];
        }
    }

    for (int i = 0; i < n; i++)
        if (i < rev[i]) swap(v[i], v[rev[i]]);

    for (int k = 1; k < n; k <<= 1)
        for (int i = 0; i < n; i += k << 1)
            for (int j = 0; j < k; j++) {
                T t = v[i + j + k] * twiddles[j + k];
                v[i + j + k] = v[i + j] - t;
                v[i + j] += t;
            }
}

template <typename M>
void ntt(int n, vector<M> &f) {
    cooley_tukey(n, f, [](int k) { return M::pow(M::primitive_root(), (M::mod() - 1) / (k << 1)); });
}

template <typename M>
void intt(int n, vector<M> &f) {
    ntt(n, f);
    auto n_inv = M::inv(n);
    for (auto &v : f) v *= n_inv;
    reverse(f.begin() + 1, f.end());
}

template <typename T>
vector<T> convolve(const vector<T> &a, const vector<T> &b, size_t truncate = INT_MAX) {
    auto m = min(a.size() + b.size() - 1, truncate), da = min(a.size(), m), db = min(b.size(), m), n = bit_ceil(da + db - 1);
    if (n <= 256 || min(da, db) <= __lg(n)) {
        static vector<modint> x, y;
        x.resize(da);
        y.resize(db);
        copy_n(a.begin(), da, x.begin());
        copy_n(b.begin(), db, y.begin());

        vector<T> z(m);
        for (int i = 0; i < m; i++) {
            int l = max(0, i - (int) db + 1), r = min(i, (int) da - 1) + 1;
            z[i] = inner_product(x.begin() + l, x.begin() + r, make_reverse_iterator(y.begin() + (i - l + 1)), (modint) 0).recover();
        }
        return z;
    }

    if (!modint::ntt_viable(n)) {
        constexpr long long ntt_mod1 = 39582418599937, ntt_mod2 = 79164837199873;
        using ntt_modint1 = MontgomeryModInt<ntt_mod1>;
        using ntt_modint2 = MontgomeryModInt<ntt_mod2>;

        static vector<ntt_modint1> f_a1, f_b1;
        static vector<ntt_modint2> f_a2, f_b2;
        f_a1.resize(n);
        f_b1.resize(n);
        f_a2.resize(n);
        f_b2.resize(n);
        copy_n(a.begin(), da, f_a1.begin());
        copy_n(a.begin(), da, f_a2.begin());
        copy_n(b.begin(), db, f_b1.begin());
        copy_n(b.begin(), db, f_b2.begin());
        fill(f_a1.begin() + da, f_a1.end(), ntt_modint1());
        fill(f_a2.begin() + da, f_a2.end(), ntt_modint2());
        fill(f_b1.begin() + db, f_b1.end(), ntt_modint1());
        fill(f_b2.begin() + db, f_b2.end(), ntt_modint2());
        ntt(n, f_a1);
        ntt(n, f_b1);
        ntt(n, f_a2);
        ntt(n, f_b2);

        for (int i = 0; i < n; i++) {
            f_a1[i] *= f_b1[i];
            f_a2[i] *= f_b2[i];
        }

        intt(n, f_a1);
        intt(n, f_a2);

        vector<T> c(m);
        for (int i = 0; i < m; i++) c[i] = modint{(modint::T) (chinese_remainder_theorem<__int128>(f_a1[i](), ntt_mod1, f_a2[i](), ntt_mod2).first % MOD)}.recover();
        return c;
    }

    static vector<modint> f_a, f_b;
    f_a.resize(n);
    copy_n(a.begin(), da, f_a.begin());
    fill(f_a.begin() + da, f_a.end(), 0);
    ntt(n, f_a);

    if (a == b)
        for (int i = 0; i < n; i++) f_a[i] *= f_a[i];
    else {
        f_b.resize(n);
        copy_n(b.begin(), db, f_b.begin());
        fill(f_b.begin() + db, f_b.end(), 0);
        ntt(n, f_b);
        for (int i = 0; i < n; i++) f_a[i] *= f_b[i];
    }

    intt(n, f_a);

    vector<T> c(m);
    for (int i = 0; i < m; i++) c[i] = f_a[i].recover();
    return c;
}

template <typename T>
T multinomial_coefficient_mod_p(long long n, const vector<long long> &ks, long long p, vector<T> &fact, vector<T> &fact_inv) {
    if (any_of(ks.begin(), ks.end(), [&](auto k) { return k < 0 || k > n; })) return (T) 0;
    if (n >= p || any_of(ks.begin(), ks.end(), [&](auto k) { return k >= p; })) {
        vector<long long> ks_quo(ks.size()), ks_rem(ks.size());
        for (int i = 0; i < ks.size(); i++) {
            ks_quo[i] = ks[i] / p;
            ks_rem[i] = ks[i] % p;
        }
        return multinomial_coefficient_mod_p(n / p, ks_quo, p, fact, fact_inv) *
               multinomial_coefficient_mod_p(n % p, ks_rem, p, fact, fact_inv);
    }
    return fact[n] * accumulate(ks.begin(), ks.end(), (T) 1, [&](T product, auto k) { return product * fact_inv[k]; });
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    while (cin >> n >> k && (n || k)) {
        vector<vector<int>> adj_list(n + 1);
        for (int i = 2; i <= n; i++) {
            int p;
            cin >> p;

            adj_list[p].emplace_back(i);
        }

        vector<int> subtree_size(n + 1, 1), order;
        auto dfs = [&](auto &&self, int v = 1) -> void {
            for (int u : adj_list[v]) {
                self(self, u);
                subtree_size[v] += subtree_size[u];
            }
            order.emplace_back(v);
        };
        dfs(dfs);

        vector<modint> fact(n + 1, 1), fact_inv(n + 1, 1);
        auto prepare = [&]() {
            auto inv = fact;

            for (int i = 1; i <= n; i++) {
                if (i > 1) inv[i] = (MOD - MOD / i) * inv[MOD % i];
                fact[i] = i * fact[i - 1];
                fact_inv[i] = inv[i] * fact_inv[i - 1];
            }
        };
        prepare();

        vector<vector<modint>> dp1(n + 1, vector<modint>(k + 1)), dp2(n + 1, vector<modint>(k + 1));
        for (int v : order) {
            int m = min(k, subtree_size[v] / 2);

            vector<modint> poly(m + 1);
            poly[0] = 1;
            for (int u : adj_list[v]) poly = convolve(poly, dp1[u], m + 1);
            dp2[v] = poly;

            vector<long long> ks;
            for (int u : adj_list[v]) ks.emplace_back(subtree_size[u]);
            auto M = multinomial_coefficient_mod_p(subtree_size[v] - 1, ks, MOD, fact, fact_inv);
            transform(poly.begin(), poly.end(), poly.begin(), [&](auto v) { return v * M; });

            dp1[v] = poly;
            if (!m) continue;

            int d = adj_list[v].size();
            vector<vector<modint>> pref(d + 1, vector<modint>(k + 1)), suff(d + 1, vector<modint>(k + 1));
            pref[0][0] = suff[d][0] = 1;
            for (int i = 0; i < d; i++) pref[i + 1] = convolve(pref[i], dp1[adj_list[v][i]], m + 1);
            for (int i = d - 1; ~i; i--) suff[i] = convolve(dp1[adj_list[v][i]], suff[i + 1], m + 1);

            for (int i = 0; i < d; i++) {
                poly = convolve(pref[i], suff[i + 1], m + 1);

                int u = adj_list[v][i];
                ks.clear();
                for (int j = 0; j < d; j++)
                    if (i != j) ks.emplace_back(subtree_size[adj_list[v][j]]);
                M = multinomial_coefficient_mod_p(subtree_size[v] - subtree_size[u] - 1, ks, MOD, fact, fact_inv);
                transform(poly.begin(), poly.end(), poly.begin(), [&](auto v) { return v * M; });

                poly = convolve(poly, dp2[u], m);
                ks.clear();
                ks.emplace_back(subtree_size[v] - subtree_size[u]);
                for (int t : adj_list[u]) ks.emplace_back(subtree_size[t]);
                M = multinomial_coefficient_mod_p(subtree_size[v] - 1, ks, MOD, fact, fact_inv);
                for (int j = 0; j < m; j++) dp1[v][j + 1] += poly[j] * M;
            }
        }
        cout << accumulate(dp1[1].begin(), dp1[1].begin() + k + 1, (modint) 0) << "\n";
    }
}
