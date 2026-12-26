#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U>
struct RURQSegmentTree {
    struct Monoid {
        int value, i;

        Monoid() : value(INT_MIN), i(INT_MAX) {}

        auto & operator=(const T &v) {
            tie(value, i) = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (i != INT_MAX) value += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            *this = ml.value > mr.value || (ml.value == mr.value && ml.i < mr.i) ? ml : mr;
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
    while (cin >> n) {
        if (n == 1) {
            int _;
            cin >> _;
            cout << "0\n";
            continue;
        }

        vector<int> p(n), indices(n);
        for (int i = 0; i < n; i++) {
            cin >> p[i];

            indices[p[i]] = i;
        }

        vector<int> count(n + 1, 0);
        vector<vector<int>> intervals(n);
        for (int i = 0; i < n; i++)
            if (p[i] != i) {
                int l = min(p[i], i) + 1, r = max(p[i], i);
                intervals[l].emplace_back(r);
                count[l]++;
                count[r + 1]--;
            }

        vector<pair<int, int>> a(n);
        for (int i = 0, sum = 0; i < n; i++) a[i] = {sum += count[i], i};
        RURQSegmentTree<pair<int, int>, int> st1(n, a);
        int m = -1, cl = -1, cr = -1;
        for (int l = 0; l < n; l++) {
            for (int r : intervals[l]) st1.range_update(0, r + 1, -2);
            if (l + 1 < n) {
                auto [value, r] = st1.suffix_query(l + 1);
                int rows = a[l].first + value;
                if (m < rows || (rows == m && (cl > l || (cl == l && cr > r)))) {
                    m = rows;
                    cl = l;
                    cr = r;
                }
            }
        }
        m /= 2;

        for (int i = 0; i < n; i++) a[i] = {0, i};
        RURQSegmentTree<pair<int, int>, int> st2(n, a);
        vector<bool> dir(n, false);
        vector<array<int, 3>> edges(2 * m);
        for (int i = 0, j = 0; i < n; i++)
            if (p[i] != i) {
                int l = min(p[i], i) + 1, r = max(p[i], i);
                auto add = [&](int i) {
                    if (((p[i] < i) ^ dir[i])) st2.range_update(l, r + 1, 1);
                    else {
                        st2.range_update(0, l, 1);
                        if (r + 1 < n) st2.range_update(r + 1, n, 1);
                    }
                };
                if (cr < l || r < cl || (cl < l && r < cr)) {
                    dir[i] = p[i] > i;
                    add(i);
                } else if (l <= cl && cr <= r) {
                    dir[i] = p[i] < i;
                    add(i);
                } else if (cl <= i && i < cr) edges[j++] = {i, p[i], i};
                else edges[j++] = {p[i], i, i};
            }
        sort(edges.begin(), edges.end());

        vector<bool> invert(2 * m, false);
        auto adjust = [&](int i, int value) {
            auto [u, v, _] = edges[i];

            int l = min(u, v) + 1, r = max(u, v);
            if (((u > v) ^ invert[i])) st2.range_update(l, r + 1, value);
            else {
                st2.range_update(0, l, value);
                if (r + 1 < n) st2.range_update(r + 1, n, value);
            }
        };
        for (int i = 0; i < 2 * m; i++) {
            invert[i] = i + 1 > m;
            adjust(i, 1);
        }

        for (;;) {
            auto check = [&](int i, int j) {
                auto [u, v, _] = edges[i];

                int l = min(u, v) + 1, r = max(u, v);
                if (((u > v) ^ invert[i])) return l <= j && j <= r;
                else return j < l || r < j;
            };
            auto [value, i] = st2.root_query();
            if (value <= m) break;

            int l = 2 * m - 1, r = 0;
            while (invert[l] || !check(l, i)) l--;
            while (!invert[r] || !check(r, i)) r++;

            adjust(l, -1);
            invert[l] = true;
            adjust(l, 1);

            adjust(r, -1);
            invert[r] = false;
            adjust(r, 1);
        }

        for (int i = 0; i < 2 * m; i++) {
            auto [u, v, j] = edges[i];
            dir[j] = (v == j) ^ invert[i];
        }

        vector<array<int, 2>> lazy(n + 1, {0, 0});
        vector<int> q(n);
        iota(q.begin(), q.end(), 0);
        auto update = [&](int i, int value) {
            if (p[i] == q[i]) return;

            int l = min(p[i], q[i]) + 1, r = max(p[i], q[i]);
            if ((p[i] < q[i]) ^ dir[i]) {
                lazy[l][dir[i]] += value;
                lazy[r + 1][dir[i]] -= value;
            } else {
                lazy[0][dir[i]] += value;
                lazy[l][dir[i]] -= value;
                lazy[r + 1][dir[i]] += value;
            }
        };
        for (int i = 0; i < n; i++) update(i, 1);

        vector<array<int, 2>> pref(n + 1, {0, 0});
        cout << m << "\n";
        for (; m; m--) {
            for (int i = 0; i < n; i++) {
                pref[i][0] = (!i ? 0 : pref[i - 1][0]) + lazy[i][0];
                pref[i][1] = (!i ? 0 : pref[i - 1][1]) + lazy[i][1];
            }

            bool back = false;
            for (int i = 0; i < n; i++)
                if (pref[i][0] + pref[i][1] == m) {
                    back = pref[i][1] == m;
                    break;
                }

            auto prev = [&](int i) { return (i - 1 + n) % n; };
            auto next = [&](int i) { return (i + 1) % n; };

            vector<int> child(n);
            iota(child.begin(), child.end(), 0);

            if (back) {
                for (int i = 0; i < n; i++)
                    if (dir[i] && p[i] != q[i]) child[next(q[i])] = max(child[next(q[i])], p[i] + (next(q[i]) > p[i] ? n : 0));

                for (int i = 1; i < n; i++) child[i] = max(child[i], child[i - 1]);
                for (int i = 0; i < n; i++) child[i] = (max(child[i], child[prev(i)] - (!i ? n : 0))) % n;
            } else {
                for (int i = 0; i < n; i++)
                    if (!dir[i] && p[i] != q[i]) child[q[i]] = min(child[q[i]], next(p[i]) - (q[i] < next(p[i]) ? n : 0));

                for (int i = n - 2; ~i; i--) child[i] = min(child[i], child[i + 1]);
                for (int i = n - 1; ~i; i--) child[i] = (min(child[i], child[next(i)] + (i == n - 1 ? n : 0)) + n) % n;
            }

            vector<bool> used(n, false);
            for (int i = 0; i < n; i++)
                if (pref[i][0] + pref[i][1] == m) used[back ? child[i] : prev(child[i])] = true;

            vector<int> cols;
            for (int i = back ? 0 : n - 1; back ? i < n : ~i; back ? i++ : i--)
                if (used[i]) cols.emplace_back(indices[i]);

            string row(n, '.');
            for (int i = 0, j = q[cols[0]]; i < cols.size(); i++) {
                update(cols[i], -1);

                int temp = q[cols[i]];
                q[cols[i]] = i == cols.size() - 1 ? j : q[cols[i + 1]];

                auto [l, r] = minmax(temp, q[cols[i]]);
                if ((back ? (q[cols[i]] < temp) : (q[cols[i]] > temp)) ^ (l <= p[cols[i]] && p[cols[i]] <= r)) dir[cols[i]] = !dir[cols[i]];

                update(cols[i], 1);
                row[q[cols[i]]] = back ? '\\' : '/';
            }

            cout << row << "\n";
        }
    }
}
