#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> delivs(n);
    for (auto &[t, d] : delivs) cin >> t >> d;
    sort(delivs.rbegin(), delivs.rend());

    auto money = 0LL;
    int curr = 1e9;
    priority_queue<int> pq;
    auto deliver = [&](int t) {
        while (!pq.empty() && curr > t) {
            money += pq.top();
            pq.pop();
            curr--;
        }
    };

    for (auto [t, d] : delivs) {
        deliver(t);
        pq.emplace(d);
        curr = t;
    }
    deliver(0);
    cout << money;
}