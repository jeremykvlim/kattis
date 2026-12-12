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

    int n, m, s;
    cin >> n >> m >> s;
    s--;

    vector<pair<int, int>> edges(m);
    for (auto &[d, t] : edges) {
        cin >> d >> t;
        t--;
    }
    sort(edges.rbegin(), edges.rend());

    auto index = [&](int i) {
        return (i + n) % n;
    };

    auto dist = [&](int i) {
        return min(abs(i - s), n - abs(i - s));
    };

    vector<int> diff(n, 0);
    HierarchicalBitset bs1(n), bs2(n);
    auto update = [&](int i, int v) {
        diff[i] += v;
        bs1.set(i, diff[i] != 1);
        bs2.set(i, diff[i] != -1);
    };
    for (int i = 0; i < n; i++) update(i, dist(index(i + 1)) - dist(i));

    int dp = dist(0);
    auto add = [&](int l, int r, int v) {
        update(index(l - 1), v);
        update(r, -v);
        if (!l || l > r) dp += v;
    };

    for (auto [d, t1] : edges) {
        if (!diff[t1]) continue;

        int t2 = index(t1 + 1), dir = diff[t1], t = dir > 0 ? t2 : t1, u = dir > 0 ? t1 : t2;
        bool extra = dir > 0 ? diff[index(u - 1)] != 1 : diff[u] != -1;
        if (dir > 0) {
            int r = bs1.ceil(t);
            if (r == n) r = bs1.find_first();
            add(t, r, -1);
        } else {
            int l = bs2.floor(index(t - 1));
            if (l < 0) l = bs2.find_last();
            add(index(l + 1), t, -1);
        }
        if (extra) add(u, u, 1);
    }

    for (int d : diff) {
        cout << dp << "\n";

        dp += d;
    }
}
