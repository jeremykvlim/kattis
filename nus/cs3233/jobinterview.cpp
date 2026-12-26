#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct KineticPURQSegmentTree {
    static inline int time, limit;
    static inline vector<long long> A;

    struct Monoid {
        int index, melt;
        long long s;

        Monoid() : index(-1), melt(INT_MAX), s(0) {}

        bool operator==(const Monoid &) const = default;

        auto & operator=(const T &v) {
            tie(index, s) = v;
            return *this;
        }

        long long eval(int t) const {
            return ~index ? s + (A[t] - A[index + 1]) * (t - index) : LLONG_MAX;
        }

        bool stable(int t) const {
            return t < melt;
        }

        void schedule(const Monoid &m) {
            int r = min(limit, melt - 1);
            if (r <= time || m.eval(r) >= eval(r)) return;
            int l = time, mid;
            while (l + 1 < r) {
                mid = l + (r - l) / 2;

                if (m.eval(mid) < eval(mid)) r = mid;
                else l = mid;
            }
            melt = r;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            *this = ml.eval(time) > mr.eval(time) ? mr : ml;
            melt = min(ml.melt, mr.melt);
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
        ST[i].schedule(ST[i << 1]);
        ST[i].schedule(ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void advance(int t, int i = 1) {
        time = t;
        if (i < size && !ST[i].stable(t)) {
            advance(t, i << 1);
            advance(t, i << 1 | 1);
            pull(i);
        }
    }

    void point_update(int i, const T &v) {
        i += size;
        auto prev = ST[i];
        for (ST[i] = v; i > 1 && ST[i] != prev; i >>= 1) {
            prev = ST[i >> 1];
            pull(i >> 1);
        }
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

    KineticPURQSegmentTree(int n, int t) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {
        time = 0;
        limit = t;
    }

    template <template <typename...> typename Container, typename... Args>
    KineticPURQSegmentTree(int n, int t, const Container<T, Args...> &a) : KineticPURQSegmentTree(n, t) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }

    KineticPURQSegmentTree(int n, int t, const vector<long long> &a) : KineticPURQSegmentTree(n, t) {
        A = a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c;
    cin >> n >> c;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> s(n + 1, 0);
    KineticPURQSegmentTree<pair<int, long long>> kst(n, n, a);
    kst.point_update(0, {0, 0});
    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;

        kst.advance(i);
        s[i] = kst.root_query().eval(i) + c;
        if (i == n) break;
        kst.point_update(i, {i, s[i]});

        int b = (s[i] + k) % i + 1;
        kst.point_update(b, {~kst.point_query(b).index ? -1 : b, s[b]});
    }
    cout << s[n];
}