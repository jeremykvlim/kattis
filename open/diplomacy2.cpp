#include <bits/stdc++.h>
using namespace std;

struct PURQSegmentTree {
    struct Monoid {
        int value, count;

        Monoid() : value(0), count(0) {}

        auto & operator=(const pair<int, int> &v) {
            value = (v.first & 1) * v.second;
            count = v.first;
            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            value = (monoid.count & 1 ? -value : value) + monoid.value;
            count += monoid.count;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void point_update(int i, const pair<int, int> &v) {
        for (ST[i += n] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    auto & operator[](int i) {
        return ST[i];
    }

    PURQSegmentTree(int n) : n(n), ST(2 * n) {}
};

template <typename T>
struct BottleneckTree {
    vector<int> parent, size;
    vector<pair<T, int>> weight;

    BottleneckTree(int n) : parent(n, -1), size(n, 1), weight(n, {numeric_limits<T>::max(), -1}) {}

    void rotate(int v) {
        int p = parent[v];
        size[p] -= size[v];
        size[v] += size[p];
        swap(weight[v], weight[p]);
        parent[v] = parent[p];
        parent[p] = v;
    }

    void skip(int v) {
        int p = parent[v];
        size[p] -= size[v];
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

    int add(int u, int v, pair<T, int> w) {
        if (u == v) return w.second;

        if (connected(u, v)) {
            if (w < weight[u]) swap(w, weight[u]);
            return w.second;
        }

        parent[u] = v;
        weight[u] = w;
        size[v] += size[u];
        return -1;
    }

    bool remove(int u, int v, pair<T, int> w) {
        if (u == v || !connected(u, v) || weight[u] != w) return false;

        parent[u] = -1;
        weight[u] = {numeric_limits<T>::max(), -1};
        size[v] -= size[u];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> delta(n + 1, 0);
    PURQSegmentTree st(bit_ceil((unsigned) n + 1));
    auto update = [&](int size, int d) {
        st.point_update(size, {delta[size] += d, size});
    };
    update(1, n);

    int e = 0;
    vector<array<int, 3>> edges(q, {-1, -1, 0});
    vector<int> state(q + 1, 0);
    priority_queue<pair<int, int>> pq;
    BottleneckTree<int> bt(n + 1);
    while (q--) {
        char c;
        cin >> c;

        if (c == 'a') {
            int u, v, p;
            cin >> u >> v >> p;

            edges[e] = {u, v, p};
            state[e] = 1;

            int i = bt.add(u, v, {p, e});
            pq.emplace(p, e);
            if (!~i) {
                int su = bt.size[u], sv = bt.size[v] - su;
                update(su, -1);
                update(sv, -1);
                update(su + sv, 1);
                state[e] = 2;
            } else if (i == e) state[e] = 1;
            else {
                state[i] = 1;
                state[e] = 2;
            }
            e++;
        } else if (c == 'r') {
            while (!pq.empty() && !state[pq.top().second]) pq.pop();
            if (pq.empty()) continue;

            int i = pq.top().second;
            pq.pop();
            if (!state[i]) continue;

            int s = state[i];
            state[i] = 0;
            if (s != 2) continue;

            auto [u, v, p] = edges[i];
            if (!bt.remove(u, v, {p, i})) continue;
            int su = bt.size[u], sv = bt.size[v];
            update(su + sv, -1);
            update(su, 1);
            update(sv, 1);
        } else cout << st[1].value << "\n" << flush;
    }
}