#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U>
struct RURQSegmentTree {
    struct Monoid {
        long long value;
        int i;

        Monoid() : value(LLONG_MIN), i(-1) {}

        auto & operator=(const T &v) {
            value = 0;
            i = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (~i) value += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            *this = ml.value > mr.value || mr.i == -1 ? ml : mr;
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

    int n, m;
    cin >> n >> m;

    vector<int> C(n + 1);
    vector<long long> v(n + 1);
    for (int i = 1; i <= n; i++) cin >> C[i] >> v[i];

    vector<vector<int>> indices(m + 1);
    for (int i = 1; i <= n; i++) indices[C[i]].emplace_back(i);

    vector<int> before(n + 1), after(n + 1);
    for (int c = 1; c <= m; c++) {
        stack<int> s;
        for (int i = 0; i < indices[c].size(); i++) {
            int j = indices[c][i];
            while (!s.empty() && v[indices[c][s.top()]] <= v[j]) s.pop();
            before[j] = s.empty() ? 0 : indices[c][s.top()];
            s.emplace(i);
        }
        while (!s.empty()) s.pop();
        for (int i = indices[c].size() - 1; ~i; i--) {
            int j = indices[c][i];
            while (!s.empty() && v[indices[c][s.top()]] <= v[j]) s.pop();
            after[j] = s.empty() ? n + 1 : indices[c][s.top()];
            s.emplace(i);
        }
    }
    vector<vector<int>> updates(n + 1);
    for (int i = 1; i <= n; i++) updates[before[i]].emplace_back(i);

    priority_queue<pair<int, int>> pq;
    for (int c = 1; c <= m; c++) pq.emplace(n + 1, c);
    vector<int> seen(m + 1, n + 1), end(n + 1, 0);
    for (int i = n; i; i--) {
        seen[C[i]] = i;
        pq.emplace(i, C[i]);
        while (!end[i]) {
            auto [j, cj] = pq.top();

            if (seen[cj] != j) pq.pop();
            else end[i] = j;
        }
    }

    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    RURQSegmentTree<int, long long> st(n, a);
    vector<long long> dp(n + 2, 0), base(n + 1, 0);
    vector<int> r(n + 2, -1);
    for (int i = n; i; i--) {
        dp[i] = dp[i + 1];
        for (int j : updates[i]) st.range_update(j - 1, after[j] - 1, -v[j]);
        st.range_update(i - 1, after[i] - 1, v[i]);

        auto [value, k] = st.suffix_query(end[i] - 1);
        if (dp[i] < value) {
            dp[i] = value;
            r[i] = k;
        }

        if (i > 1) {
            st.point_update(i - 2, dp[i] - base[i - 1]);
            base[i - 1] = dp[i];
        }
    }

    string s(n, 'X');
    vector<long long> temp(m + 1, 0);
    vector<int> id(m + 1, -1);
    for (int i = 1; i <= n; i++) {
        if (~r[i]) {
            auto undo1 = temp;
            auto undo2 = id;

            for (int j = i; j <= r[i]; j++) {
                int c = C[j];
                if (temp[c] < v[j]) {
                    temp[c] = v[j];
                    id[c] = j - 1;
                }
            }

            for (int c = 1; c <= m; c++) s[id[c]] = 'O';
            tie(temp, id) = tie(undo1, undo2);
            i = r[i];
        }
    }

    cout << s;
}
