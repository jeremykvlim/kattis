#include <bits/stdc++.h>
using namespace std;

struct PURQSegmentTree {
    struct Monoid {
        int count, r;

        Monoid() : count(0), r(0) {}

        auto & operator=(const pair<int, int> &v) {
            tie(count, r) = v;
            return *this;
        }

        void merge(const Monoid &ml, const Monoid &mr) {
            if (!ml.count || !mr.count) {
                *this = ml.count ? ml : mr;
                return;
            }
            count = ml.count + mr.count;
            r = max(ml.r + mr.count, mr.r - ml.count);
        }

        friend Monoid operator+(const Monoid &ml, const Monoid &mr) {
            Monoid m;
            m.merge(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i].merge(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const pair<int, int> &v) {
        ST[i] = v;
    }

    void point_update(int i, const pair<int, int> &v) {
        i += size;
        for (apply(i, v); i > 1; i >>= 1) pull(i >> 1);
    }

    const Monoid & point_query(int i) const {
        return ST[i + size];
    }

    Monoid range_query(int l, int r) const {
        Monoid ml, mr;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) const {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) const {
        return range_query(l, n);
    }

    const Monoid & root_query() const {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) const {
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
    pair<int, Monoid> min_left(int r, F valid) const {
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
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> a(n + 1);
    for (int i = 0; i <= n; i++) {
        cin >> a[i].first;

        a[i].second = i;
    }
    auto sorted = a;
    sort(sorted.begin(), sorted.end());

    int rounds = 0;
    PURQSegmentTree st(n + 1);
    for (int i = 0, j = 0; i <= n; i++) {
        st.point_update(sorted[i].second, {1, sorted[i].second + !(sorted[i].second & 1)});
        if (i < n && sorted[i].first == sorted[i + 1].first) continue;
        for (; j <= n && a[j].first <= sorted[i].first; j++);
        rounds = max(rounds, st.suffix_query(j).r - j);
    }
    cout << rounds;
}
