#include <bits/stdc++.h>
using namespace std;

template <typename T, typename... I>
unsigned long long hilbert_index(T a, I... c) {
    auto h = 0ULL;
    T flip = 0;
    for (int b = bit_width((unsigned long long) max({a, c...})) - 1; ~b; b--) {
        T mask = (((T) 1) << b) - 1, gray = 0;
        auto step = [&](T &v) {
            T bit = (v >> b) & 1, m = (a ^ v) & mask & (bit - 1);
            a ^= m | (mask & -bit);
            v ^= m;
            h = (h << 1) | ((gray ^= bit) ^ flip);
        };
        step(a);
        (step(c), ...);
        flip ^= gray;
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> p(n);
    for (int &pi : p) {
        cin >> pi;
        pi--;
    }

    int m = bit_ceil((unsigned) n);
    vector<unsigned long long> hilbert_order(n);
    for (int i = 0; i < n; i++) hilbert_order[i] = hilbert_index(i + m, p[i] + m);

    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return hilbert_order[i] < hilbert_order[j]; });
    for (int i : order) cout << i + 1 << " " << p[i] + 1 << "\n";
}
