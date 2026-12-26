#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U>
struct RURQSegmentTree {
    struct Monoid {
        long long first, last, left, right;
        int begin, end;

        Monoid() : first(0), last(0), left(LLONG_MAX), right(LLONG_MAX), begin(2), end(0) {}

        auto & operator=(const T &v) {
            first = last = v;
            left = right = LLONG_MAX;
            begin = end = 0;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (begin == 2 || left == LLONG_MIN) return *this;

            first += v;
            last += v;
            if (left != LLONG_MAX) {
                left += v;
                right += v;
            }
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            if (ml.left == LLONG_MIN || mr.begin == 2) {
                *this = ml;
                return;
            }
            if (mr.left == LLONG_MIN || ml.begin == 2) {
                *this = mr;
                return;
            }

            first = ml.first;
            last = mr.last;
            int dir = (ml.last < mr.first) - (ml.last > mr.first);
            begin = ml.begin ? ml.begin : dir ? dir : mr.begin;
            end = mr.end ? mr.end : dir ? dir : ml.end;

            left = ml.left;
            right = ml.right;
            auto update = [&](long long v) {
                if (left == LLONG_MAX) left = v;
                else if (right >= v) left = LLONG_MIN;
                right = v;
            };

            if (min(ml.end, dir) < 0 && max(dir, mr.begin) > 0) update(min(ml.last, mr.first));
            if (mr.left != LLONG_MAX) {
                update(mr.left);
                right = mr.right;
            }

            if (left == LLONG_MIN) {
                *this = 0;
                left = LLONG_MIN;
            }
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> e(n);
    for (int &ei : e) cin >> ei;

    int m;
    cin >> m;

    RURQSegmentTree<int, long long> st(n, e);
    while (m--) {
        string op;
        int s, f;
        cin >> op >> s >> f;

        if (op == "update") {
            int d;
            cin >> d;

            st.range_update(s - 1, f, d);
        } else {
            auto [first, last, left, right, begin, end] = st.range_query(s - 1, f);
            auto l = begin == 1 ? first : LLONG_MIN, r = end == -1 ? last : LLONG_MAX;
            cout << ((left == LLONG_MAX ? l < r : l < left && right < r) ? "YES\n" : "NO\n");
        }
    }
}
