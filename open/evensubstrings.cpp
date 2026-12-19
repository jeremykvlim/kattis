#include <bits/stdc++.h>
using namespace std;

template <typename T>
void fast_walsh_hadamard_transform(int n, vector<T> &v) {
    for (int k = 1; k < n; k <<= 1)
        for (int i = 0; i < n; i += k << 1)
            for (int j = 0; j < k; j++) {
                T t = v[i + j + k];
                v[i + j + k] = v[i + j] - t;
                v[i + j] += t;
            }
}

struct PURQSegmentTree {
    static inline array<array<int, 64>, 64> signs;

    struct Monoid {
        array<int, 64> count;
        int mask;

        Monoid() : count{}, mask(0) {}

        auto & operator=(const char &c) {
            mask = 1 << (c - 'a');
            count = signs[mask];
            return *this;
        }

        void merge(const Monoid &ml, const Monoid &mr) {
            for (int m = 0; m < 64; m++) count[m] = ml.count[m] + signs[ml.mask][m] * mr.count[m];
            mask = ml.mask ^ mr.mask;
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

    void apply(int i, const char &v) {
        ST[i] = v;
    }

    void point_update(int i, const char &v) {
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

    PURQSegmentTree(int n, const string &s) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {
        vector<int> f(64);
        for (int mask = 0; mask < 64; mask++) {
            fill(f.begin(), f.end(), 0);
            f[mask] = 1;
            fast_walsh_hadamard_transform(64, f);
            copy(f.begin(), f.end(), signs[mask].begin());
        }

        for (int i = 0; i < s.size(); i++) apply(i + size, s[i]);
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;

    PURQSegmentTree st(s.size(), s);
    while (q--) {
        int t;
        cin >> t;

        if (t == 1) {
            int l, r;
            cin >> l >> r;

            auto monoid = st.range_query(l - 1, r);
            auto count = 0LL;
            for (int m = 0; m < 64; m++) count += (long long) (monoid.count[m] + 1) * (monoid.count[m] + 1);
            cout << (count / 64 - (r - l + 2)) / 2 << "\n";
        } else {
            int i;
            char x;
            cin >> i >> x;

            if (s[i - 1] == x) continue;
            s[i - 1] = x;
            st.point_update(i - 1, x);
        }
    }
}
