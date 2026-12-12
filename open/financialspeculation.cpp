#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2")
#include <bits/stdc++.h>
using namespace std;

struct HierarchicalBitset {
    int n, c;
    vector<vector<unsigned long long>> bits;

    HierarchicalBitset(int n, bool full = false) : n(n), c(0) {
        int m = n;
        do {
            m = (m >> 6) + !!(m & 63);
            bits.emplace_back(m, 0);
        } while (m > 1);
        if (full) set();
    }

    bool test(int i) const {
        return (bits[0][i >> 6] >> (i & 63)) & 1;
    }

    bool operator[](int i) const {
        return test(i);
    }

    bool insert(int i) {
        if (test(i)) return false;
        c++;
        for (auto &b : bits) {
            auto &w = b[i >> 6];
            auto temp = w;
            w |= 1ULL << (i & 63);
            if (temp) break;
            i >>= 6;
        }
        return true;
    }

    bool erase(int i) {
        if (!test(i)) return false;
        c--;
        for (auto &b : bits) {
            auto &w = b[i >> 6];
            w &= ~(1ULL << (i & 63));
            if (w) break;
            i >>= 6;
        }
        return true;
    }

    void set(int i, bool v = true) {
        if (v) insert(i);
        else erase(i);
    }

    void flip(int i) {
        set(i, !test(i));
    }

    int ceil(int i) const {
        for (int h = 0; h < bits.size() && (i >> 6) < bits[h].size(); h++) {
            auto w = bits[h][i >> 6] & (~0ULL << (i & 63));
            if (!w) {
                i = (i >> 6) + 1;
                continue;
            }

            i = (i & ~63) + countr_zero(w);
            for (int j = h - 1; ~j; j--) i = (i << 6) + countr_zero(bits[j][i]);
            return i;
        }
        return n;
    }

    int floor(int i) const {
        for (int h = 0; h < bits.size() && i >= 0; h++) {
            auto w = bits[h][i >> 6] & (~0ULL >> (63 - (i & 63)));
            if (!w) {
                i = (i >> 6) - 1;
                continue;
            }

            i = (i & ~63) + 63 - countl_zero(w);
            for (int j = h - 1; ~j; j--) i = (i << 6) + 63 - countl_zero(bits[j][i]);
            return i;
        }
        return -1;
    }

    int find_next(int i) const {
        return i >= n - 1 ? n : ceil(i + 1);
    }

    int find_prev(int i) const {
        return floor(i - 1);
    }

    int find_first() const {
        return ceil(0);
    }

    int find_last() const {
        return floor(n - 1);
    }

    int count() const {
        return c;
    }

    bool none() const {
        return !c;
    }

    bool any() const {
        return !!c;
    }

    bool any(int l, int r) const {
        return ceil(l) < r;
    }

    void clear() {
        for (auto &b : bits) fill(b.begin(), b.end(), 0ULL);
        c = 0;
    }

    void set() {
        int m = n;
        for (auto &b : bits) {
            fill(b.begin(), b.end(), ~0ULL);
            if (m & 63) b.back() = (1ULL << (m & 63)) - 1;
            m = b.size();
        }
        c = n;
    }

    void build() {
        if (n & 63) bits[0].back() &= (1ULL << (n & 63)) - 1;

        c = 0;
        for (auto w : bits[0]) c += popcount(w);

        for (int h = 1; h < bits.size(); h++) {
            auto &b = bits[h];
            const auto &a = bits[h - 1];
            fill(b.begin(), b.end(), 0ULL);
            for (int i = 0; i < a.size(); i++)
                if (a[i]) b[i >> 6] |= 1ULL << (i & 63);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> x(n);
    for (int &xi : x) cin >> xi;

    auto deduped = x;
    sort(deduped.begin(), deduped.end());
    deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());
    for (int &xi : x) xi = lower_bound(deduped.begin(), deduped.end(), xi) - deduped.begin();

    int m = deduped.size(), trades = 0;
    HierarchicalBitset bs(m);
    vector<int> dp(n * (n + 1) / 2), pref(m + 1, 0), pos(m);
    for (int i = 0; i < n; i++) {
        if (i)
            for (int l = 0; l < i; l++) pref[x[l] + 1] = max(pref[x[l] + 1], dp[i * (i - 1) / 2 + l]);
        for (int v = 1; v <= m; v++) pref[v] = max(pref[v], pref[v - 1]);

        bs.clear();
        int p = 0;
        bs.insert(m - 1 - x[i]);
        pos[x[i]] = p++;
        trades = max(trades, dp[i * (i + 1) / 2 + i] = pref[x[i]] + 1);
        for (int r = i + 1; r < n; r++)
            if (x[i] > x[r]) {
                int a = m - 1 - x[r], b = bs.ceil(a), q = b == m ? p++ : pos[m - 1 - b];
                if (a != b) {
                    if (b < m) bs.erase(b);
                    bs.insert(a);
                    pos[x[r]] = q;
                }
                trades = max(trades, dp[r * (r + 1) / 2 + i] = pref[x[r]] + q + 1);
            }
    }
    cout << trades;
}
