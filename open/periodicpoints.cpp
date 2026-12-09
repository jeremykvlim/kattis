#include <bits/stdc++.h>
using namespace std;

template <typename T>
bool approximately_equal(const T &v1, const T &v2, double epsilon = 1e-5) {
    return abs(v1 - v2) <= epsilon;
}

template <typename T>
int sgn(const T &v) {
    if constexpr (!is_floating_point_v<T>) return (v > 0) - (v < 0);
    else return approximately_equal(v, (T) 0) ? 0 : (v > 0) - (v < 0);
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
    for (auto p = 3ULL;; p++, P = add(P, one)) {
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

struct DynamicBarrettModInt {
    using H = long long;
    using I = unsigned int;
    using J = unsigned long long;
    using K = unsigned __int128;

    I value;
    static inline I modulus;

    static H mod() {
        return modulus;
    }

    static inline bool prime_mod;
    static inline J inv_mod;
    static constexpr int bit_length = sizeof(J) * 8;

    static void init(I m) {
        modulus = m;
        prime_mod = mod() == 998244353 || mod() == 1e9 + 7 || mod() == 1e9 + 9 || mod() == 1e6 + 69 || isprime(mod());
        inv_mod = (J) -1 / mod();
    }

    constexpr DynamicBarrettModInt() : value() {}

    template <typename V>
    requires numeric_limits<V>::is_integer
    DynamicBarrettModInt(const V &x) {
        value = normalize(x);
    }

    template <typename V>
    static I normalize(const V &x) {
        V v = x;
        if (!(-mod() <= x && x < mod())) v = x % mod();
        return v < 0 ? v + mod() : v;
    }

    static I reduce(J v) {
        H r = (H) (v - (((K) v * inv_mod) >> bit_length) * mod());
        return r >= mod() ? r - mod() : r;
    }

    const I & operator()() const {
        return value;
    }

    template <typename V>
    explicit operator V() const {
        return (V) value;
    }

    inline auto & operator+=(const DynamicBarrettModInt &v) {
        H t = (H) value + v.value;
        value = t >= mod() ? t - mod() : t;
        return *this;
    }

    inline auto & operator-=(const DynamicBarrettModInt &v) {
        H t = (H) value - v.value;
        value = t < 0 ? t + mod() : t;
        return *this;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    inline auto & operator+=(const V &v) {
        return *this += DynamicBarrettModInt(v);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    inline auto & operator-=(const V &v) {
        return *this -= DynamicBarrettModInt(v);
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
        return (DynamicBarrettModInt) 0 - *this;
    }

    auto & operator*=(const DynamicBarrettModInt &v) {
        value = reduce((J) value * v.value);
        return *this;
    }

    auto & operator/=(const DynamicBarrettModInt &v) {
        return *this *= inv(v);
    }

    friend bool operator==(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return lhs.value == rhs.value;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator==(const DynamicBarrettModInt &lhs, V rhs) {
        return lhs == DynamicBarrettModInt(rhs);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator==(V lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) == rhs;
    }

    friend bool operator!=(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return !(lhs == rhs);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator!=(const DynamicBarrettModInt &lhs, V rhs) {
        return !(lhs == rhs);
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend bool operator!=(V lhs, const DynamicBarrettModInt &rhs) {
        return !(lhs == rhs);
    }

    friend bool operator>(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return lhs.value > rhs.value;
    }

    friend bool operator<(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return lhs.value < rhs.value;
    }

    friend DynamicBarrettModInt operator+(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) += rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator+(const DynamicBarrettModInt &lhs, V rhs) {
        return DynamicBarrettModInt(lhs) += rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator+(V lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) += rhs;
    }

    friend DynamicBarrettModInt operator-(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) -= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator-(const DynamicBarrettModInt &lhs, V rhs) {
        return DynamicBarrettModInt(lhs) -= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator-(V lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) -= rhs;
    }

    friend DynamicBarrettModInt operator*(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) *= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator*(const DynamicBarrettModInt &lhs, V rhs) {
        return DynamicBarrettModInt(lhs) *= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator*(V lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) *= rhs;
    }

    friend DynamicBarrettModInt operator/(const DynamicBarrettModInt &lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) /= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator/(const DynamicBarrettModInt &lhs, V rhs) {
        return DynamicBarrettModInt(lhs) /= rhs;
    }

    template <typename V>
    requires numeric_limits<V>::is_integer
    friend DynamicBarrettModInt operator/(V lhs, const DynamicBarrettModInt &rhs) {
        return DynamicBarrettModInt(lhs) /= rhs;
    }

    template <typename S>
    friend S & operator<<(S &stream, const DynamicBarrettModInt &v) {
        return stream << v();
    }

    template <typename S>
    friend S & operator>>(S &stream, DynamicBarrettModInt &v) {
        H x;
        stream >> x;
        v = DynamicBarrettModInt(x);
        return stream;
    }

    static DynamicBarrettModInt pow(DynamicBarrettModInt base, J exponent) {
        if (!exponent) return 1;

        auto v = base;
        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            v *= v;
            if ((exponent >> i) & 1) v *= base;
        }
        return v;
    }

    static DynamicBarrettModInt inv(const DynamicBarrettModInt &v) {
        if (prime_mod) return pow(v, mod() - 2);

        H x = 0, y = 1, a = v(), m = mod();
        while (a) {
            H t = m / a;
            m -= t * a;
            swap(a, m);
            x -= t * y;
            swap(x, y);
        }

        return (DynamicBarrettModInt) x;
    }
};

using modint = DynamicBarrettModInt;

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
vector<pair<T, pair<T, int>>> factorize(T n) {
    unordered_map<T, pair<T, int>> pfs;

    auto add = [&](T pf) {
        auto it = pfs.find(pf);
        if (it == pfs.end()) pfs.emplace(pf, make_pair(pf, 1));
        else {
            it->second.first *= pf;
            it->second.second++;
        }
    };

    auto dfs = [&](auto &&self, T m) -> void {
        if (m < 2) return;
        if (isprime(m)) {
            add(m);
            return;
        }

        T d = pollard_brent(m);
        self(self, d);
        self(self, m / d);
    };
    dfs(dfs, n);

    return {pfs.begin(), pfs.end()};
}

template <typename T>
array<T, 3> extended_gcd(const T &a, const T &b) {
    if (b == (T) 0) return {a, (T) 1, (T) 0};

    T q = a / b, r = a - q * b;
    auto [g, s, t] = extended_gcd(b, r);
    return {g, t, s - t * q};
}

template <typename T>
pair<T, T> chinese_remainder_theorem(T a, T n, T b, T m) {
    T g = gcd(m, n);
    if ((b - a) % g) return {0, -1};

    T n0 = n / g, m0 = m / g, lcm = n0 * m;
    auto [_, x, y] = extended_gcd(n0, m0);
    T r = ((__int128) n * (((__int128) ((b - a) / g) * x % m0 + m0) % m0) + a) % lcm;
    if (r < 0) r += lcm;
    return {r, lcm};
}

vector<modint> reeds_sloane(const vector<modint> &S) {
    using U = decltype(modint::modulus);
    using T = make_signed_t<U>;

    int n = 0;
    U temp = modint::mod();
    auto pfs = factorize(temp);
    vector<vector<U>> coeffs;
    for (auto &[pf, pows] : pfs) {
        auto [pp, e] = pows;
        modint::init(pp);

        vector<U> pw(e, 1);
        for (int i = 1; i < e; i++) pw[i] = pw[i - 1] * pf;

        vector<vector<modint>> a(e), b(e), a_new(e), b_new(e), a_old(e), b_old(e);
        vector<modint> theta(e), theta_old(e);
        vector<int> u(e), u_old(e), r(e);
        auto normalize = [&](int i, modint d) {
            if (!d) {
                theta[i] = 1;
                u[i] = e;
                return false;
            }

            U discrepancy = d();
            u[i] = 0;
            while (!(discrepancy % pf)) {
                discrepancy /= pf;
                u[i]++;
            }
            theta[i] = discrepancy;
            return true;
        };

        for (int i = 0; i < e; i++) {
            a[i] = a_new[i] = {pw[i]};
            b[i] = {0};
            b_new[i] = {theta[i] = S[0] * pw[i]};
            normalize(i, theta[i]);
        }

        auto L = [&](const auto &a, const auto &b) {
            auto degree = [&](const auto &poly) {
                return poly.size() > 1 || (poly.size() == 1 && poly[0]) ? poly.size() - 1 : -1;
            };
            return max(degree(a), degree(b) + 1);
        };

        for (int k = 1; k < S.size(); k++) {
            for (int g = 0; g < e; g++)
                if (L(a_new[g], b_new[g]) > L(a[g], b[g])) {
                    int h = e - 1 - u[g];
                    a_old[g] = a[h];
                    b_old[g] = b[h];
                    theta_old[g] = theta[h];
                    u_old[g] = u[h];
                    r[g] = k - 1;
                }

            a = a_new;
            b = b_new;

            for (int i = 0; i < e; i++) {
                modint d = 0;
                for (int x = 0; x < a[i].size() && x <= k; x++) d += a[i][x] * S[k - x];
                if (!normalize(i, d)) continue;

                int g = e - 1 - u[i];
                if (!L(a[g], b[g])) {
                    if (b_new[i].size() < k + 1) b_new[i].resize(k + 1);
                    b_new[i][k] += d;
                } else {
                    auto c = theta[i] * modint::inv(theta_old[g]);
                    for (int pow = u[i] - u_old[g]; pow; pow--) c *= pf;

                    if (a_new[i].size() < a_old[g].size() + k - r[g]) a_new[i].resize(a_old[g].size() + k - r[g]);
                    for (int x = 0; x < a_old[g].size(); x++) a_new[i][x + k - r[g]] -= c * a_old[g][x];
                    while (!a_new[i].empty() && !a_new[i].back()) a_new[i].pop_back();

                    if (b_new[i].size() < b_old[g].size() + k - r[g]) b_new[i].resize(b_old[g].size() + k - r[g]);
                    for (int x = 0; x < b_old[g].size(); x++) b_new[i][x + k - r[g]] -= c * b_old[g][x];
                    while (!b_new[i].empty() && !b_new[i].back()) b_new[i].pop_back();
                }
            }
        }

        int d = L(a_new[0], b_new[0]) + 1;
        coeffs.emplace_back(vector<U>(d, 0));
        for (int i = 0; i < a_new[0].size(); i++) coeffs.back()[i] = a_new[0][i]();
        n = max(n, d);
    }
    modint::init(temp);

    vector<modint> A(n - 1);
    for (int i = 1; i < n; i++) {
        T r = 0, lcm = 1;
        for (int j = 0; j < coeffs.size(); j++) {
            T pp = pfs[j].second.first;
            tie(r, lcm) = chinese_remainder_theorem(r, lcm, i < coeffs[j].size() ? (T) coeffs[j][i] % pp : 0, pp);
        }
        A[i - 1] = -r;
    }
    return A;
}

template <typename T>
vector<T> berlekamp_massey(const vector<T> &S) {
    vector<T> B{-1}, C{-1};
    T b = 1;
    for (int n = 1; n <= S.size(); n++) {
        int l = C.size();
        T d = 0;
        for (int i = 0; i < l; i++) d += C[i] * S[n - l + i];
        B.emplace_back(0);
        if (!d) continue;

        int m = B.size();
        T f = d / b;
        if (l < m) {
            auto temp = C;
            C.insert(C.begin(), m - l, 0);
            for (int i = 0; i < m; i++) C[m - 1 - i] -= f * B[m - 1 - i];
            B = temp;
            b = d;
        } else
            for (int i = 0; i < m; i++) C[l - 1 - i] -= f * B[m - 1 - i];
    }
    C.pop_back();
    reverse(C.begin(), C.end());
    return C;
}

template <typename T>
T kitamasa(const vector<T> &c, const vector<T> &a, long long k) {
    int n = a.size();

    auto mul = [&](const vector<T> &x, const vector<T> &y) {
        vector<T> z(2 * n + 1, 0);
        for (int i = 0; i <= n; i++)
            if (x[i])
                for (int j = 0; j <= n; j++) z[i + j] += x[i] * y[j];

        for (int i = 2 * n; i > n; i--)
            if (z[i])
                for (int j = 0; j < n; j++) z[i - j - 1] += z[i] * c[j];

        z.resize(n + 1);
        return z;
    };

    vector<T> base(n + 1, 0);
    base[1] = 1;
    auto pow = [&](const vector<T> &base, unsigned long long exponent) {
        if (!exponent) {
            vector<T> value(n + 1, 0);
            value[0] = 1;
            return value;
        }

        auto value = base;
        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };
    auto value = pow(base, k + 1);

    T kth = 0;
    for (int i = 0; i < n; i++) kth += value[i + 1] * a[i];
    return kth;
}

template <typename T>
struct Matrix {
    int r, c;
    vector<T> mat;

    Matrix(int n = 0) : Matrix(n, n) {}
    Matrix(int rows, int cols, T v = 0) : r(rows), c(cols), mat(rows * cols, v) {}
    Matrix(const vector<vector<T>> &mat) : Matrix(mat.size(), mat.empty() ? 0 : mat[0].size()) {
        for (int i = 0; i < r; i++) copy(mat[i].begin(), mat[i].end(), (*this)[i].begin());
    }

    friend auto operator*(const Matrix<T> &A, const Matrix<T> &B) {
        int r1 = A.r, c1 = A.c, c2 = B.c;

        Matrix<T> C(r1, c2);
        for (int i = 0; i < r1; i++) {
            auto ci = C[i];
            auto ai = A[i];
            for (int k = 0; k < c1; k++)
                if (ai[k]) {
                    auto bk = B[k];
                    for (int j = 0; j < c2; j++) ci[j] += ai[k] * bk[j];
                }
        }
        return C;
    }

    friend auto operator*(const Matrix<T> &A, const vector<T> &v) {
        int n = A.r, m = v.size();

        vector<T> u(n, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) u[i] += A[i][j] * v[j];

        return u;
    }

    auto & operator*=(const Matrix<T> &B) {
        return *this = *this * B;
    }

    auto operator[](int i) {
        return span<T>(mat).subspan(i * c, c);
    }

    auto operator[](int i) const {
        return span<const T>(mat).subspan(i * c, c);
    }

    void swap_rows(int i, int j) {
        if (i != j) swap_ranges((*this)[i].begin(), (*this)[i].end(), (*this)[j].begin());
    }

    void swap_columns(int i, int j) {
        if (i != j)
            for (int k = 0; k < r; k++) swap((*this)[k][i], (*this)[k][j]);
    }

    void add_row(const vector<T> &row = {}) {
        if (!r && !c) c = row.size();

        resize_rows(r + 1);
        if (!row.empty()) copy(row.begin(), row.end(), (*this)[r - 1].begin());
    }

    void add_column(const vector<T> &column = {}) {
        if (!r) {
            r = column.size();
            mat.resize(r * c, 0);
        }

        resize_columns(c + 1);
        if (!column.empty())
            for (int i = 0; i < r; i++) (*this)[i][c - 1] = column[i];
    }

    void resize_rows(int rows, T v = 0) {
        if (rows == r) return;
        mat.resize(rows * c, v);
        r = rows;
    }

    void resize_columns(int cols, T v = 0) {
        if (cols == c) return;
        vector<T> temp(r * cols, v);
        for (int i = 0; i < r; i++) copy_n((*this)[i].begin(), min(c, cols), temp.begin() + i * cols);
        mat = temp;
        c = cols;
    }

    static Matrix<T> I(int n) {
        Matrix<T> I(n);
        for (int i = 0; i < n; i++) I[i][i] = 1;
        return I;
    }

    template <typename U>
    static Matrix<T> pow(const Matrix<T> &A, U exponent) {
        if (!exponent) return I(A.r);

        auto B = A;
        for (int i = bit_width((make_unsigned_t<U>) exponent) - 2; i >= 0; i--) {
            B *= B;
            if ((exponent >> i) & 1) B *= A;
        }
        return B;
    }

    Matrix<T> transpose() const {
        Matrix<T> mat_T(c, r);

        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++) mat_T[j][i] = (*this)[i][j];

        return mat_T;
    }

    T trace() const {
        T tr = 0;
        for (int i = 0; i < r; i++) tr += (*this)[i][i];
        return tr;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    while (cin >> m && m) {
        vector<int> f(m + 1);
        for (int &fx : f) cin >> fx;

        int n, mod;
        cin >> n >> mod;

        bool inf = false;
        for (int i = 0; i < m; i++)
            if ((f[i] == i && f[i + 1] == i + 1) || (f[i] == i + 1 && f[i + 1] == i && !(n & 1)) ||
                (i < m - 1 && f[i] == i + 2 && f[i + 1] == i + 1 && f[i + 2] == i && !(n & 1))) {
                inf = true;
                break;
            }
        if (inf) {
            cout << "Infinity\n";
            continue;
        }

        vector<pair<int, int>> intervals(m);
        for (int x = 0; x < m; x++) intervals[x] = minmax(f[x], f[x + 1]);

        modint::init(mod);
        auto A = Matrix<modint>::I(m);
        vector<modint> a{m};
        while (a.size() < 2 * m) {
            Matrix<modint> temp(m);
            vector<modint> diff(m + 1);
            for (int i = 0; i < m; i++) {
                fill(diff.begin(), diff.end(), 0);
                for (int j = 0; j < m; j++)
                    if (A[i][j]) {
                        auto [l, r] = intervals[j];
                        if (l < r) {
                            diff[l] += A[i][j];
                            diff[r] -= A[i][j];
                        }
                    }

                modint sum = 0;
                for (int j = 0; j < m; j++) temp[i][j] = sum += diff[j];
            }
            A = temp;
            a.emplace_back(A.trace());
        }

        auto c = modint::prime_mod ? berlekamp_massey(a) : reeds_sloane(a);
        a.resize(c.size());
        auto solutions = n < c.size() ? a[n] : kitamasa(c, a, n);

        int states = (m + 1) * 9;
        auto encode = [&](int x, int l, int r) {
            return x * 9 + (l + 1) * 3 + (r + 1);
        };

        auto decode = [&](int i) -> array<int, 3> {
            int x = i / 9, rem = i % 9;
            return {x, rem / 3 - 1, rem % 3 - 1};
        };

        vector<int> next(states);
        for (int i = 0; i < states; i++) {
            auto [x, l, r] = decode(i);

            int sl = x ? sgn(f[x] - f[x - 1]) : 0, sr = x < m ? sgn(f[x + 1] - f[x]) : 0;
            if (l == 1) l *= sl;
            else if (l == -1) l *= sr;
            if (r == 1) r *= sr;
            else if (r == -1) r *= sl;
            next[i] = encode(f[x], l, r);
        }

        vector<vector<int>> adj_list(states);
        vector<int> indegree(states, 0);
        for (int v = 0; v < states; v++) {
            adj_list[next[v]].emplace_back(v);
            indegree[next[v]]++;
        }

        queue<int> q;
        for (int v = 0; v < states; v++)
            if (!indegree[v]) q.emplace(v);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            if (!--indegree[next[v]]) q.emplace(next[v]);
        }

        vector<int> jump(states), seen(states);
        for (int s = 0; s < states; s++) {
            if (!indegree[s] || seen[s]) continue;

            vector<int> cycle;
            for (int v = s; !seen[v]; v = next[v]) {
                seen[v] = true;
                cycle.emplace_back(v);
            }

            int len = cycle.size();
            for (int i = 0; i < len; i++) jump[cycle[i]] = cycle[(i + n % len) % len];

            for (int i = 0; i < len; i++) {
                vector<int> path{cycle[i]};
                auto dfs = [&](auto &&self, int v) -> void {
                    for (int u : adj_list[v])
                        if (!indegree[u]) {
                            path.emplace_back(u);
                            int depth = path.size() - 1;
                            if (n < depth) jump[u] = path[depth - n];
                            else jump[u] = cycle[(i + (n - depth) % len) % len];
                            self(self, u);
                            path.pop_back();
                        }
                };
                dfs(dfs, cycle[i]);
            }
        }

        for (int x = 0; x <= m; x++) {
            auto [y, l, r] = decode(jump[encode(x, !!x, x < m)]);
            if (x == y) solutions += (l != 1 && r != 1) - (l == 1 && r == 1);
        }
        cout << solutions << "\n";
    }
}