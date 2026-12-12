#include <bits/stdc++.h>
using namespace std;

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

    bool unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return false;

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return true;
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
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

    void build() {
        if (n & 63) bits[0].back() &= (1ULL << (n & 63)) - 1;

        c = 0;
        for (auto w : bits[0]) c += popcount(w);

        for (int h = 1; h < bits.size(); h++) {
            auto &b = bits[h];
            const auto &a = bits[h - 1];
            fill(b.begin(), b.end(), 0ULL);
            for (int i = 0; i < a.size(); i++)
                if (a[i]) b[i >> 6] |= 1ULL << (i & 63);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<pair<int, int>> points(n);
        for (auto &[x, y] : points) cin >> x >> y;

        bool possible = true;
        DisjointSets dsu(n);
        vector<int> hori(n), order(n), rank(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) { return points[i].second != points[j].second ? points[i].second < points[j].second : points[i].first < points[j].first; });

        int m = 0;
        for (int i = 0, j = 1; i < n; i = j++) {
            for (; j < n && points[order[i]].second == points[order[j]].second; j++);
            if ((j - i) & 1) {
                possible = false;
                break;
            }

            for (int k = i; k < j; k++) rank[order[k]] = m;
            m++;
            for (int k = i; k < j; k += 2) {
                int u = order[k], v = order[k + 1];
                hori[u] = v;
                hori[v] = u;
                dsu.unite(u, v);
            }
        }

        if (!possible) {
            cout << "NO\n";
            continue;
        }

        sort(order.begin(), order.end(), [&](int i, int j) { return points[i].first != points[j].first ? points[i].first < points[j].first : points[i].second < points[j].second; });
        HierarchicalBitset active(m);
        for (int i = 0, j = 1; i < n; i = j++) {
            for (; j < n && points[order[i]].first == points[order[j]].first; j++);
            if ((j - i) & 1) {
                possible = false;
                break;
            }

            for (int k = i; k < j; k++) {
                int v = order[k];
                if (points[order[i]].first < points[hori[v]].first) active.insert(rank[v]);
            }

            for (int k = i; k < j; k += 2) {
                int u = order[k], v = order[k + 1];
                dsu.unite(u, v);
                if (active.find_next(rank[u]) < rank[v]) {
                    possible = false;
                    break;
                }
            }
            if (!possible) break;

            for (int k = i; k < j; k++) {
                int v = order[k];
                if (points[order[i]].first > points[hori[v]].first) active.erase(rank[v]);
            }
        }
        cout << (possible && dsu.size(0) == n ? "YES\n" : "NO\n");
    }
}
