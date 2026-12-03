#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, t;
    cin >> n >> k >> t;

    vector<int> p3(k + 1, 1);
    for (int i = 1; i <= k; i++) p3[i] = p3[i - 1] * 3;

    int m = p3[k];
    unordered_map<char, int> ctoi{{'A', 0}, {'E', 1}, {'I', 2}};
    unordered_map<int, char> itoc{{0, '0'}, {1, '+'}, {2, '-'}};
    vector<long long> f(m, 0);
    while (t--) {
        string s;
        cin >> s;

        int x = 0;
        for (int i = 0; i < k; i++) x += ctoi[s[i]] * p3[i];
        cin >> f[x];
    }

    vector<int> total(m, 0), dot(m, 0);
    for (int v = 0; v < m; v++) {
        array<long long, 3> c{};
        for (int i = 0; i < k; i++) {
            int p = p3[i], trit = (v / p) % 3;
            for (int x = 0; x < p; x++) {
                dot[x + p] = (dot[x] + trit) % 3;
                dot[x + 2 * p] = (dot[x] + 2 * trit) % 3;
            }
        }

        for (int x = 0; x < m; x++) c[dot[x]] += f[x];
        auto [l, r] = minmax_element(c.begin(), c.end());
        int s = countr_zero((unsigned long long) (*r - *l));
        for (int x = 1; x < m; x++) total[x] += dot[x] ? -s : 2 * s;
    }

    auto print = [&](int x) {
        for (int _ = 0; _ < k; _++, x /= 3) cout << itoc[x % 3];
        cout << "\n";
    };

    vector<long long> temp(m);
    for (int v = 1; v < m; v++) {
        auto add = [&](int x, int y) {
            int z = 0;
            for (int i = 0; i < k; i++, x /= 3, y /= 3) z += (x + y) % 3 * p3[i];
            return z;
        };
        int u = add(v, v);
        if (u < v) continue;
        for (int remaining = total[v] / (2 * m / 3); remaining; remaining--, n--) {
            int y = v, z = u;
            if (f[0] + f[y] == f[z]) swap(y, z);
            print(y);
            for (int x = 0; x < m; x++) temp[x] = (f[x] + f[add(x, y)] - f[add(x, z)]) / 2;
            f = temp;
        }
    }
    while (n--) print(0);
}