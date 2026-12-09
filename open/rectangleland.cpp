#include <bits/stdc++.h>
using namespace std;

struct RURQSegmentTree {
    struct Monoid {
        long long value, freq;

        Monoid() : value(0), freq(0) {}

        auto & operator=(const int &v) {
            freq = v;
            return *this;
        }

        auto & operator+=(const int &v) {
            value += v;
            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            if (value > monoid.value) return *this;
            else if (value < monoid.value) return *this = monoid;
            else freq += monoid.freq;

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
        if (i < n) lazy[i] += v;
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
        for (int i = 0; i < a.size(); i++) ST[i + n] = a[i];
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
        vector<int> diff(bit_ceil(ys.size()), 0);
        for (int i = 0; i < ys.size() - 1; i++) diff[i] = ys[i + 1] - ys[i];

        RURQSegmentTree st(diff.size(), diff);
        long long coverage = 0, area = 0;
        for (int i = 0; i < sweep.size();) {
            int x = sweep[i][0];

            auto search = [&](int y) {
                return lower_bound(ys.begin(), ys.end(), y) - ys.begin();
            };
            for (; i < sweep.size() && sweep[i][0] == x; i++)
                st.range_update(search(sweep[i][1]), search(sweep[i][2]), sweep[i][3]);

            if (coverage < st[1].value) {
                coverage = st[1].value;
                area = 0;
            }
            if (coverage == st[1].value && i < sweep.size()) area += (sweep[i][0] - x) * st[1].freq;
        }
        cout << coverage << " " << area << "\n";
    }
}