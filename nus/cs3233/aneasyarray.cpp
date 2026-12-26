#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        T min1, min2, max1, max2;

        Monoid() : min1(numeric_limits<T>::max()), min2(numeric_limits<T>::max()), max1(numeric_limits<T>::lowest()), max2(numeric_limits<T>::lowest()) {}

        auto & operator=(const T &v) {
            min1 = max1 = v;
            min2 = numeric_limits<T>::max();
            max2 = numeric_limits<T>::lowest();
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            min1 = min(ml.min1, mr.min1);
            min2 = min({max(ml.min1, mr.min1), ml.min2, mr.min2});
            max1 = max(ml.max1, mr.max1);
            max2 = max({min(ml.max1, mr.max1), ml.max2, mr.max2});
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

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    for (int &ai : a) cin >> ai;

    PURQSegmentTree st(n, a);
    while (q--) {
        int l, r;
        cin >> l >> r;

        auto v = (long long) a[l - 1] * a[r - 1];
        auto [min1, min2, max1, max2] = st.range_query(l, r - 1);
        cout << max({v * min1 * min2, v * min1 * max1, v * max1 * max2}) << "\n";
    }
}
