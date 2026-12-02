#include <bits/stdc++.h>
using namespace std;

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

template <typename T>
void fft(int n, vector<complex<T>> &f) {
    cooley_tukey(n, f, [](int k) { return polar((T) 1, (T) -M_PI / k); });
}

template <typename T>
void ifft(int n, vector<complex<T>> &f) {
    fft(n, f);
    T n_inv = (T) 1 / n;
    for (auto &v : f) v *= n_inv;
    reverse(f.begin() + 1, f.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int sum = 0;
    vector<int> count(100, 0);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        sum += x;
        count[x]++;
    }
    sum /= 100;

    int size = 1 << 11;
    vector<complex<double>> f(size, {1, 0});
    for (int i = 1; i <= size / 2; i++) {
        auto root = polar(1., -2 * M_PI * i / size);
        for (int x = 1; x < 100; x++)
            if (count[x]) {
                auto p = x / 100.;
                f[i] *= pow(p * root + complex<double>(1 - p, 0), count[x]);
            }
        f[size - i] = conj(f[i]);
    }
    ifft(size, f);

    for (int i = 0; i <= n; i++)
        if (n < size || (sum - size / 2 <= i && i < sum + size / 2)) cout << fixed << setprecision(6) << f[i % size].real() << " ";
        else cout << "0 ";
}
