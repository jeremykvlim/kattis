#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct PURQSegmentTree {
    struct Monoid {
        int value, count;

        Monoid() : value(0), count(0) {}

        auto & operator=(const T &v) {
            value = (v.first & 1) * v.second;
            count = v.first;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = (mr.count & 1 ? -ml.value : ml.value) + mr.value;
            count = ml.count + mr.count;
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size;
    vector<Monoid> ST;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void point_update(int i, const T &v) {
        i += size;
        for (ST[i] = v; i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid & point_query(int i) {
        return ST[i + size];
    }

    Monoid range_query(int l, int r) {
        Monoid ml, mr;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) {
        return range_query(l, n);
    }

    Monoid & root_query() {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) {
        if (l == n) return {n, {}};

        l += size;

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < size) {
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return {l - size, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) {
        if (!r) return {0, {}};

        r += size;

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < size) {
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return {r + 1 - size, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    PURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), ST(2 * size) {}

    template <template <typename...> typename Container, typename... Args>
    PURQSegmentTree(int n, const Container<T, Args...> &a) : PURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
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
    PURQSegmentTree<pair<int, int>> st(n + 1);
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
        } else cout << st.root_query().value << "\n" << flush;
    }
}
