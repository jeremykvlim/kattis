#include <bits/stdc++.h>
#include <dlfcn.h>
using namespace std;

vector<int> sieve(int n) {
    if (n < 2) return {};

    int r = sqrt(n);
    vector<int> primes{2};
    vector<bool> composite(n / 2 + 1, false);
    for (int o = 3; o <= r; o += 2)
        if (!composite[o / 2]) {
            for (auto m = (long long) o * o; m <= n; m += 2 * o) composite[m / 2] = true;
            primes.emplace_back(o);
        }

    for (int o = (r + 1) | 1; o <= n; o += 2)
        if (!composite[o / 2]) primes.emplace_back(o);
    return primes;
}

template <typename T>
void multiple_zeta_transform(vector<T> &a, const vector<int> &primes) {
    for (int n = a.size() - 1; int p : primes) {
        if (p > n) break;
        for (int i = n / p; i > 0; i--) a[i] += a[i * p];
    }
}

template <typename T>
void multiple_mobius_transform(vector<T> &a, const vector<int> &primes) {
    for (int n = a.size() - 1; int p : primes) {
        if (p > n) break;
        for (int i = 1; i <= n / p; i++) a[i] -= a[i * p];
    }
}

template <typename T>
vector<T> gcd_convolve(const vector<T> &a, const vector<T> &b, const vector<int> &primes) {
    int n = a.size() - 1;
    vector<int> indices_a, indices_b;
    for (int i = 1; i <= n; i++) {
        if (a[i]) indices_a.emplace_back(i);
        if (b[i]) indices_b.emplace_back(i);
    }

    if ((long long) indices_a.size() * indices_b.size() <= n) {
        vector<T> c(n + 1, 0);
        for (int i : indices_a)
            for (int j : indices_b) c[gcd(i, j)] += a[i] * b[j];
        return c;
    }

    static vector<T> transformed_a, transformed_b;
    transformed_a = a;
    multiple_zeta_transform(transformed_a, primes);

    if (a == b)
        for (int i = 1; i <= n; i++) transformed_a[i] *= transformed_a[i];
    else {
        transformed_b = b;
        multiple_zeta_transform(transformed_b, primes);
        for (int i = 1; i <= n; i++) transformed_a[i] *= transformed_b[i];
    }
    multiple_mobius_transform(transformed_a, primes);
    return transformed_a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    struct mpz_t {
        int _mp_alloc, _mp_size;
        unsigned long int *_mp_d;
    };
    void *gmp = dlopen("libgmp.so.10", RTLD_LAZY);
    auto init = (void (*)(mpz_t *x)) dlsym(gmp, "__gmpz_init");
    auto priomorial_ui = (void (*)(mpz_t *rop, unsigned long int n)) dlsym(gmp, "__gmpz_primorial_ui");
    auto gcd_ui = (unsigned long int (*)(mpz_t *rop, const mpz_t *op1, unsigned long int op2)) dlsym(gmp, "__gmpz_gcd_ui");
    auto perfect_square_p = (int (*)(const long unsigned int *s1p, long int n)) dlsym(gmp, "__gmpn_perfect_square_p");

    mpz_t product;
    init(&product);
    priomorial_ui(&product, 10000);

    int n;
    cin >> n;

    int m = 1;
    vector<long long> freq(1e6 + 1, 0);
    for (int i = 0; i < n; i++) {
        unsigned long a;
        cin >> a;

        auto d = gcd_ui(nullptr, &product, a);
        int g = 1;
        if (d > 1) {
            a /= d;
            g = gcd(a, d);
            for (int temp = g; temp > 1; temp = gcd(a, d)) a /= temp;
        }

        if (perfect_square_p(&a, 1)) g *= sqrt(a);
        freq[g]++;
        m = max(m, g);
    }

    freq.resize(m + 1);
    auto count = gcd_convolve(freq, freq, sieve(m));
    cout << (count[1] - freq[1]) / 2;
}
