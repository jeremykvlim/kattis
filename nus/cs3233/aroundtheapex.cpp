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

    vector<int> p(n), indices(n + 1);
    for (int i = 0; i < n; i++) {
        cin >> p[i];

        indices[p[i]] = i;
    }

    vector<bool> swapper(n, false), swappee(n, false);
    for (int pi = n; pi; pi--) {
        int i = indices[pi];
        if (!i || i == n - 1 || swapper[i - 1] || swapper[i + 1]) swappee[i] = true;
        else swapper[i] = true;
    }

    auto q = p;
    for (int il = 0, ir = 0; il < n; il = ++ir) {
        for (; ir + 1 < n && swappee[ir] != swappee[ir + 1]; ir++);
        if (il < ir) {
            vector<int> a, b;
            for (int i = il; i <= ir; i++) (!((i - il) & 1) ? a : b).emplace_back(p[i]);

            int m = a.size();
            vector<array<int, 3>> sweep;
            for (int j = 0; j < m; j++) {
                sweep.push_back({a[j], 0, j});
                if (j < m - 1) sweep.push_back({b[j], 1, j});
            }
            sort(sweep.begin(), sweep.end());

            HierarchicalBitset swappers(m);
            vector<int> l(m), r(m);
            for (auto [_, type, j] : sweep)
                if (type) swappers.insert(j);
                else {
                    l[j] = swappers.find_prev(j) + 1;
                    r[j] = min(m - 1, swappers.ceil(j));
                }

            vector<pair<int, int>> order;
            for (int j = 0; j < m; j++) order.emplace_back(a[j], j);
            sort(order.rbegin(), order.rend());

            vector<int> temp(m);
            HierarchicalBitset bs(m, true);
            set<pair<int, int>> s;
            for (auto [aj, j] : order) {
                auto it1 = s.upper_bound({j, m});

                int lj = max(l[j], it1 == s.begin() ? 0 : prev(it1)->second + 1), rj = min(r[j], it1 == s.end() ? m - 1 : it1->first - 1), k = bs.floor(rj) + 1;
                temp[k - 1] = aj;

                bs.erase(k - 1);

                if (lj > bs.floor(rj)) {
                    auto it2 = s.lower_bound({lj, -1});
                    if (it2 != s.begin()) {
                        auto it3 = prev(it2);
                        if (lj < it3->second + 2) it2 = it3;
                    }

                    for (int bound = rj + 2; it2 != s.end() && it2->first < bound; it2 = s.erase(it2)) {
                        lj = min(lj, it2->first);
                        rj = max(rj, it2->second);
                    }
                    s.emplace(lj, rj);
                }
            }
            for (int j = 0; j < m; j++) q[il + 2 * j] = temp[j];
        }
    }

    for (int qi : q) cout << qi << " ";
}