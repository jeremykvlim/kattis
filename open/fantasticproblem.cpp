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

template <typename T, typename U = int>
struct RURQSegmentTree {
    struct Monoid {
        U value;
        T freq;

        Monoid() : value(numeric_limits<U>::max()), freq(0) {}

        auto & operator=(const T &v) {
            value = 0;
            freq = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (value != numeric_limits<U>::max()) value += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = min(ml.value, mr.value);
            freq = (ml.value == value ? ml.freq : 0) + (mr.value == value ? mr.freq : 0);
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
        if (i < size) lazy[i] += v;
    }

    void push(int i) {
        if (lazy[i]) {
            apply(i << 1, lazy[i]);
            apply(i << 1 | 1, lazy[i]);
            lazy[i] = 0;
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

    RURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), h(__lg(size)), ST(2 * size), lazy(size, 0) {}

    template <template <typename...> typename Container, typename... Args>
    RURQSegmentTree(int n, const Container<T, Args...> &a) : RURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

vector<int> sieve(int n) {
    vector<int> spf(n + 1, 0), primes;
    for (int i = 2; i <= n; i++) {
        if (!spf[i]) {
            spf[i] = i;
            primes.emplace_back(i);
        }

        for (int p : primes) {
            auto j = (long long) i * p;
            if (j > n) break;
            spf[j] = p;
            if (p == spf[i]) break;
        }
    }
    return spf;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m;
    cin >> n >> k >> m;

    auto sum = 0LL;
    vector<int> v(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> v[i];

        sum += v[i];
    }

    auto spf = sieve(1e5);
    auto factorize = [&](int n) {
        vector<int> pfs;
        while (n > 1) {
            int pf = spf[n];
            pfs.emplace_back(pf);
            while (!(n % pf)) n /= pf;
        }
        return pfs;
    };

    vector<pair<int, int>> queries(m), coords;
    vector<vector<int>> ranks(n + m);
    vector<array<int, 3>> pairs;
    for (int i = 1; i <= n; i++)
        for (int pf : factorize(v[i])) pairs.push_back({pf, i, i - 1});

    for (int i = 0; i < m; i++) {
        auto &[a, b] = queries[i];
        cin >> a >> b;

        for (int pf : factorize(b)) pairs.push_back({pf, a, i + n});
    }

    sort(pairs.begin(), pairs.end());
    for (auto [pf, a, i] : pairs) {
        if (coords.empty() || coords.back() != make_pair(pf, a)) coords.emplace_back(pf, a);
        ranks[i].emplace_back(coords.size() - 1);
    }

    vector<int> seen(n + 1);
    iota(seen.begin() + 1, seen.end(), 0);

    HierarchicalBitset bs(coords.size());
    for (int i = 0; i < n; i++)
        for (int j : ranks[i]) bs.insert(j);

    RURQSegmentTree st(n - k + 1, vector<int>(n - k + 1, 1));
    auto update = [&](int sl, int sr, int d) {
        int l = max(sr - k, 0), r = min(sl, n - k + 1);
        if (l < r) st.range_update(l, r, d);
    };

    for (int i = 0, prev_pf = 0, prev = 0; i < coords.size(); i++)
        if (bs[i]) {
            auto [pf, a] = coords[i];
            if (prev_pf == pf) update(prev, a, 1);
            prev_pf = pf;
            prev = a;
        }

    auto neighbors = [&](int i) -> pair<int, int> {
        int pf = coords[i].first, l = bs.find_prev(i), r = bs.find_next(i);
        return {l >= 0 && coords[l].first == pf ? coords[l].second : 0, r < coords.size() && coords[r].first == pf ? coords[r].second : 0};
    };

    auto fails = [&]() {
        return n - k + 1 - (!st.root_query().value ? st.root_query().freq : 0);
    };

    cout << fails() << "\n";
    for (int i = 0; i < m; i++) {
        auto [a, b] = queries[i];

        if (v[a] != b) {
            for (int j : ranks[seen[a]]) {
                auto [l, r] = neighbors(j);
                if (l) update(l, a, -1);
                if (r) update(a, r, -1);
                if (l && r) update(l, r, 1);
                bs.erase(j);
            }
            seen[a] = i + n;
            for (int j : ranks[i + n]) {
                auto [l, r] = neighbors(j);
                if (l && r) update(l, r, -1);
                bs.insert(j);
                if (l) update(l, a, 1);
                if (r) update(a, r, 1);
            }
            sum += b - v[a];
            v[a] = b;
        }
        cout << fails() << "\n";
    }
    cout << sum << "\n";
}
