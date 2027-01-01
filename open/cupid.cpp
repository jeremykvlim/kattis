#include <bits/stdc++.h>
using namespace std;

template <typename T, typename... I>
unsigned long long hilbert_index(T a, I... c) {
    auto h = 0ULL;
    T flip = 0;
    for (int b = bit_width((unsigned long long) max({a, c...})) - 1; ~b; b--) {
        T mask = (((T) 1) << b) - 1, gray = 0;
        auto step = [&](T &v) {
            T bit = (v >> b) & 1, m = (a ^ v) & mask & (bit - 1);
            a ^= m | (mask & -bit);
            v ^= m;
            h = (h << 1) | ((gray ^= bit) ^ flip);
        };
        step(a);
        (step(c), ...);
        flip ^= gray;
    }
    return h;
}

struct QueryDecomposition {
    int size;
    vector<array<int, 3>> queries;

    QueryDecomposition(int n, const vector<array<int, 3>> &queries) : size(ceil(sqrt(n))), queries(queries) {}

    vector<int> mo(const vector<int> &a, const vector<int> &b, int k) {
        int Q = queries.size();
        vector<int> answers(Q);
        vector<unsigned long long> hilbert_order(Q);
        for (int q = 0; q < Q; q++) {
            auto [l, r, i] = queries[q];
            hilbert_order[q] = hilbert_index(l, r);
        }
        vector<int> order(Q);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) { return hilbert_order[i] < hilbert_order[j]; });

        int L = 0, R = -1, ans = 0;

        vector<int> c(k, 0), d(k, 0);
        auto add = [&](int i) {
            ans -= min(c[a[i]], d[a[i]]);
            c[a[i]]++;
            ans += min(c[a[i]], d[a[i]]);
            ans -= min(c[b[i]], d[b[i]]);
            d[b[i]]++;
            ans += min(c[b[i]], d[b[i]]);
        };

        auto remove = [&](int i) {
            ans -= min(c[a[i]], d[a[i]]);
            c[a[i]]--;
            ans += min(c[a[i]], d[a[i]]);
            ans -= min(c[b[i]], d[b[i]]);
            d[b[i]]--;
            ans += min(c[b[i]], d[b[i]]);
        };

        for (int q : order) {
            auto [l, r, i] = queries[q];
            while (L > l) add(--L);
            while (R < r) add(++R);
            while (L < l) remove(L++);
            while (R > r) remove(R--);
            answers[i] = ans;
        }

        return answers;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> a(n), b(n);
    for (int &ai : a) cin >> ai;
    for (int &bi : b) cin >> bi;

    vector<array<int, 3>> queries(m);
    for (int j = 0; j < m; j++) {
        auto &[l, r, i] = queries[j];
        cin >> l >> r;

        i = j;
    }

    QueryDecomposition qd(n, queries);
    for (int couples : qd.mo(a, b, k)) cout << couples << "\n";
}
