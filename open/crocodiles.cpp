#include <bits/stdc++.h>
using namespace std;

struct SplayTree {
    struct SplayNode {
        array<int, 3> family{};
        int count, base, aggregate;

        SplayNode() : family{0, 0, 0}, count(0), base(0), aggregate(0) {}
    };

    vector<SplayNode> ST;

    SplayTree(int n) : ST(n + 1) {}

    auto & operator[](int i) {
        return ST[i];
    }

    void pull(int i) {
        if (!i) return;
        auto [l, r, p] = ST[i].family;
        ST[i].count = !!ST[i].base + ST[l].count + ST[r].count;
        ST[i].aggregate = max({ST[i].base, ST[l].aggregate, ST[r].aggregate});
    }

    void splay(int i) {
        auto root = [&](int i) {
            auto [l, r, p] = ST[ST[i].family[2]].family;
            return !i || l != i && r != i;
        };

        auto child = [&](int i, int parent) { return ST[parent].family[1] == i; };

        auto rotate = [&](int i) {
            int j = ST[i].family[2], k = ST[j].family[2];
            if (!root(j)) ST[k].family[child(j, k)] = i;

            int c = child(i, j), s = ST[j].family[c] = ST[i].family[c ^ 1];
            if (s) ST[s].family[2] = j;

            ST[i].family[c ^ 1] = j;
            ST[i].family[2] = k;
            ST[j].family[2] = i;
            pull(j);
        };

        while (!root(i)) {
            int j = ST[i].family[2], k = ST[j].family[2];
            if (!root(j)) rotate(child(i, j) != child(j, k) ? i : j);
            rotate(i);
        }
        pull(i);
    }

    int subtree_min(int i) {
        while (ST[i].family[0]) i = ST[i].family[0];
        return i;
    }
};

struct RootedLinkCutTree : SplayTree {
    RootedLinkCutTree(int n) : SplayTree(n) {}

    void access(int i) {
        for (int u = 0, v = i; v; u = v, v = ST[v].family[2]) {
            splay(v);
            ST[v].family[1] = u;
            pull(v);
        }
        splay(i);
    }

    int find(int i) {
        access(i);
        i = subtree_min(i);
        splay(i);
        return i;
    }

    void link(int i, int j) {
        access(i);
        ST[i].family[2] = j;
    }

    void cut(int i) {
        access(i);
        auto &[l, r, p] = ST[i].family;
        l = ST[l].family[2] = 0;
        pull(i);
    }

    void update(int i, int j, int base) {
        link(i, j);
        ST[i].base = base;
        pull(i);
    }

    pair<int, int> query(int i, int v, int k) {
        access(i);
        k = min(k, ST[i].count);
        if (!k) return {i - 1, 0};

        int j = 0, used = 0;
        while (i) {
            int r = ST[i].family[1], c = ST[r].count;
            if (k <= c) {
                i = r;
                continue;
            }

            if (ST[r].aggregate >= v) {
                k = c;
                i = r;
                continue;
            }

            used += c;
            k -= c;
            if (ST[i].base) {
                used++;
                if (ST[i].base >= v || k == 1) {
                    j = i;
                    break;
                }
                k--;
            }
            i = ST[i].family[0];
        }
        splay(j);
        return {ST[j].base, used};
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

    int n, k;
    cin >> n >> k;

    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;

        pref[i + 1] = pref[i] + a;
    }

    vector<array<int, 2>> links(2 * n + 1, {0, 0});
    for (int v = n; v <= 2 * n; v++) links[v] = {v, v};

    HierarchicalBitset active(n);
    auto lb = [&](int x) {
        int v = active.ceil(x);
        return v == n ? -1 : v;
    };

    auto ub = [&](int x) {
        return active.floor(min(x, n - 1));
    };

    RootedLinkCutTree lct(n + 1);
    vector<int> reach(n);
    map<int, int> reach_inv;
    auto update = [&](int v, int p, bool head) {
        lct.update(v + 1, p + 1, head && p != n ? reach[p] : 0);
    };

    auto remove = [&](int v) {
        int p = ub(reach[v]);
        if (p == v) p = n;
        int prev = links[v][0], next = links[v][1], s = p + n;
        lct.cut(v + 1);
        if (next != s) lct.cut(next + 1);
        links[prev][1] = next;
        links[next][0] = prev;
        if (next != s) update(next, prev == s ? p : prev, prev == s);
    };

    auto get = [&](int p, int head) -> pair<int, int> {
        int prev = links[head][0], s = p + n, tail = links[s][0];
        lct.cut(head + 1);
        if (prev == s) links[s] = {s, s};
        else {
            links[prev][1] = s;
            links[s][0] = prev;
        }
        return {head, tail};
    };

    HierarchicalBitset inactive(n, true);
    auto activate = [&](int v) {
        inactive.erase(v);

        int u = ub(v);
        pair<int, int> chain{-1, -1};
        auto extend = [&](const pair<int, int> &c) {
            if (chain == make_pair(-1, -1)) chain = c;
            else {
                links[chain.second][1] = c.first;
                links[c.first][0] = chain.second;
                update(c.first, chain.second, false);
                chain.second = c.second;
            }
        };
        if (u >= 0) {
            if (reach[u] >= reach[v]) return;
            int t = lb(u + 1);
            auto it = reach_inv.lower_bound(v);
            if (it != reach_inv.end() && (t < 0 || it->first < t) && it->second != u) extend(get(u, it->second));
            if (reach[u] >= v && (t < 0 || reach[u] < t)) {
                remove(u);
                extend({u, u});
            }
        }

        int l = active.ceil(v), r = l;
        for (; r < n && reach[r] <= reach[v]; r = active.find_next(r));

        for (int t = l; t < r; t = active.find_next(t)) {
            int s = t + n, head = links[s][1];
            if (head != s) extend(get(t, head));
            remove(t);
            reach_inv.erase(reach[t]);
        }
        for (int t = l; t < r; t = active.ceil(t)) active.erase(t);
        active.insert(v);
        reach_inv[reach[v]] = v;

        if (chain.first >= 0) {
            int s = v + n;
            links[s] = {chain.second, chain.first};
            links[chain.first][0] = links[chain.second][1] = s;
            update(chain.first, v, true);
        }

        int p = ub(reach[v]);
        if (p == v) p = n;
        else {
            int t = lb(p + 1);
            auto it = reach_inv.upper_bound(reach[v]);
            if (it != reach_inv.end() && (t < 0 || it->first < t) && it->second != p) {
                int s = p + n, next = it->second, prev = links[next][0];
                lct.cut(next + 1);
                links[v] = {prev, next};
                links[prev][1] = links[next][0] = v;
                update(v, prev == s ? p : prev, prev == s);
                update(next, v, false);
                return;
            }
        }
        int s = p + n, prev = links[s][0];
        links[v] = {prev, s};
        links[prev][1] = links[s][0] = v;
        update(v, prev == s ? p : prev, prev == s);
    };

    vector<vector<int>> sweep(n);
    for (int i = n - 1, temp = k; ~i; i--, k = temp) {
        for (int v : sweep[i]) activate(v);

        int v = i + 1, w = i + 1;
        while (k && v < n) {
            w = inactive.ceil(w);

            int u = ub(v);
            if (v < w) {
                if (u < 0 || reach[u] <= v) break;

                v = reach[u];
                if (--k && v < w) {
                    auto [t, used] = lct.query(u + 1, w, k);
                    if (used) v = t;
                    k -= used;
                }
                if (v < w) break;
            } else {
                int t = u < 0 ? v : max(v, reach[u]);
                auto d = 2 * pref[inactive.floor(v)] - pref[i];
                if (t < n && d > pref[t + 1]) t = lower_bound(pref.begin(), pref.end(), d) - pref.begin() - 1;
                if (t == v) break;

                w = v + 1;
                v = t;
                k--;
            }
        }

        reach[i] = v;
        auto d = 2 * pref[i] - pref[v];
        if (d > 0) sweep[lower_bound(pref.begin(), pref.begin() + i, d) - pref.begin() - 1].emplace_back(i);
    }

    int count = 0;
    for (int i = 0, v = 0, u = 0; i < n; i++) {
        v = max(v, reach[i]);
        if (u == i) {
            u = v;
            count++;
        }
    }
    cout << count;
}
