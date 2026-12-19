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
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m;
    cin >> n >> k >> m;

    vector<int> a(n + k);
    for (int i = 0; i < n; i++) cin >> a[i];
    iota(a.begin() + n, a.end(), 1);

    vector<HierarchicalBitset> pos(k + 1, HierarchicalBitset(n + k));
    for (int i = 0; i < n + k; i++) pos[a[i]].insert(i);

    HierarchicalBitset ls(n), lens(n + 1);
    vector<int> left(n + k, -1), right(n + 1, n + k), freq(n + 1, 0);
    auto add = [&](int l, int r) {
        ls.insert(l);
        left[r] = l;
        right[l] = r;
        if (r < n && !freq[r - l + 1]++) lens.insert(r - l + 1);
    };

    auto remove = [&](int l) {
        int r = right[l];
        ls.erase(l);
        left[r] = -1;
        if (r < n && !--freq[r - l + 1]) lens.erase(r - l + 1);
    };

    vector<int> count(k + 1, 0);
    for (int l = 0, r = 0, distinct = 0; l < n; r++) {
        if (!count[a[r]]++) distinct++;
        if (distinct < k) continue;

        for (; l < n && distinct == k; l++)
            if (!--count[a[l]]) distinct--;
        add(l - 1, r);
    }

    vector<pair<int, int>> candidates(k);
    while (m--) {
        int q;
        cin >> q;

        if (q == 1) {
            int p, v;
            cin >> p >> v;
            p--;

            pos[a[p]].erase(p);
            int prev = pos[a[p]].find_prev(p), next = pos[a[p]].find_next(p), l = ls.find_next(prev), r = right[l];
            if (r < next) {
                for (;;) {
                    remove(l);
                    int i = ls.find_next(l);
                    if (right[i] >= next) break;
                    l = i;
                }

                if (~prev && !ls[prev]) add(prev, r);
                if (!~left[next]) add(l, next);
            }

            a[p] = v;
            pos[v].insert(p);
            next = pos[v].find_next(p);
            r = left[next];
            if (!~r) continue;

            l = ls.find_prev(r) + 1;
            if (l > p) continue;

            if (r <= p) remove(r);
            else r = p;

            for (int u = 1; u <= k; u++) candidates[u - 1] = {pos[u].ceil(p), pos[u].find_prev(p)};
            sort(candidates.rbegin(), candidates.rend());
            for (auto [x, y] : candidates) {
                if (y >= r) continue;
                if (~left[x]) remove(left[x]);
                add(r, x);
                if (y < l) break;
                r = y;
            }
        } else cout << (lens.none() ? -1 : lens.find_first()) << "\n";
    }
}
