#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;
    function<T(T, T)> f;
    T unit;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] = f(BIT[i], v);
    }

    T prefix_query(int i) {
        T v = unit;
        for (; i; i &= i - 1) v = f(v, BIT[i - 1]);
        return v;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), unit);
    }

    FenwickTree(int n, function<T(T, T)> func, T unit) : BIT(n, unit), f(move(func)), unit(unit) {}
    FenwickTree(const vector<T> &a, function<T(T, T)> func, T unit) : BIT(a), f(move(func)), unit(unit) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] = f(BIT[j], BIT[i]);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    int m = n * k;
    vector<deque<int>> indices(n + 1);
    for (int i = 0; i < m; i++) {
        int xi;
        cin >> xi;

        indices[xi].emplace_front(i);
    }

    FenwickTree<int> fw(m, [](int x, int y) { return max(x, y); }, 0);
    for (int i = 0; i < m; i++) {
        int xi;
        cin >> xi;

        for (int j : indices[xi]) fw.update(j, fw.prefix_query(j) + 1);
    }
    cout << fw.prefix_query(m);
}
