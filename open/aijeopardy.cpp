#include <bits/stdc++.h>
#include <dlfcn.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    struct mpz_t {
        int _mp_alloc, _mp_size;
        unsigned long int *_mp_d;
    };
    void *gmp = dlopen("libgmp.so.10", RTLD_LAZY);
    auto init = (void (*)(mpz_t *x)) dlsym(gmp, "__gmpz_init");
    auto set_str = (int (*)(mpz_t *rop, const char *str, int base)) dlsym(gmp, "__gmpz_set_str");
    auto get_str = (char *(*)(char *str, int base, const mpz_t *op)) dlsym(gmp, "__gmpz_get_str");
    auto cmp = (int (*)(const mpz_t *op1, const mpz_t *op2)) dlsym(gmp, "__gmpz_cmp");
    auto mul = (void (*)(mpz_t *rop, const mpz_t *op1, const mpz_t *op2)) dlsym(gmp, "__gmpz_mul");
    auto add_ui = (void (*)(mpz_t *rop, const mpz_t *op1, unsigned long int op2)) dlsym(gmp, "__gmpz_add_ui");
    auto fac_ui = (void (*)(mpz_t *rop, unsigned long int n)) dlsym(gmp, "__gmpz_fac_ui");
    auto root = (int (*)(mpz_t *rop, const mpz_t *op, unsigned long int n)) dlsym(gmp, "__gmpz_root");
    auto bin_ui = (void (*)(mpz_t *rop, const mpz_t *n, unsigned long int k)) dlsym(gmp, "__gmpz_bin_ui");
    auto bin_uiui = (void (*)(mpz_t *rop, unsigned long int n, unsigned long int k)) dlsym(gmp, "__gmpz_bin_uiui");

    string s;
    cin >> s;

    if (s == "1") {
        cout << "0 0";
        exit(0);
    }

    mpz_t x, n, b;
    init(&x);
    init(&n);
    init(&b);
    set_str(&x, s.c_str(), 10);

    int k = 1;
    for (int K = 168; K > 1; K--) {
        bin_uiui(&n, 2 * K, K);
        if (cmp(&n, &x) > 0) continue;

        fac_ui(&b, K);
        mul(&b, &b, &x);
        root(&b, &b, K);

        int l = -1, r = K - 1, m;
        while (l + 1 < r) {
            m = l + (r - l) / 2;

            add_ui(&n, &b, m);
            bin_ui(&n, &n, K);

            if (cmp(&n, &x) < 0) l = m;
            else r = m;
        }

        add_ui(&n, &b, r);
        bin_ui(&n, &n, K);
        if (!cmp(&n, &x)) {
            add_ui(&n, &b, r);
            get_str(s.data(), 10, &n);
            k = K;
            break;
        }
    }
    cout << s.c_str() << " " << k;
}