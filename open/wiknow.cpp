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

    int n;
    cin >> n;

    vector<int> s(n), first(n + 1, -1), prev(n + 1, -1), next(n, -1);
    for (int i = 0; i < n; i++) {
        cin >> s[i];

        if (first[s[i]] == -1) first[s[i]] = i;
        else next[prev[s[i]]] = i;

        prev[s[i]] = i;
    }

    FenwickTree<int> fw(n);
    int a = INT_MAX;
    for (int i = n - 1; ~i; i--)
        if (next[i] != -1) {
            if (fw.prefix_sum(next[i])) a = min(a, s[i]);

            fw.update(i, 1);
            fw.update(next[i], -1);
        }

    if (a == INT_MAX) {
        cout << -1;
        exit(0);
    }

    int b = INT_MAX, count = 1;
    vector<int> pref(n + 1, 0);
    for (int i = first[a]; i < n; i++) {
        if (s[i] == a) {
            count++;
            continue;
        }

        if (pref[s[i]] && pref[s[i]] != count) b = min(b, s[i]);
        pref[s[i]] = count;
    }

    cout << a << " " << b;
}
