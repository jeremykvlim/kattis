#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, r, c;
    cin >> n >> r >> c;

    vector<int> image((r + 2) * (c + 2));
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++) {
            int l;
            cin >> hex >> l;

            image[i * (c + 2) + j] = (l * n * n + 65534) / 65535;
        }

    for (int i = r; i; i--)
        for (int j = c; j; j--) {
            int k = i * (c + 2) + j;
            image[k] -= image[k - c - 2] + image[k - 1] - image[k - c - 3];
        }

    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++) {
            int k = i * (c + 2) + j;
            if (i > n) image[k] += image[k - n * (c + 2)];
            if (j > n) image[k] += image[k - n];
            if (i > n && j > n) image[k] -= image[k - n * (c + 3)];
        }

    int count = 0;
    queue<int> q;
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++) {
            int k = i * (c + 2) + j;
            if (image[k]) {
                count++;
                image[k] = 0;
                q.emplace(k);
                while (!q.empty()) {
                    int v = q.front();
                    q.pop();

                    for (int u : {v - c - 2, v + c + 2, v - 1, v + 1})
                        if (image[u]) {
                            image[u] = 0;
                            q.emplace(u);
                        }
                }
            }
        }
    cout << count;
}