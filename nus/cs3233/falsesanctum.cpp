#include <bits/stdc++.h>
using namespace std;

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

    int n, Q;
    string s;
    cin >> n >> Q >> s;
    s = " " + s;

    auto sq = [](long long x) { return x * x; };

    FenwickTree<long long> fw(n + 1);
    set<int> boundaries{1};
    for (int i = 2, l = 1; i <= n + 1; i++)
        if (i == n + 1 || s[i] != s[i - 1]) {
            fw.update(l, sq(i - l));
            boundaries.emplace(i);
            l = i;
        }

    auto toggle = [&](int i) {
        auto it = boundaries.lower_bound(i);
        int l = *prev(it);
        if (*it == i) {
            int r = *next(it);
            fw.update(l, sq(r - l) - sq(i - l));
            fw.update(i, -sq(r - i));
            boundaries.erase(it);
        } else {
            int r = *it;
            fw.update(l, sq(i - l) - sq(r - l));
            fw.update(i, sq(r - i));
            boundaries.emplace_hint(it, i);
        }
    };

    while (Q--) {
        int q;
        cin >> q;

        if (q == 1) {
            int i;
            char c;
            cin >> i >> c;

            if (s[i] == c) continue;
            if (i > 1 && (s[i - 1] == s[i]) != (s[i - 1] == c)) toggle(i);
            if (i < n && (s[i + 1] == s[i]) != (s[i + 1] == c)) toggle(i + 1);
            s[i] = c;
        } else if (q == 2) {
            int l, r;
            cin >> l >> r;

            auto il = prev(boundaries.upper_bound(l)), ir = prev(boundaries.upper_bound(r));
            if (il == ir) cout << sq(r - l + 1) << "\n";
            else cout << fw.range_sum_query(*il, *ir - 1) + sq(*next(il) - l) + sq(r - *ir + 1) << "\n";
        }
    }
}