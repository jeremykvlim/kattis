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

struct PURQSegmentTree {
    static inline vector<vector<int>> indices;

    struct Monoid {
        array<int, 64> count;
        int mask;

        Monoid() : count{}, mask(0) {}

        auto & operator=(const char &c) {
            mask = 1 << (c - 'a');
            count.fill(1);
            for (int m : indices[mask]) count[m] = -1;
            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            for (int m = 0; m < 64; m++) count[m] += monoid.count[m];
            for (int m : indices[mask]) count[m] -= 2 * monoid.count[m];
            mask ^= monoid.mask;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void build() {
        for (int i = n - 1; i; i--) pull(i);
    }

    void point_update(int i, const char &v) {
        for (ST[i += n] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    auto & operator[](int i) {
        return ST[i];
    }

    PURQSegmentTree(int n, const string &s) : n(n), ST(2 * n) {
        indices.assign(64, {});
        vector<int> f(64);
        for (int mask = 0; mask < 64; mask++) {
            fill(f.begin(), f.end(), 0);
            f[mask] = 1;
            fast_walsh_hadamard_transform(64, f);
            for (int m = 0; m < 64; m++)
                if (f[m] < 0) indices[mask].emplace_back(m);
        }

        for (int i = 0; i < s.size(); i++) ST[i + n] = s[i];
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;

    PURQSegmentTree st(s.size(), s);
    while (q--) {
        int t;
        cin >> t;

        if (t == 1) {
            int l, r;
            cin >> l >> r;

            auto monoid = st.range_query(l - 1, r);
            auto count = 0LL;
            for (int m = 0; m < 64; m++) count += (long long) (monoid.count[m] + 1) * (monoid.count[m] + 1);
            cout << (count / 64 - (r - l + 2)) / 2 << "\n";
        } else {
            int i;
            char x;
            cin >> i >> x;

            if (s[i - 1] == x) continue;
            s[i - 1] = x;
            st.point_update(i - 1, x);
        }
    }
}