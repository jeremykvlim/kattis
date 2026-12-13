#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c;
    cin >> n >> c;

    int bits = 0;
    vector<int> dp1(31, 1e9), dp2(31, 1e9);
    for (int i = 0, prev = 0; i < n; i++) {
        int x;
        cin >> x;

        int diff = x - prev, w1 = bit_width((unsigned) x), w2 = diff ? bit_width((unsigned) (diff < 0 ? ~diff : diff)) + 1 : 0, cost = bits + c;
        bits = 1e9;
        
        fill(dp1.begin(), dp1.begin() + w1, 1e9);
        for (int w = w1; w <= 30; w++) {
            dp1[w] = min(dp1[w], cost) + w;
            bits = min(bits, dp1[w]);
        }

        fill(dp2.begin(), dp2.begin() + w2, 1e9);
        for (int w = w2; w <= 30; w++) {
            dp2[w] = min(dp2[w], cost) + w;
            bits = min(bits, dp2[w]);
        }
        prev = x;
    }
    cout << bits;
}