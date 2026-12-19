#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2")
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    constexpr int m = 1 << 10;
    vector<vector<pair<unsigned long long, int>>> cells(m);
    for (int i = 0; i < n; i++) {
        bitset<60> bs;
        cin >> bs;

        cells[bs.to_ullong() & (m - 1)].emplace_back((bs >> 10).to_ullong(), i);
    }

    int Q;
    cin >> Q;

    vector<vector<pair<unsigned long long, int>>> queries(m);
    for (int q = 0; q < Q; q++) {
        bitset<60> bs;
        cin >> bs;

        queries[bs.to_ullong() & (m - 1)].emplace_back((bs >> 10).to_ullong(), q);
    }

    vector<unsigned long long> component_masks(50);
    vector<vector<unsigned long long>> dp(5, vector<unsigned long long>(m));
    vector<int> indices(Q);
    for (int m1 = m - 1; ~m1; m1--) {
        for (int offset = 0; offset < cells[m1].size(); offset += 64) {
            int len = min(64, (int) cells[m1].size() - offset);
            fill(component_masks.begin(), component_masks.end(), 0);
            for (int i = 0; i < len; i++)
                for (auto m2 = cells[m1][i + offset].first; m2; m2 &= m2 - 1) component_masks[countr_zero(m2)] |= 1ULL << i;

            for (int g = 0; g < 5; g++) {
                dp[g][0] = ~0ULL >> (64 - len);
                for (auto m2 = 1U; m2 < m; m2++) dp[g][m2] = dp[g][m2 & (m2 - 1)] & component_masks[10 * g + countr_zero(m2)];
            }

            for (int m2 = m1;; --m2 &= m1) {
                for (int j = queries[m2].size() - 1; ~j; j--) {
                    auto [m3, q] = queries[m2][j];
                    auto m4 = ~0ULL;
                    for (int g = 0; g < 5; g++, m3 >>= 10) m4 &= dp[g][m3 & (m - 1)];
                    if (!m4) continue;

                    if (indices[q] || (m4 & (m4 - 1))) {
                        indices[q] = -1;
                        queries[m2][j] = queries[m2].back();
                        queries[m2].pop_back();
                    } else indices[q] = cells[m1][countr_zero(m4) + offset].second + 1;
                }
                if (!m2) break;
            }
        }
    }

    for (int i : indices)
        if (!i) cout << "finns ej\n";
        else if (!~i) cout << "vet ej\n";
        else cout << i << "\n";
}