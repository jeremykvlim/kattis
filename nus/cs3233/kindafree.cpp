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

struct RURQSegmentTree {
    static inline array<int, 55> masks, delta;
    static inline vector<vector<int>> indices;

    struct Monoid {
        array<int, 55> sgn;
        long long sum;

        Monoid() : sgn{}, sum(0) {}

        auto & operator=(const int &v) {
            sum = v * v;
            for (int i = 0; i < 55; i++) sgn[i] = popcount((unsigned) v & masks[i]) & 1 ? -1 : 1;
            return *this;
        }

        auto & operator+=(const int &v) {
            for (int i : indices[v]) {
                sum += (long long) sgn[i] * delta[i];
                sgn[i] = -sgn[i];
            }

            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            for (int i = 0; i < 55; i++) sgn[i] += monoid.sgn[i];
            sum += monoid.sum;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n, h;
    vector<Monoid> ST;
    vector<int> lazy;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void build() {
        for (int i = n - 1; i; i--) pull(i);
    }

    void apply(int i, const int &v) {
        ST[i] += v;
        if (i < n) lazy[i] ^= v;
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

    void range_update(int l, int r, const int &v) {
        l += n;
        r += n;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++, v);
            if (r & 1) apply(--r, v);
        }

        pull_up(temp_l, temp_r);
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

    auto & operator[](int i) {
        return ST[i];
    }

    RURQSegmentTree(int n, const vector<int> &a) : n(n), h(__lg(n)), ST(2 * n), lazy(n, 0) {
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

        for (int i = 0; i < a.size(); i++) ST[i + n] = a[i];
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

    RURQSegmentTree st(bit_ceil((unsigned) n), a);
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