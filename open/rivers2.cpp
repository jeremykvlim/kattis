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

template <typename T, typename U>
struct RURQSegmentTree {
    struct Monoid {
        array<long long, 7> sums;
        long long count, sum_i, sum_sq, last;

        Monoid() : sums{}, count(0), sum_i(0), sum_sq(0), last(0) {}

        auto & operator=(const T &v) {
            count = 1;
            sum_i = last = v;
            sum_sq = (long long) v * v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (!count) return *this;

            for (int b = 0; b < 2; b++) {
                auto c0 = v[b], c1 = v[b + 2];
                if (!c0 && !c1) continue;

                sums[6] += c0 * sums[b ^ 1] + c1 * sums[(b ^ 1) + 2];
                sums[b] += c0 * count + c1 * sum_i;
                sums[b + 2] += c0 * sum_i + c1 * sum_sq;
                sums[b + 4] += c0 + c1 * last;
            }
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            for (int i = 0; i < 4; i++) sums[i] = ml.sums[i] + mr.sums[i];
            sums[6] = ml.sums[6] + mr.sums[6];

            const auto &m = mr.count ? mr : ml;
            sums[4] = m.sums[4];
            sums[5] = m.sums[5];
            last = m.last;
            count = ml.count + mr.count;
            sum_i = ml.sum_i + mr.sum_i;
            sum_sq = ml.sum_sq + mr.sum_sq;
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size, h;
    vector<Monoid> ST;
    vector<U> lazy;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const U &v) {
        ST[i] += v;
        if (i < size)
            for (int j = 0; j < 4; j++) lazy[i][j] += v[j];
    }

    void push(int i) {
        if (lazy[i] != (U) {}) {
            apply(i << 1, lazy[i]);
            apply(i << 1 | 1, lazy[i]);
            lazy[i] = {0, 0, 0, 0};
        }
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

    void point_update(int i, const U &v) {
        i += size;
        for (int b = h; b; b--) push(i >> b);
        for (apply(i, v); i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid & point_query(int i) {
        i += size;
        for (int b = h; b; b--) push(i >> b);
        return ST[i];
    }

    void range_update(int l, int r, const U &v) {
        if (l >= r) return;
        l += size;
        r += size;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++, v);
            if (r & 1) apply(--r, v);
        }

        pull_up(temp_l, temp_r);
    }

    Monoid range_query(int l, int r) {
        if (l >= r) return {};
        l += size;
        r += size;
        push_down(l, r);

        Monoid ml, mr;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) {
        return range_query(l, n);
    }

    Monoid & root_query() {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) {
        if (l == n) return {n, {}};

        l += size;
        for (int b = h; b; b--) push(l >> b);

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < size) {
                    push(l);
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return {l - size, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) {
        if (!r) return {0, {}};

        r += size;
        for (int b = h; b; b--) push((r - 1) >> b);

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < size) {
                    push(r);
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return {r + 1 - size, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    RURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), h(__lg(size)), ST(2 * size), lazy(size, {0, 0, 0, 0}) {}

    template <template <typename...> typename Container, typename... Args>
    RURQSegmentTree(int n, const Container<T, Args...> &a) : RURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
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
    int k = max(n, m) + 1;

    vector<int> a(k);
    iota(a.begin(), a.end(), 1);
    RURQSegmentTree<int, array<long long, 4>> st(k, a);

    auto coeffs = [&](long long c0, long long c1, bool b) {
        array<long long, 4> v{};
        v[b] = c0;
        v[b + 2] = c1;
        return v;
    };

    auto handle_boundary = [&](int len, int sgn, bool b) {
        if (len) st.range_update(0, len, coeffs(sgn * (len + 1), -sgn, b));
    };

    auto handle_gap = [&](int l, int sgn, bool b) {
        int len = l / 2;
        if (len) st.range_update(0, len, coeffs(sgn * (l + 2), -2 * sgn, b));
        if (l & 1) st.point_update(len, coeffs(sgn, 0, b));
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
            auto [r, monoid] = st.max_right(0, [&](const auto &monoid) { return cost(monoid) <= c; });
            auto a1 = (monoid.sums[4] + extra_v) * (monoid.sums[5] + extra_h), a2 = extra_v * extra_h;
            if (r < k) {
                auto &b = st.point_query(r);
                a2 = (b.sums[0] + extra_v) * (b.sums[1] + extra_h);
            }
            cout << total - a1 + min(a1 - a2, (c - cost(monoid)) / r) << "\n";
        }
    }
}
