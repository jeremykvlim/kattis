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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int n, Q;
    cin >> s >> n >> Q;

    vector<string> words(n);
    for (auto &w : words) cin >> w;
    sort(words.begin(), words.end());

    vector<int> offset(n + 1), letters;
    for (int i = 0; i < n; i++) {
        offset[i] = letters.size();
        for (char c : words[i]) letters.emplace_back(c - 'a');
        if (words[i].size() > 10) words[i].resize(10);
    }
    offset[n] = letters.size();

    int m = s.size();
    vector<array<int, 26>> next(m + 1);
    next[m].fill(m);
    for (int i = m - 1; ~i; i--) {
        next[i] = next[i + 1];
        next[i][s[i] - 'a'] = i;
    }

    auto index = [&](int l, int r) {
        return l * (2 * m - l + 1) / 2 + r - l - 1;
    };

    vector<vector<int>> queries(m * (m + 1) / 2);
    vector<int> k(Q), r_max(m, 0);
    for (int q = 0; q < Q; q++) {
        int l, r;
        cin >> l >> r >> k[q];
        l--;

        queries[index(l, r)].emplace_back(q);
        r_max[l] = max(r_max[l], r);
    }

    vector<int> indices(Q, -1);
    vector<vector<int>> add(m + 1);
    FenwickTree<int> fw(n);
    for (int l = 0; l < m; l++) {
        if (!r_max[l]) continue;

        vector<int> undo;
        for (int i = 0; i < n; i++) {
            if (offset[i + 1] - offset[i] > r_max[l] - l) continue;

            int r = l;
            for (int j = offset[i]; j < offset[i + 1]; j++) {
                r = next[r][letters[j]] + 1;
                if (r > r_max[l]) goto skip;
            }
            if (add[r].empty()) undo.emplace_back(r);
            add[r].emplace_back(i);
            skip:;
        }

        fw.reset();
        for (int r = l + 1; r <= r_max[l]; r++) {
            for (int i : add[r]) fw.update(i, 1);

            int total = fw.prefix_sum(n);
            for (int q : queries[index(l, r)])
                if (k[q] <= total) indices[q] = fw.lower_bound(k[q]);
        }

        for (int r : undo) add[r].clear();
    }

    for (int i : indices)
        if (!~i) cout << "NO SUCH WORD\n";
        else cout << words[i] << "\n";
}
