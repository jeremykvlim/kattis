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

template <typename T, typename U = int>
struct RURQSegmentTree {
    static inline array<int, 55> masks, delta;
    static inline vector<vector<int>> indices;

    struct Monoid {
        array<int, 55> sgn;
        long long sum;

        Monoid() : sgn{}, sum(0) {}

        auto & operator=(const T &v) {
            sum = v * v;
            for (int i = 0; i < 55; i++) sgn[i] = popcount((unsigned) v & masks[i]) & 1 ? -1 : 1;
            return *this;
        }

        auto & operator+=(const U &v) {
            for (int i : indices[v]) {
                sum += (long long) sgn[i] * delta[i];
                sgn[i] = -sgn[i];
            }

            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            for (int i = 0; i < 55; i++) sgn[i] = ml.sgn[i] + mr.sgn[i];
            sum = ml.sum + mr.sum;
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
        if (i < size) lazy[i] ^= v;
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

    RURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), h(__lg(size)), ST(2 * size), lazy(size, 0) {
        int m = 1 << 10;
        vector<int> f(m);
        for (int i = 0; i < m; i++) f[i] = i * i;
        fast_walsh_hadamard_transform(m, f);

        indices.assign(m, {});
        for (int mask = 1, i = 0; mask < m; mask++)
            if (f[mask]) {
                masks[i] = mask;
                delta[i] = -f[mask] / (m / 2);
                for (int v = 0; v < m; v++)
                    if (popcount((unsigned) v & mask) & 1) indices[v].emplace_back(i);
                i++;
            }
    }

    template <template <typename...> typename Container, typename... Args>
    RURQSegmentTree(int n, const Container<T, Args...> &a) : RURQSegmentTree(n) {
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

    RURQSegmentTree st(n, a);
    while (q--) {
        int type, l, r;
        cin >> type >> l >> r;

        if (type == 1) {
            int x;
            cin >> x;

            st.range_update(l - 1, r, x);
        } else cout << st.range_query(l - 1, r).sum << "\n";
    }
}
