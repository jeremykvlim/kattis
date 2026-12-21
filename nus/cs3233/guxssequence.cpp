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

struct PersistentPURQSegmentTree {
    struct Monoid {
        int sum;

        Monoid(int s = 0) : sum(s) {}

        auto & operator+=(const int &v) {
            sum += v;
            return *this;
        }

        void merge(const Monoid &ml, const Monoid &mr) {
            sum = ml.sum + mr.sum;
        }

        friend Monoid operator+(const Monoid &ml, const Monoid &mr) {
            Monoid m;
            m.merge(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<int> roots;
    vector<Monoid> ST;
    vector<pair<int, int>> children;

    PersistentPURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), roots{0}, ST(1), children{{0, 0}} {}

    void pull(int i) {
        auto [cl, cr] = children[i];
        ST[i].merge(ST[cl], ST[cr]);
    }

    void build() {
        for (int i = size - 1; i; i--) {
            children[i] = {i << 1, i << 1 | 1};
            pull(i);
        }
    }

    void apply(int i, const int &v) {
        ST[i] += v;
    }

    int point_update(int i, const int &v, int pos) {
        i = roots[i];
        int root = ST.size();
        roots.emplace_back(root);

        for (int k = size >> 1; k; k >>= 1) {
            auto [cl, cr] = children[i];
            ST.emplace_back();
            i = exchange(pos & k ? cr : cl, ST.size());
            children.emplace_back(cl, cr);
        }

        children.emplace_back(0, 0);
        ST.emplace_back(ST[i]);
        i = ST.size() - 1;
        for (apply(i, v); i > root; i--) pull(i - 1);
        return roots.size() - 1;
    }

    const Monoid & point_query(int i, int pos) const {
        i = roots[i];
        for (int k = size >> 1; i && k; k >>= 1) i = pos & k ? children[i].second : children[i].first;
        return ST[i];
    }

    Monoid range_query(int i, int l, int r) const {
        l = max(l, 0);
        r = min(r, n);
        if (l >= r) return {};

        i = roots[i];
        if (!l && r == n) return ST[i];

        int k = size >> 1;
        for (; i && k && !((l ^ (r - 1)) & k); k >>= 1) {
            auto [cl, cr] = children[i];
            i = l & k ? cr : cl;
        }
        if (!i || !k || r - l == 2 * k) return ST[i];

        auto [cl, cr] = children[i];
        Monoid ml, mr;
        for (int b = k >> 1; b && cl && (l & (2 * b - 1)); b >>= 1) {
            auto [cll, clr] = children[cl];
            if (l & b) cl = clr;
            else {
                ml = ST[clr] + ml;
                cl = cll;
            }
        }
        for (int b = k >> 1; b && cr && (r & (2 * b - 1)); b >>= 1) {
            auto [crl, crr] = children[cr];
            if ((r - 1) & b) {
                mr = mr + ST[crl];
                cr = crr;
            } else cr = crl;
        }

        return (ST[cl] + ml) + (mr + ST[cr]);
    }

    Monoid prefix_query(int i, int r) const {
        return range_query(i, 0, r);
    }

    Monoid suffix_query(int i, int l) const {
        return range_query(i, l, n);
    }

    const Monoid & root_query(int i) const {
        return ST[roots[i]];
    }

    template <typename F>
    pair<int, Monoid> max_right(int i, int l, F valid) const {
        if (l == n) return {n, {}};

        i = roots[i];
        array<int, 32> right;
        int k = size;
        while (l & (k - 1)) {
            k >>= 1;
            auto [cl, cr] = children[i];
            if (l & k) i = cr;
            else {
                right[countr_zero((unsigned) k)] = cr;
                i = cl;
            }
        }

        Monoid monoid;
        for (;;) {
            auto m = monoid + ST[i];
            if (!valid(m)) {
                for (k >>= 1; k; k >>= 1) {
                    auto [cl, cr] = children[i];
                    m = monoid + ST[cl];
                    if (valid(m)) {
                        monoid = m;
                        l += k;
                        i = cr;
                    } else i = cl;
                }
                return {l, monoid};
            }

            monoid = m;
            l += k;
            if (l >= n) return {n, monoid};
            k = l & -l;
            i = right[countr_zero((unsigned) k)];
        }
    }

    template <typename F>
    pair<int, Monoid> min_left(int i, int r, F valid) const {
        if (!r) return {0, {}};

        i = roots[i];
        array<int, 32> left;
        int k = size;
        while (r & (k - 1)) {
            k >>= 1;
            auto [cl, cr] = children[i];
            if ((r - 1) & k) {
                left[countr_zero((unsigned) k)] = cl;
                i = cr;
            } else i = cl;
        }

        Monoid monoid;
        for (;;) {
            auto m = ST[i] + monoid;
            if (!valid(m)) {
                for (k >>= 1; k; k >>= 1) {
                    auto [cl, cr] = children[i];
                    m = ST[cr] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r -= k;
                        i = cl;
                    } else i = cr;
                }
                return {r, monoid};
            }

            monoid = m;
            r -= k;
            if (!r) return {0, monoid};
            k = r & -r;
            i = left[countr_zero((unsigned) k)];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, Q;
    cin >> n >> m >> Q;

    int k_max = 0;
    vector<int> k(m);
    vector<vector<int>> seqs(m);
    for (int i = 0; i < m; i++) {
        cin >> k[i];

        k_max = max(k_max, k[i]);
        seqs[i].resize(k[i]);
        for (int &x : seqs[i]) cin >> x;
    }

    vector<vector<int>> roots(m, {0});
    PersistentPURQSegmentTree pst(k_max + 1);
    HierarchicalBitset bs(n + 1);
    vector<tuple<int, int, int, bool>> values(n + 1);
    bs.insert(0);
    bs.insert(n);
    int last = 0;
    while (Q--) {
        int q;
        cin >> q;

        if (q == 1) {
            int xraw, praw;
            cin >> xraw >> praw;

            int x = (xraw ^ last) - 1, p = (praw ^ last) - 1, r = p + k[x];
            if (!bs[r]) {
                values[r] = values[bs.floor(r)];
                bs.insert(r);
            }
            for (int i = bs.ceil(p); i < r; i = bs.ceil(i)) bs.erase(i);
            bs.insert(p);
            values[p] = {x, p, (int) roots[x].size() - 1, true};
        } else if (q == 2) {
            int praw;
            cin >> praw;

            int p = (praw ^ last) - 1;
            auto [x, p1, i, active] = values[bs.floor(p)];

            last = 0;
            if (active) last = (seqs[x][p - p1] + pst.range_query(roots[x][i], 0, p - p1 + 1).sum) & 255;
            cout << last << "\n";
        } else {
            int xraw, lraw, rraw;
            cin >> xraw >> lraw >> rraw;

            int x = (xraw ^ last) - 1, l = (lraw ^ last) - 1, r = rraw ^ last;
            roots[x].emplace_back(pst.point_update(pst.point_update(roots[x].back(), 1, l), -1, r));
        }
    }
}