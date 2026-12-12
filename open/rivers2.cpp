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

struct RURQSegmentTree {
    struct Monoid {
        array<long long, 7> sums;
        long long count, sum_i, sum_sq, last;

        Monoid() : sums{}, count(0), sum_i(0), sum_sq(0), last(0) {}

        auto & operator+=(const Monoid &monoid) {
            sums[0] += monoid.sums[0];
            sums[1] += monoid.sums[1];
            sums[2] += monoid.sums[2];
            sums[3] += monoid.sums[3];
            sums[6] += monoid.sums[6];

            if (monoid.count) {
                sums[4] = monoid.sums[4];
                sums[5] = monoid.sums[5];
                last = monoid.last;
            }

            count += monoid.count;
            sum_i += monoid.sum_i;
            sum_sq += monoid.sum_sq;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n, h;
    vector<Monoid> ST;
    vector<array<long long, 4>> lazy;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void build() {
        for (int i = n - 1; i; i--) pull(i);
    }

    void apply(int i, long long c0, long long c1, int bit) {
        ST[i].sums[6] += c0 * ST[i].sums[bit ^ 1] + c1 * ST[i].sums[(bit ^ 1) + 2];
        ST[i].sums[bit] += c0 * ST[i].count + c1 * ST[i].sum_i;
        ST[i].sums[bit + 2] += c0 * ST[i].sum_i + c1 * ST[i].sum_sq;
        ST[i].sums[bit + 4] += c0 + c1 * ST[i].last;
        if (i < n) {
            lazy[i][bit] += c0;
            lazy[i][bit + 2] += c1;
        }
    }

    void push(int i) {
        auto [v0, h0, v1, h1] = lazy[i];
        if (!v0 && !h0 && !v1 && !h1) return;

        if (v0 || v1) {
            apply(i << 1, v0, v1, 0);
            apply(i << 1 | 1, v0, v1, 0);
        }
        if (h0 || h1) {
            apply(i << 1, h0, h1, 1);
            apply(i << 1 | 1, h0, h1, 1);
        }
        lazy[i] = {0, 0, 0, 0};
    }

    void push_down(int l, int r) {
        for (int lb = countr_zero((unsigned) l), rb = countr_zero((unsigned) r), b = h; b > min(lb, rb); b--) {
            if (b > lb) push(l >> b);
            if (b > rb && (b <= lb || l >> b != (r - 1) >> b)) push((r - 1) >> b);
        }
    }

    void pull_up(int l, int r) {
        for (int lb = countr_zero((unsigned) l), rb = countr_zero((unsigned) r), b = min(lb, rb) + 1; b <= h; b++) {
            if (b > lb) pull(l >> b);
            if (b > rb && (b <= lb || l >> b != (r - 1) >> b)) pull((r - 1) >> b);
        }
    }

    void point_update(int p, long long c0, long long c1, int bit) {
        p += n;
        for (int b = h; b; b--) push(p >> b);
        for (apply(p, c0, c1, bit); p > 1; p >>= 1) pull(p >> 1);
    }

    void range_update(int l, int r, long long c0, long long c1, int bit) {
        l += n;
        r += n;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++, c0, c1, bit);
            if (r & 1) apply(--r, c0, c1, bit);
        }

        pull_up(temp_l, temp_r);
    }

    Monoid point_query(int p) {
        p += n;
        for (int b = h; b; b--) push(p >> b);
        return ST[p];
    }

    Monoid range_query(int l, int r) {
        l += n;
        r += n;
        push_down(l, r);

        Monoid ml, mr;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    template <typename F>
    int min_left(int r, F valid) {
        if (!r) return 0;

        r += n;
        for (int b = h; b; b--) push((r - 1) >> b);

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < n) {
                    push(r);
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return r + 1 - n;
            }

            monoid = m;
        } while ((r & -r) != r);

        return 0;
    }

    template <typename F>
    int max_right(int l, F valid) {
        if (l == n) return n;

        l += n;
        for (int b = h; b; b--) push(l >> b);

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < n) {
                    push(l);
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return l - n;
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return n;
    }

    RURQSegmentTree(int n) : n(n), h(__lg(n)), ST(2 * n), lazy(n, {0, 0, 0, 0}) {
        for (int i = 0; i < n; i++) {
            ST[i + n].count = 1;
            ST[i + n].sum_i = ST[i + n].last = i + 1;
            ST[i + n].sum_sq = (long long) (i + 1) * (i + 1);
        }
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, z;
    string s, t;
    cin >> n >> m >> z >> s >> t;

    auto total = (long long) n * m;
    int k = bit_ceil((unsigned) max(n, m) + 1);
    RURQSegmentTree st(k);

    auto handle_boundary = [&](int len, int sgn, bool b) {
        if (len) st.range_update(0, len, sgn * (len + 1), -sgn, b);
    };

    auto handle_gap = [&](int l, int sgn, bool b) {
        int len = l / 2;
        if (len) st.range_update(0, len, sgn * (l + 2), -2 * sgn, b);
        if (l & 1) st.point_update(len, sgn, 0, b);
    };

    HierarchicalBitset v(n + 1), h(m + 1);
    auto init = [&](string &s, auto &indices, bool b) {
        for (int i = 1; i <= s.size(); i++)
            if (s[i - 1] == '+') indices.insert(i);
        if (indices.none()) return;
        handle_boundary(indices.find_first() - 1, 1, b);
        handle_boundary(s.size() - indices.find_last(), 1, b);
        for (int l = indices.find_first(), r = indices.find_next(l); r < indices.n; l = r, r = indices.find_next(r)) handle_gap(r - l - 1, 1, b);
    };
    init(s, v, false);
    init(t, h, true);

    while (z--) {
        char q;
        cin >> q;

        auto toggle = [&](int len, int i, auto &indices, bool b) {
            int l = max(0, indices.find_prev(i)), r = indices.find_next(i);
            if (r == indices.n) r = 0;
            if (indices.test(i)) {
                if (!l && !r) {
                    handle_boundary(i - 1, -1, b);
                    handle_boundary(len - i, -1, b);
                } else if (!l) {
                    handle_boundary(i - 1, -1, b);
                    handle_gap(r - i - 1, -1, b);
                    handle_boundary(r - 1, 1, b);
                } else if (!r) {
                    handle_boundary(len - i, -1, b);
                    handle_gap(i - l - 1, -1, b);
                    handle_boundary(len - l, 1, b);
                } else {
                    handle_gap(i - l - 1, -1, b);
                    handle_gap(r - i - 1, -1, b);
                    handle_gap(r - l - 1, 1, b);
                }
                indices.erase(i);
            } else {
                if (!l && !r) {
                    handle_boundary(i - 1, 1, b);
                    handle_boundary(len - i, 1, b);
                } else if (!l) {
                    handle_boundary(r - 1, -1, b);
                    handle_boundary(i - 1, 1, b);
                    handle_gap(r - i - 1, 1, b);
                } else if (!r) {
                    handle_boundary(len - l, -1, b);
                    handle_boundary(len - i, 1, b);
                    handle_gap(i - l - 1, 1, b);
                } else {
                    handle_gap(r - l - 1, -1, b);
                    handle_gap(i - l - 1, 1, b);
                    handle_gap(r - i - 1, 1, b);
                }
                indices.insert(i);
            }
        };

        if (q == 'N') {
            int i;
            cin >> i;

            toggle(n, i, v, false);
        } else if (q == 'M') {
            int i;
            cin >> i;

            toggle(m, i, h, true);
        } else {
            long long c;
            cin >> c;

            long long extra_v = v.none() ? n : 0, extra_h = h.none() ? m : 0;
            auto cost = [&](const auto &monoid) {
                auto v1 = monoid.sums[4], h1 = monoid.sums[5];
                return monoid.sums[6] - monoid.count * v1 * h1 + extra_v * (monoid.sums[1] - monoid.count * h1) + extra_h * (monoid.sums[0] - monoid.count * v1);
            };
            int r = st.max_right(0, [&](const auto &monoid) { return cost(monoid) <= c; });
            auto monoid = st.range_query(0, r);
            auto a1 = (monoid.sums[4] + extra_v) * (monoid.sums[5] + extra_h), a2 = extra_v * extra_h;
            if (r < k) {
                auto b = st.point_query(r);
                a2 = (b.sums[0] + extra_v) * (b.sums[1] + extra_h);
            }
            cout << total - a1 + min(a1 - a2, (c - cost(monoid)) / r) << "\n";
        }
    }
}
