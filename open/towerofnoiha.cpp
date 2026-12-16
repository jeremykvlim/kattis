#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    bitset<200000> k;
    cin >> n >> k;

    int src = 1, dest = 3, spare = 2;
    vector<int> disk(n);
    for (int i = 0, s = src, t = dest, u = spare; i < n; i++) {
        disk[i] = k[n - 1 - i] ? t : s;
        swap(u, k[n - 1 - i] ? s : t);
    }

    bitset<200001> moves(0);
    auto add = [&](int i) {
        for (; moves[i]; i++) moves[i] = false;
        moves[i] = true;
    };

    auto move = [&](const auto &d, int target) {
        for (int i = d.size() - 1; int rod : d) {
            if (rod != target) {
                add(i);
                target = 6 - rod - target;
            }
            i--;
        }
    };

    int l = find(disk.begin(), disk.end(), src) - disk.begin();
    if (find(disk.begin() + l, disk.end(), dest) == disk.end()) replace(disk.begin(), disk.end(), src, dest);
    else {
        int j = -1, parity = 0;
        for (int i = 0; i < l; i++)
            if (disk[i] == spare) {
                j = i;
                parity ^= 1;
            }

        vector<int> temp;
        for (int i = l + 1; i < n; i++)
            if (disk[i] != dest) temp.emplace_back(disk[i] == src ? dest : spare);

        bool extra = ~j && !parity;
        int target = 1 + extra;
        if (!~j) target = 1 + ((find(temp.begin(), temp.end(), spare) - temp.begin()) & 1);

        move(temp, extra ? dest : dest - target);
        if (extra) {
            disk[j] = src;
            add(temp.size());
        }

        add(0);
        disk[l] = target;
        for (int i = l + 1; i < n; i++)
            if (disk[i] != dest) disk[i] = dest - target;
    }

    move(disk, dest);
    auto s = moves.to_string();
    cout << (moves.none() ? "0" : s.substr(s.find('1')));
}