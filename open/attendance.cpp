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

    int n, m;
    cin >> n >> m;

    vector<int> students(m), order(n);
    for (int &a : students) {
        cin >> a;
        a--;
    }
    for (int &b : order) {
        cin >> b;
        b--;
    }

    vector<bool> inspected(n);
    vector<int> inspections;
    for (int i = 0; int a : students)
        if (inspected[a]) inspections.emplace_back(a);
        else
            while (!inspected[a]) {
                inspected[order[i]] = true;
                inspections.emplace_back(order[i++]);
            }

    int k = inspections.size();
    cout << k << "\n";

    vector<vector<int>> indices(n);
    for (int i = 0; i < k; i++) indices[inspections[i]].emplace_back(i);
    for (int i = 0; i < n; i++) indices[i].emplace_back(k);

    vector<int> attend(k, 0);
    for (auto &i : indices)
        if (i.front() < k) attend[i.front()] = 1;

    FenwickTree<int> fw(attend);
    auto process = [&](int i, int value) {
        if (i < k) {
            attend[i] = value == 1;
            fw.update(i, value);
        }
    };

    for (int _ = 0, i = 0; _ < k; _++) {
        for (; !attend[i]; i++);

        int j = *upper_bound(indices[inspections[i]].begin(), indices[inspections[i]].end(), i);
        process(i, -1);
        cout << fw.prefix_sum(j) + 1 << " ";
        process(j, 1);
    }
}
