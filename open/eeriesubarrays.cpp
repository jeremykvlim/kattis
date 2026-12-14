#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int size = ceil(sqrt(n)), blocks = (n + size - 1) / size;
    vector<int> indices(n + 1), a(n);
    vector<vector<int>> freq(blocks, vector<int>(2 * size + 1, 0));
    for (int i = 0; i < n; i++) {
        int pi;
        cin >> pi;

        indices[pi] = i;
        int b = i / size;
        a[i] = i % size + 1;
        freq[b][size + a[i]]++;
    }

    auto scary = 0LL;
    for (int pi = 1; pi <= n; pi++) {
        int i = indices[pi], b = i / size, r = min(n, (b + 1) * size), temp = a[i], target = temp - a[r - 1];
        for (; i < r; i++) {
            int k = a[i];
            scary += k == temp;
            freq[b][size + k]--;
            freq[b][size + k - 2]++;
            a[i] = k - 2;
        }

        for (b++; b < blocks; b++) {
            if (0 <= target + size && target + size <= 2 * size) scary += freq[b][target + size];
            target -= a[min(n, (b + 1) * size) - 1];
        }
    }
    cout << scary;
}