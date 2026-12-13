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

    int n, k;
    string s;
    cin >> n >> k >> s;

    int sum_neg = 0;
    vector<int> c(n);
    for (int &ci : c) {
        cin >> ci;

        if (ci < 0) sum_neg += ci;
    }

    if (n & 1) {
        cout << sum_neg;
        exit(0);
    }

    if (k >= n / 2 + 1) {
        cout << "?";
        exit(0);
    }

    int count1 = 0;
    vector<bool> neg(n, false);
    for (int i = 0; i < n; i++) {
        int delta = (s[i] == ')') ? c[i] : -c[i];
        if (delta < 0) {
            neg[i] = true;
            count1++;
        }
        c[i] = abs(c[i]);
    }

    vector<int> count(1002, 0), sum(1002, 0);
    for (int i = 0; i < n; i++)
        if (!neg[i]) {
            count[c[i]]++;
            sum[c[i]] += c[i];
        }

    FenwickTree<int> fw1(count), fw2(sum);
    auto add = [&](int ci, int delta) {
        fw1.update(ci, delta);
        fw2.update(ci, delta * ci);
    };

    int effort = 1e9;
    for (int i = 0, count2 = 0; i <= n; i++) {
        int moves = k + n / 2 + 1 - count1 + 2 * count2 - i - (i & 1), j = fw1.lower_bound(moves);
        effort = min(effort, sum_neg + (moves - fw1.prefix_sum(j)) * j + fw2.prefix_sum(j));
        if (i == n) break;

        if (neg[i]) {
            add(c[i], 1);
            count2++;
        } else add(c[i], -1);
    }
    cout << effort;
}
