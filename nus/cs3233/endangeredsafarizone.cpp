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
    vector<array<int, 4>> queries;

    QueryDecomposition(int n, const vector<array<int, 4>> &queries) : size(cbrt(n) * cbrt(n)), queries(queries) {}

    vector<int> mo(vector<int> a, const vector<array<int, 3>> &updates, int k) {
        int Q = queries.size();
        vector<int> answers(Q), freq(a.size() + 1, 0);
        vector<unsigned long long> hilbert_order(Q);
        for (int q = 0; q < Q; q++) {
            auto [l, r, t, i] = queries[q];
            hilbert_order[q] = hilbert_index(l, r, t);
        }
        vector<int> order(Q);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) { return hilbert_order[i] < hilbert_order[j]; });

        int L = 0, R = -1, T = 0, ans = 0;

        auto update = [&](int i) {
            auto [A, B, prev] = updates[i];
            if (L <= A && A <= R) {
                int p = a[A];
                if (freq[p] == 1) ans--;
                freq[p]--;
                if (freq[p] == k) ans++;
                p = B;
                if (!freq[p]) ans++;
                freq[p]++;
                if (freq[p] == k + 1) ans--;
            }
            a[A] = B;
        };

        auto revert = [&](int i) {
            auto [A, B, prev] = updates[i];
            if (L <= A && A <= R) {
                int p = a[A];
                if (freq[p] == 1) ans--;
                freq[p]--;
                if (freq[p] == k) ans++;
                p = prev;
                if (!freq[p]) ans++;
                freq[p]++;
                if (freq[p] == k + 1) ans--;
            }
            a[A] = prev;
        };

        auto add = [&](int i) {
            int p = a[i];
            if (!freq[p]) ans++;
            freq[p]++;
            if (freq[p] == k + 1) ans--;
        };

        auto remove = [&](int i) {
            int p = a[i];
            if (freq[p] == k + 1) ans++;
            freq[p]--;
            if (!freq[p]) ans--;
        };

        for (int q : order) {
            auto [l, r, t, i] = queries[q];
            while (T < t) update(T++);
            while (T > t) revert(--T);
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

    vector<int> p(n);
    for (int &pi : p) {
        cin >> pi;
        pi--;
    }

    auto temp = p;
    vector<array<int, 4>> queries;
    vector<array<int, 3>> updates;
    while (m--) {
        int q, a, b;
        cin >> q >> a >> b;
        a--;
        b--;

        if (q == 1) {
            updates.push_back({a, b, temp[a]});
            temp[a] = b;
        } else queries.push_back({a, b, (int) updates.size(), (int) queries.size()});
    }

    QueryDecomposition qd(n, queries);
    for (int count : qd.mo(p, updates, k)) cout << count << "\n";
}
