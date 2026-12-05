#include <bits/stdc++.h>
using namespace std;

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int base = 1;
    for (int i = 1; i * i <= 100; i++) base = lcm(base, i);

    vector<int> x(n), red(n), len(n), spf(n), prime_power(101, 1);
    for (int i = 0; i < n; i++) {
        int g;
        cin >> x[i] >> red[i] >> g;

        int l = len[i] = red[i] + g, pp = l / gcd(l, base), pf = 1;
        if (pp > 1)
            for (pf++; pp % pf; pf++);

        spf[i] = pf;
        prime_power[pf] = max(prime_power[pf], pp);
    }

    vector<vector<vector<int>>> residue(101);
    for (int l : len)
        if (residue[l].empty()) {
            int g = gcd(l, base), q = l / g;
            residue[l].assign(l, vector<int>(q));
            for (int a = 0; a < l; a++)
                for (int b = a % g; b < l; b += g) {
                    auto [r, lcm] = chinese_remainder_theorem(a, base, b, l);
                    residue[l][a][(r - a) / base] = b;
                }
        }

    vector<vector<__int128>> green(n);
    for (int i = 0; i < n; i++) {
        int l = len[i], q = l / gcd(l, base);
        green[i].resize(l);
        for (int a = 0; a < l; a++)
            for (int pp = 0; pp < prime_power[spf[i]]; pp++)
                if (residue[l][a][pp % q] >= red[i]) green[i][a] |= (__int128) 1 << pp;
    }

    vector<__int128> masks(101);
    for (int pf = 1; pf <= 100; pf++) masks[pf] = ((__int128) 1 << prime_power[pf]) - 1;

    vector<double> prob(n + 1, 0);
    for (int b = 0; b < base; b++) {
        auto temp = masks;
        auto p_unhit = 1.;
        for (int i = 0; i < n; i++) {
            int before = popcount((unsigned __int128) temp[spf[i]]);
            temp[spf[i]] &= green[i][(b + x[i]) % len[i]];
            int after = popcount((unsigned __int128) temp[spf[i]]);
            if (before == after) continue;
            prob[i] += p_unhit * (before - after) / before;
            p_unhit *= (double) after / before;
            if (!after) break;
        }
        prob[n] += p_unhit;
    }
    for (auto p : prob) cout << fixed << setprecision(6) << p / base << "\n";
}