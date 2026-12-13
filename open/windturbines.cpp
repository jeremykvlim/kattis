#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct FenwickTree {
    vector<T> BIT;

    void update(int i, T v) {
        for (; i < BIT.size(); i |= i + 1) BIT[i] += v;
    }

    T prefix_sum(int i) {
        T sum = 0;
        for (; i; i &= i - 1) sum += BIT[i - 1];
        return sum;
    }

    T range_sum_query(int l, int r) {
        if (l >= r) return 0;
        return prefix_sum(r) - prefix_sum(l);
    }

    int lower_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] < k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    int upper_bound(T k) {
        int i = 0;
        for (int m = bit_floor(BIT.size()); m; m >>= 1)
            if (i + m <= BIT.size() && BIT[i + m - 1] <= k) {
                i += m;
                k -= BIT[i - 1];
            }
        return i;
    }

    void reset() {
        fill(BIT.begin(), BIT.end(), 0);
    }

    FenwickTree(int n) : BIT(n, 0) {}
    FenwickTree(const vector<T> &a) : BIT(a) {
        for (int i = 0; i < BIT.size(); i++) {
            int j = i | (i + 1);
            if (j < BIT.size()) BIT[j] += BIT[i];
        }
    }
};

struct DisjointSets {
    vector<int> sets;

    int find(int v) {
        while (sets[v] >= 0) {
            int p = sets[v];
            if (sets[p] >= 0) sets[v] = sets[p];
            v = p;
        }
        return v;
    }

    pair<int, int> unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return {u_set, -1};

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return {u_set, v_set};
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
};

template <typename T>
struct KruskalReconstructionTree {
    int n;
    vector<int> parent, depth, in, inlabel, ascendant, head;
    vector<vector<int>> adj_list;
    vector<T> weight;
    vector<pair<int, int>> tour;

    KruskalReconstructionTree(int m, vector<tuple<int, int, T>> &edges) : n(m), parent(2 * m), adj_list(2 * m), weight(2 * m, 0) {
        DisjointSets dsu(2 * m);
        vector<int> rep(2 * m);
        iota(rep.begin(), rep.end(), 0);

        for (auto [u, v, w] : edges) {
            int u_set = dsu.find(u), v_set = dsu.find(v);
            if (u_set != v_set) {
                n++;
                weight[n] = w;
                parent[rep[u_set]] = parent[rep[v_set]] = n;
                adj_list[n].emplace_back(rep[u_set]);
                adj_list[n].emplace_back(rep[v_set]);
                auto [big, small] = dsu.unite(u_set, v_set);
                rep[big] = n;
            }
        }

        auto lsb = [&](int x) {
            return x & -x;
        };

        in.resize(n + 1);
        inlabel.resize(n + 1);
        depth.resize(n + 1);
        ascendant.resize(n + 1);
        head.resize(n + 2);
        int count = 0;
        auto dfs = [&](auto &&self, int v, int prev) -> void {
            tour.emplace_back(v, prev);
            inlabel[v] = tour.size();
            in[v] = count++;

            for (int u : adj_list[v])
                if (u != prev) {
                    depth[u] = depth[v] + 1;
                    self(self, u, v);
                    head[inlabel[u]] = v;
                    if (lsb(inlabel[v]) < lsb(inlabel[u])) inlabel[v] = inlabel[u];
                }
        };
        dfs(dfs, n, n);
        for (auto [v, p] : tour) ascendant[v] = ascendant[p] | lsb(inlabel[v]);
    }

    int lca(int u, int v) {
        if (unsigned above = inlabel[u] ^ inlabel[v]; above) {
            above = (ascendant[u] & ascendant[v]) & -bit_floor(above);
            if (unsigned below = ascendant[u] ^ above; below) {
                below = bit_floor(below);
                u = head[(inlabel[u] & -below) | below];
            }
            if (unsigned below = ascendant[v] ^ above; below) {
                below = bit_floor(below);
                v = head[(inlabel[v] & -below) | below];
            }
        }

        return depth[u] < depth[v] ? u : v;
    }
};

struct HierarchicalBitset {
    int n, c;
    vector<vector<unsigned long long>> bits;

    HierarchicalBitset(int n, bool full = false) : n(n), c(0) {
        int m = n;
        do {
            m = (m >> 6) + !!(m & 63);
            bits.emplace_back(m, 0);
        } while (m > 1);
        if (full) set();
    }

    bool test(int i) const {
        return (bits[0][i >> 6] >> (i & 63)) & 1;
    }

    bool operator[](int i) const {
        return test(i);
    }

    bool insert(int i) {
        if (test(i)) return false;
        c++;
        for (auto &b : bits) {
            auto &w = b[i >> 6];
            auto temp = w;
            w |= 1ULL << (i & 63);
            if (temp) break;
            i >>= 6;
        }
        return true;
    }

    bool erase(int i) {
        if (!test(i)) return false;
        c--;
        for (auto &b : bits) {
            auto &w = b[i >> 6];
            w &= ~(1ULL << (i & 63));
            if (w) break;
            i >>= 6;
        }
        return true;
    }

    void set(int i, bool v = true) {
        if (v) insert(i);
        else erase(i);
    }

    void flip(int i) {
        set(i, !test(i));
    }

    int ceil(int i) const {
        for (int h = 0; h < bits.size() && (i >> 6) < bits[h].size(); h++) {
            auto w = bits[h][i >> 6] & (~0ULL << (i & 63));
            if (!w) {
                i = (i >> 6) + 1;
                continue;
            }

            i = (i & ~63) + countr_zero(w);
            for (int j = h - 1; ~j; j--) i = (i << 6) + countr_zero(bits[j][i]);
            return i;
        }
        return n;
    }

    int floor(int i) const {
        for (int h = 0; h < bits.size() && i >= 0; h++) {
            auto w = bits[h][i >> 6] & (~0ULL >> (63 - (i & 63)));
            if (!w) {
                i = (i >> 6) - 1;
                continue;
            }

            i = (i & ~63) + 63 - countl_zero(w);
            for (int j = h - 1; ~j; j--) i = (i << 6) + 63 - countl_zero(bits[j][i]);
            return i;
        }
        return -1;
    }

    int find_next(int i) const {
        return i >= n - 1 ? n : ceil(i + 1);
    }

    int find_prev(int i) const {
        return floor(i - 1);
    }

    int find_first() const {
        return ceil(0);
    }

    int find_last() const {
        return floor(n - 1);
    }

    int count() const {
        return c;
    }

    bool none() const {
        return !c;
    }

    bool any() const {
        return !!c;
    }

    bool any(int l, int r) const {
        return ceil(l) < r;
    }

    void clear() {
        for (auto &b : bits) fill(b.begin(), b.end(), 0ULL);
        c = 0;
    }

    void set() {
        int m = n;
        for (auto &b : bits) {
            fill(b.begin(), b.end(), ~0ULL);
            if (m & 63) b.back() = (1ULL << (m & 63)) - 1;
            m = b.size();
        }
        c = n;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, Q;
    cin >> n >> m >> Q;

    vector<tuple<int, int, int>> edges(m);
    for (auto &[u, v, c] : edges) {
        cin >> u >> v >> c;
        u++;
        v++;
    }
    sort(edges.begin(), edges.end(), [&](auto e1, auto e2) { return get<2>(e1) < get<2>(e2); });
    KruskalReconstructionTree krt(n, edges);

    auto base = 0LL;
    vector<vector<pair<int, int>>> sweep(n);
    vector<int> in(krt.n + 1), size(krt.n + 1, 1), order;
    for (int v = n + 1; v <= krt.n; v++) {
        int h = krt.adj_list[v][0], l = krt.adj_list[v][1];
        size[v] = size[h] + size[l];
        base += krt.weight[v];
    }

    for (auto [v, p] : krt.tour) {
        in[v] = order.size();
        if (v <= n) order.emplace_back(v - 1);
    }

    HierarchicalBitset bs(n);
    auto dfs = [&](auto &&self, int v, bool keep = true) -> void {
        if (v <= n) {
            if (keep) bs.insert(v - 1);
            return;
        }

        int heavy = krt.adj_list[v][0], light = krt.adj_list[v][1];
        if (size[heavy] < size[light]) swap(heavy, light);

        self(self, light, false);
        self(self, heavy, true);
        int left = in[light], right = left + size[light];
        for (int j = left; j < right; j++) {
            int o = order[j], p = bs.floor(o), q = bs.ceil(o);
            if (p >= 0) sweep[o].emplace_back(p, v);
            if (q < n) sweep[q].emplace_back(o, v);
        }

        if (keep)
            for (int j = left; j < right; j++) bs.insert(order[j]);
        else
            for (int j = in[heavy]; j < in[heavy] + size[heavy]; j++) bs.erase(order[j]);
    };
    dfs(dfs, krt.n);

    vector<vector<pair<int, int>>> queries(n);
    for (int q = 0; q < Q; q++) {
        int l, r;
        cin >> l >> r;

        queries[r].emplace_back(l, q);
    }

    vector<int> prev(krt.n + 1, -1);
    FenwickTree<long long> fw(n);
    vector<long long> cost(Q, 0);
    for (int r = 0; r < n; r++) {
        for (auto [l, i] : sweep[r]) {
            if (prev[i] >= l) continue;
            if (~prev[i]) fw.update(prev[i], -krt.weight[i]);
            prev[i] = l;
            fw.update(l, krt.weight[i]);
        }

        for (auto [l, q] : queries[r]) cost[q] = base - (fw.range_sum_query(l, n));
    }

    for (auto c : cost) cout << c << "\n";
}
