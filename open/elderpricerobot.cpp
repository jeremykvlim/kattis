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

    int n;
    cin >> n;

    int p_max = 0;
    vector<int> p(n);
    for (int &pi : p) {
        cin >> pi;

        p_max = max(p_max, pi);
    }

    vector<int> score(n);
    FenwickTree<int> fw(p_max + 1, [](int x, int y) { return min(x, y); }, n);
    for (int i = n - 1; ~i; i--) {
        score[i] = fw.prefix_query(p[i] + 1);
        fw.update(p[i], i);
    }

    for (int i = 0; i < n; i++)
        if (score[i] == n) cout << "infinity\n";
        else cout << score[i] - i << "\n";
}