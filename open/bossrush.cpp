#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct BottleneckTree {
    vector<int> parent;
    vector<T> weight;

    BottleneckTree(int n) : parent(n, -1), weight(n, numeric_limits<T>::max()) {}

    void rotate(int v) {
        int p = parent[v];
        swap(weight[v], weight[p]);
        parent[v] = parent[p];
        parent[p] = v;
    }

    void skip(int v) {
        int p = parent[v];
        parent[v] = parent[p];
    }

    int access(int v) {
        int root = v;
        while (~parent[v]) {
            int p = parent[v], g = parent[p];
            root = p;

            if (weight[v] <= weight[p]) rotate(v);
            else {
                if (weight[p] > weight[g]) skip(p);
                else if (weight[g] <= weight[v]) rotate(p);
                skip(v);
            }
        }
        return root;
    }

    bool connected(int u, int v) {
        if (u == v) return true;
        access(u);
        return access(v) == u;
    }

    T add(int u, int v, T w) {
        if (u == v) return w;

        if (connected(u, v)) {
            if (w < weight[u]) swap(w, weight[u]);
            return w;
        }

        parent[u] = v;
        weight[u] = w;
        return numeric_limits<T>::max();
    }

    bool remove(int u, int v, T w) {
        if (u == v || !connected(u, v) || weight[u] != w) return false;

        parent[u] = -1;
        weight[u] = numeric_limits<T>::max();
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, w, d;
    cin >> n >> w >> d;

    vector<int> f(n);
    for (int &fi : f) cin >> fi;

    int r = w % d;
    vector<int> deduped{0};
    for (int fi : f) {
        deduped.emplace_back(fi);
        deduped.emplace_back((fi + r) % d);
    }
    sort(deduped.begin(), deduped.end());
    deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());

    int m = deduped.size();
    vector<int> pos_l(n), pos_r(n);
    for (int i = 0; i < n; i++) {
        pos_l[i] = lower_bound(deduped.begin(), deduped.end(), f[i]) - deduped.begin();
        pos_r[i] = lower_bound(deduped.begin(), deduped.end(), (f[i] + r) % d) - deduped.begin();
    }

    vector<int> diff(m + 1, 0);
    auto add = [&](int l, int r) {
        if (l >= r) return;
        diff[l]++;
        diff[r]--;
    };

    if (r)
        for (int i = 0; i < n; i++) {
            if (pos_l[i] < pos_r[i]) add(pos_l[i], pos_r[i]);
            else {
                add(pos_l[i], m);
                add(0, pos_r[i]);
            }
        }

    vector<int> pref(m);
    pref[0] = diff[0];
    for (int i = 1; i < m; i++) pref[i] = pref[i - 1] + diff[i];

    BottleneckTree<long long> bt(m);
    for (int i = 0; i < n; i++) bt.add(pos_l[i], pos_r[i], -1);

    auto base = 0LL;
    for (int i = 0; i < m; i++) {
        int t = i + 1 < m ? deduped[i + 1] : d;
        base = max(base, (long long) d * (pref[i] - 1) + t);
        bt.add(i, (i + 1) % m, (long long) d * pref[i] + t);
    }

    auto bottleneck = 0LL;
    for (int v = 0; v < m; v++)
        if (~bt.parent[v]) bottleneck = max(bottleneck, bt.weight[v]);
    cout << max(base, bottleneck) + (long long) n * (w - r) - w;
}