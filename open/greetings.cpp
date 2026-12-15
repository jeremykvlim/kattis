#include <bits/stdc++.h>
using namespace std;

template <typename T>
vector<T> min_plus_subset_convolve(const vector<T> &a, const vector<T> &b, size_t truncate = INT_MAX) {
    constexpr int size = 16;
    static const auto pairs = [] {
        array<vector<pair<int, int>>, size> pairs;
        for (int s = 0; s < size; s++)
            for (int t = s;; t = (t - 1) & s) {
                pairs[s].emplace_back(t, s ^ t);
                if (!t) break;
            }
        return pairs;
    }();

    int n = min(a.size(), truncate);
    vector<T> c(n, numeric_limits<T>::max() / 4);
    for (int s = 0; s < n; s += size) {
        int m = min(size, n - s);
        for (int t = s;; t = (t - size) & s) {
            for (int i = 0; i < m; i++)
                for (auto [j, k] : pairs[i]) c[i + s] = min(c[i + s], a[j + t] + b[k + (s ^ t)]);
            if (!t) break;
        }
    }
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<array<int, 3>> cards(n);
    for (auto &[w, h, q] : cards) cin >> w >> h >> q;

    vector<long long> waste(1 << n);
    for (int mask = 0; mask < 1 << n; mask++) {
        int w = 0, h = 0;
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) {
                w = max(w, cards[i][0]);
                h = max(h, cards[i][1]);
            }

        waste[mask] = 0;
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) waste[mask] += ((long long) w * h - (long long) cards[i][0] * cards[i][1]) * cards[i][2];
    }

    auto mul = [&](const auto &a, const auto &b) {
        return min_plus_subset_convolve(a, b);
    };

    auto pow = [&](auto base, unsigned exponent) {
        auto value = base;

        for (int i = bit_width(exponent) - 2; i >= 0; i--) {
            value = mul(value, value);
            if ((exponent >> i) & 1) value = mul(value, base);
        }
        return value;
    };
    cout << pow(waste, min(n, k)).back();
}
