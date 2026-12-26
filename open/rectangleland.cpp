#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U = int>
struct RURQSegmentTree {
    struct Monoid {
        U value;
        T freq;

        Monoid() : value(INT_MIN), freq(0) {}

        auto & operator=(const T &v) {
            value = 0;
            freq = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (value != INT_MIN) value += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = max(ml.value, mr.value);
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c;
    cin >> c;

    while (c--) {
        int n;
        cin >> n;

        vector<array<int, 4>> sweep;
        vector<int> ys;
        while (n--) {
            int x1, y1, x2, y2, s;
            cin >> x1 >> y1 >> x2 >> y2 >> s;

            if (x1 == x2 || y1 == y2) continue;
            sweep.push_back({x1, y1, y2, s});
            sweep.push_back({x2, y1, y2, -s});
            ys.emplace_back(y1);
            ys.emplace_back(y2);
        }

        if (sweep.empty()) {
            cout << "0 0\n";
            continue;
        }

        sort(sweep.begin(), sweep.end());
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        vector<long long> diff(ys.size() - 1);
        for (int i = 0; i < ys.size() - 1; i++) diff[i] = ys[i + 1] - ys[i];

        RURQSegmentTree st(diff.size(), diff);
        long long coverage = 0, area = 0;
        for (int i = 0; i < sweep.size();) {
            int x = sweep[i][0];

            auto search = [&](int y) {
                return lower_bound(ys.begin(), ys.end(), y) - ys.begin();
            };
            for (; i < sweep.size() && sweep[i][0] == x; i++) st.range_update(search(sweep[i][1]), search(sweep[i][2]), sweep[i][3]);

            if (coverage < st.root_query().value) {
                coverage = st.root_query().value;
                area = 0;
            }
            if (coverage == st.root_query().value && i < sweep.size()) area += (sweep[i][0] - x) * st.root_query().freq;
        }
        cout << coverage << " " << area << "\n";
    }
}
