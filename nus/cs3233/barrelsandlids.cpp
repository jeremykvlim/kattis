#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int &ai : a) cin >> ai;
    for (int &bi : b) cin >> bi;

    auto a_sorted = a, b_sorted = b;
    sort(a_sorted.begin(), a_sorted.end());
    sort(b_sorted.begin(), b_sorted.end());

    int count = 0;
    vector<pair<int, int>> intervals;
    for (int i = 0; i < n; i++)
        if (a[i] == b[i]) count++;
        else if (a[i] > b[i]) intervals.emplace_back(b[i], a[i]);
    sort(intervals.begin(), intervals.end());

    multiset<int> active;
    for (int l = 0, r = 0, i = 0; l < n || r < n;) {
        int c = l == n ? b_sorted[r] : r == n ? a_sorted[l] : min(a_sorted[l], b_sorted[r]);
        for (; l < n && a_sorted[l] == c; l++);
        for (;r < n && b_sorted[r] == c; r++);

        if (l > r) {
            cout << -1;
            exit(0);
        }

        while (!active.empty() && *active.begin() <= c) active.erase(active.begin());
        for (; i < intervals.size() && intervals[i].first == c; i++, count++) active.emplace(intervals[i].second);
        for (; active.size() > r - l; count--) active.erase(prev(active.end()));
    }
    cout << count;
}