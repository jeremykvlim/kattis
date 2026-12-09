#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int k = bit_ceil((unsigned) m), v = n + m + 1;
    vector<int> slots(k);
    iota(slots.begin(), slots.begin() + n, 1);
    for (int i = m; i < k; i++) slots[i] = v++;

    vector<pair<int, int>> pipes;
    for (int h = 1; h < k; h <<= 1)
        for (int l = 0; l < k; l += 2 * h) {
            int r = l + 2 * h;
            if (!(l < n && n < r) && !(l < m && m < r)) continue;
            for (int i = l; i < l + h; i++) {
                int u = v++;
                if (slots[i]) pipes.emplace_back(slots[i], u);
                if (slots[i + h]) pipes.emplace_back(slots[i + h], u);
                slots[i] = slots[i + h] = u;
            }
        }
    for (int i = 0; i < k; i++) pipes.emplace_back(slots[i], i + n + 1);
    cout << v - 1 << " " << pipes.size() << "\n";
    for (auto [a, b] : pipes) cout << a << " " << b << "\n";
}