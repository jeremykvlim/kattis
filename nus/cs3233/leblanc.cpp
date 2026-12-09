#include <bits/stdc++.h>
using namespace std;

struct RURQSegmentTree {
    struct Monoid {
        long long value;
        bool reduce, valid;

        Monoid() : value(0), reduce(false), valid(false) {}

        auto & operator+=(const long long &v) {
            if (valid) value += v;
            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            if (!valid) *this = monoid;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n, h;
    vector<Monoid> ST;
    vector<long long> lazy1;
    vector<bool> lazy2;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void apply(int i, const long long &v) {
        ST[i] += v;
        if (i < n) lazy1[i] += v;
    }

    void apply(int i) {
        ST[i].value = 0;
        ST[i].reduce = ST[i].valid = true;
        if (i < n) {
            lazy2[i] = true;
            lazy1[i] = 0;
        }
    }

    void push(int i) {
        if (lazy2[i]) {
            apply(i << 1);
            apply(i << 1 | 1);
            lazy2[i] = false;
        }

        if (lazy1[i]) {
            apply(i << 1, lazy1[i]);
            apply(i << 1 | 1, lazy1[i]);
            lazy1[i] = 0;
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

    void range_update(int l, int r) {
        l += n;
        r += n;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++);
            if (r & 1) apply(--r);
        }

        pull_up(temp_l, temp_r);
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

    RURQSegmentTree(int n) : n(n), h(__lg(n)), ST(2 * n), lazy1(n, 0), lazy2(n, false) {}
};

template <typename T>
struct FenwickTree {
    vector<T> BIT;

    void update(int i, T v) {
        for (; i && i < BIT.size(); i += i & -i) BIT[i] += v;
    }

    T pref_sum(int i) {
        T sum = 0;
        for (; i; i &= i - 1) sum += BIT[i];
        return sum;
    }

    T range_sum_query(int l, int r) {
        if (l >= r) return 0;
        return pref_sum(r) - pref_sum(l);
    }

    FenwickTree(int n) : BIT(n, 0) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    long long p;
    cin >> n >> q >> p;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    FenwickTree<long long> fw(n + 2);
    RURQSegmentTree st(bit_ceil((unsigned) n));
    while (q--) {
        int op;
        cin >> op;

        if (op == 1) {
            int l, r, x;
            cin >> l >> r >> x;

            fw.update(l, x);
            fw.update(r + 1, -x);
            st.range_update(l - 1, r, x);
        } else if (op == 2) {
            int l, r;
            cin >> l >> r;

            st.range_update(l - 1, r);
        } else {
            int i;
            cin >> i;

            auto level = fw.pref_sum(i) + a[i];
            auto [value, reduce, _] = st.range_query(i - 1, i);
            if (reduce) level = (level - value) % p + value;
            cout << level << "\n";
        }
    }
}
