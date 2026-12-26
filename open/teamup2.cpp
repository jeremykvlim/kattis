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

template <typename T>
struct FenwickTree {
    vector<T> BIT;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] += v;
    }

    T prefix_sum(int i) {
        T sum = 0;
        for (; i; i &= i - 1) sum += BIT[i - 1];
        return sum;
    }

    T range_sum_query(int l, int r) {
        if (l >= r) return 0;
        return prefix_sum(r) - prefix_sum(l);
    }

    int lower_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] < k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    int upper_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] <= k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), 0);
    }

    FenwickTree(int n) : BIT(n, 0) {}
    FenwickTree(const vector<T> &a) : BIT(a) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] += BIT[i];
        }
    }
};

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        T value;

        Monoid() : value(0) {}

        auto & operator=(const T &v) {
            value = v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = max(ml.value, mr.value);
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void point_update(int i, const T &v) {
        i += size;
        for (ST[i] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid & point_query(int i) {
        return ST[i + size];
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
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

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < size) {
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

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < size) {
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

    PURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}

    template <template <typename...> typename Container, typename... Args>
    PURQSegmentTree(int n, const Container<T, Args...> &a) : PURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, Q;
    cin >> n >> Q;

    vector<int> a(n);
    vector<pair<int, int>> deduped;
    for (int i = 0; i < n; i++) {
        cin >> a[i];

        deduped.emplace_back(a[i], i);
    }

    vector<array<int, 3>> queries(Q);
    for (auto &[q, t, i] : queries) {
        cin >> q >> t;

        if (q == 1) {
            cin >> i;
            i--;

            deduped.emplace_back(t, i);
        }
    }
    sort(deduped.begin(), deduped.end());
    deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());

    for (auto &[q, t, i] : queries)
        if (q == 1) t = lower_bound(deduped.begin(), deduped.end(), make_pair(t, i)) - deduped.begin();

    vector<int> count(n + 1, 0), l1(n + 1, n), r1(n + 1, -1), l2(n + 1), r2(n + 1), seen(n);
    HierarchicalBitset active(deduped.size());
    for (int k = 0; k < deduped.size(); k++) {
        auto [t, i] = deduped[k];
        if (a[i] == t) {
            seen[i] = k;
            active.insert(k);
            count[t]++;
            l1[t] = min(l1[t], i);
            r1[t] = max(r1[t], i);
        }
    }

    FenwickTree<int> fw_l1(n), fw_r1(n), fw_l2(n), fw_r2(n);
    PURQSegmentTree<int> st(n);
    auto calc = [&](int t) {
        if (count[t] >= 2) {
            l2[t] = deduped[active.find_next(seen[l1[t]])].second;
            r2[t] = deduped[active.find_prev(seen[r1[t]])].second;
            fw_l1.update(l1[t], count[t] - 1);
            fw_r1.update(r1[t], count[t] - 1);
            fw_l2.update(l2[t], 1);
            fw_r2.update(r2[t], 1);
            st.point_update(l1[t], r1[t] + 1);
        }
    };
    for (int t = 1; t <= n; t++) calc(t);

    auto update = [&](int t, int k, int d) {
        if (count[t] >= 2) {
            fw_l1.update(l1[t], 1 - count[t]);
            fw_r1.update(r1[t], 1 - count[t]);
            fw_l2.update(l2[t], -1);
            fw_r2.update(r2[t], -1);
            st.point_update(l1[t], 0);
        }

        int i = deduped[k].second;
        count[t] += d;
        if (d == 1) {
            active.insert(k);
            seen[i] = k;
            l1[t] = min(l1[t], i);
            r1[t] = max(r1[t], i);
        } else {
            active.erase(k);
            if (!count[t]) {
                l1[t] = n;
                r1[t] = -1;
            } else {
                if (l1[t] == i) l1[t] = deduped[active.find_next(k)].second;
                if (r1[t] == i) r1[t] = deduped[active.find_prev(k)].second;
            }
        }
        calc(t);
    };
    for (auto [q, t, i] : queries)
        if (q == 1) {
            int k = t;
            t = deduped[k].first;
            if (a[i] != t) {
                update(a[i], seen[i], -1);
                update(t, k, 1);
                a[i] = t;
            }
        } else {
            if (count[t] < 2 ||
                fw_l2.prefix_sum(l1[t]) ||
                fw_r2.range_sum_query(r1[t] + 1, n) > 0 ||
                l1[t] && st.prefix_query(l1[t]).value > r1[t] + 1) {
                cout << "-1\n";
                continue;
            }

            cout << fw_l1.prefix_sum(l1[t]) + fw_r1.range_sum_query(r1[t] + 1, n) << "\n";
        }
}
