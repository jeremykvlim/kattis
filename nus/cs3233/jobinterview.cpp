#include <bits/stdc++.h>
using namespace std;

template <int BLOCK_SIZE = 32>
struct KineticSegmentTree {
    static inline int time, limit;
    static inline vector<long long> A;

    struct Monoid {
        int index, melt;
        long long s;

        Monoid() : index(-1), melt(INT_MAX), s(0) {}

        bool operator==(const Monoid &) const = default;

        auto & operator=(const pair<int, long long> &v) {
            tie(index, s) = v;
            return *this;
        }

        long long eval(int t) const {
            return ~index ? s + (A[t] - A[index + 1]) * (t - index) : LLONG_MAX;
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

        bool remove(const Monoid &m) {
            if (index == m.index) return false;
            return true;
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST, leaves;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
        ST[i].schedule(ST[i << 1]);
        ST[i].schedule(ST[i << 1 | 1]);
    }

    void pull_block(int k) {
        int l = k * BLOCK_SIZE, r = min(n, l + BLOCK_SIZE);
        auto &m = ST[k + size] = Monoid();
        for (int i = l; i < r; i++) m = m + leaves[i];
        for (int i = l; i < r; i++) m.schedule(leaves[i]);
    }

    void build() {
        for (int k = 0; k * BLOCK_SIZE < n; k++) pull_block(k);
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const pair<int, long long> &v) {
        leaves[i] = v;
    }

    void advance(int t, int i = 1) {
        time = t;
        if (ST[i].melt > time) return;
        if (i >= size) {
            pull_block(i - size);
            return;
        }
        advance(t, i << 1);
        advance(t, i << 1 | 1);
        pull(i);
    }

    void point_update(int i, const pair<int, long long> &v) {
        int k = i / BLOCK_SIZE + size;
        auto leaf = leaves[i], prev = ST[k];
        apply(i, v);

        auto &m = ST[k];
        if (~leaf.index && !m.remove(leaf)) pull_block(k - size);
        else {
            auto temp = m;
            m = m + leaves[i];
            m.schedule(temp);
            m.schedule(leaves[i]);
        }

        for (; k > 1 && ST[k] != prev; k >>= 1) {
            prev = ST[k >> 1];
            pull(k >> 1);
        }
    }

    Monoid & point_query(int i) {
        return leaves[i];
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (; l < r && l % BLOCK_SIZE; l++) ml = ml + leaves[l];
        for (; l < r && r % BLOCK_SIZE; r--) mr = leaves[r - 1] + mr;
        for (l = l / BLOCK_SIZE + size, r = r / BLOCK_SIZE + size; l < r; l >>= 1, r >>= 1) {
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
        Monoid monoid;
        auto scan = [&](int r) {
            for (; l < r; l++) {
                auto m = monoid + leaves[l];
                if (!valid(m)) return true;
                monoid = m;
            }
            return false;
        };
        if (scan(min(n, (l + BLOCK_SIZE - 1) / BLOCK_SIZE * BLOCK_SIZE)) || l == n) return {l, monoid};

        l = l / BLOCK_SIZE + size;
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
                l = (l - size) * BLOCK_SIZE;
                scan(n);
                return {l, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) {
        Monoid monoid;
        auto scan = [&](int l) {
            for (; l < r; r--) {
                auto m = leaves[r - 1] + monoid;
                if (!valid(m)) return true;
                monoid = m;
            }
            return false;
        };
        if (scan(r / BLOCK_SIZE * BLOCK_SIZE) || !r) return {r, monoid};

        r = r / BLOCK_SIZE + size;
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
                r = min(n, (r - size + 1) * BLOCK_SIZE);
                scan(0);
                return {r, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    KineticSegmentTree(int n, int t, const vector<int> &a) : n(n), size(bit_ceil((unsigned) (n + BLOCK_SIZE - 1) / BLOCK_SIZE)), leaves(n), ST(2 * size) {
        time = 0;
        limit = t;
        A = a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c;
    cin >> n >> c;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> s(n + 1, 0);
    KineticSegmentTree kst(n, n, a);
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