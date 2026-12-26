#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] += v;
    }

    T prefix_sum(int i) {
        T sum = 0;
        for (; i; i &= i - 1) sum += BIT[i - 1];
        return sum;
    }

    T range_sum_query(int l, int r) {
        if (l >= r) return 0;
        return prefix_sum(r) - prefix_sum(l);
    }

    int lower_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] < k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    int upper_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] <= k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), 0);
    }

    FenwickTree(int n) : BIT(n, 0) {}
    FenwickTree(const vector<T> &a) : BIT(a) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] += BIT[i];
        }
    }
};

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        T value;

        Monoid() : value(numeric_limits<T>::lowest()) {}

        auto & operator=(const T &v) {
            value = v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = max(ml.value, mr.value);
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
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void point_update(int i, const T &v) {
        i += size;
        for (ST[i] = v; i > 1; i >>= 1) pull(i >> 1);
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

    PURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}

    template <template <typename...> typename Container, typename... Args>
    PURQSegmentTree(int n, const Container<T, Args...> &a) : PURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, T, q;
    cin >> n >> T >> q;

    vector<int> countries(T), sizes(T), islands(n, 0);
    for (int i = 0; i < T; i++) {
        cin >> countries[i] >> sizes[i];

        islands[--countries[i]]++;
    }

    vector<tuple<char, int, int>> queries(q);
    for (auto &[t, i, s] : queries) {
        cin >> t >> i;

        if (t == '=') {
            cin >> s;
            i--;
        }
    }

    vector<int> countries_big, indices_big(n, -1);
    for (int c = 0; c < n; c++)
        if (islands[c] > 1e3) {
            countries_big.emplace_back(c);
            indices_big[c] = countries_big.size() - 1;
        }

    vector<vector<int>> big(countries_big.size()), small(n);
    for (int i = 0; i < T; i++) {
        int c = countries[i];
        if (~indices_big[c]) big[indices_big[c]].emplace_back(sizes[i]);
        else small[c].emplace_back(sizes[i]);
    }

    for (auto [t, i, s] : queries)
        if (t == '=' && ~indices_big[countries[i]]) big[indices_big[countries[i]]].emplace_back(s);

    vector<vector<int>> freqs;
    for (auto &s : big) {
        sort(s.begin(), s.end());
        s.erase(unique(s.begin(), s.end()), s.end());
        freqs.emplace_back(s.size(), 0);
    }

    for (int i = 0; i < T; i++)
        if (~indices_big[countries[i]]) {
            int j = indices_big[countries[i]], k = lower_bound(big[j].begin(), big[j].end(), sizes[i]) - big[j].begin();
            freqs[j][k]++;
        }

    vector<FenwickTree<int>> fws;
    for (auto &f : freqs) fws.emplace_back(f);

    vector<vector<int>> countries_small(1e3 + 1), indices_small(n);
    for (int c = 0; c < n; c++)
        if (!~indices_big[c]) {
            sort(small[c].begin(), small[c].end());
            indices_small[c].resize(small[c].size() + 1);
            for (int k = 1; k <= small[c].size(); k++) {
                countries_small[k].emplace_back(c);
                indices_small[c][k] = countries_small[k].size() - 1;
            }
        }

    vector<PURQSegmentTree<int>> sts;
    for (int k = 0; k <= 1e3; k++) {
        vector<int> a;
        for (int c : countries_small[k]) a.emplace_back(small[c][small[c].size() - k]);
        sts.emplace_back(a.size(), a);
    }

    for (auto [t, i, s] : queries)
        if (t == '=') {
            if (sizes[i] == s) continue;

            int c = countries[i];
            if (~indices_big[c]) {
                int j = indices_big[c];
                fws[j].update(lower_bound(big[j].begin(), big[j].end(), sizes[i]) - big[j].begin(), -1);
                fws[j].update(lower_bound(big[j].begin(), big[j].end(), s) - big[j].begin(), 1);
            } else {
                int prev = lower_bound(small[c].begin(), small[c].end(), sizes[i]) - small[c].begin();
                small[c].erase(small[c].begin() + prev);
                int next = lower_bound(small[c].begin(), small[c].end(), s) - small[c].begin();
                small[c].insert(small[c].begin() + next, s);
                for (int j = min(prev, next); j <= max(prev, next); j++) {
                    int k = small[c].size() - j;
                    sts[k].point_update(indices_small[c][k], small[c][j]);
                }
            }
            sizes[i] = s;
        } else {
            int l = 0, r = 1e3 + 1, m;
            while (l + 1 < r) {
                m = l + (r - l) / 2;

                if (sts[m].root_query().value >= i) l = m;
                else r = m;
            }

            int country = n - 1;
            if (l) {
                int j = sts[l].min_left(sts[l].n, [&](const auto &m) { return m.value < i; }).first - 1;
                country = countries_small[l][j];
            }
            for (int j = 0; j < countries_big.size(); j++) {
                int k = fws[j].range_sum_query(lower_bound(big[j].begin(), big[j].end(), i) - big[j].begin(), big[j].size());
                if (l < k || (l == k && country < countries_big[j])) {
                    l = k;
                    country = countries_big[j];
                }
            }
            cout << country + 1 << "\n";
        }
}
