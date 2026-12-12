#include <bits/stdc++.h>
using namespace std;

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

const long long INF = LLONG_MAX / 4;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t, a, b;
    cin >> n >> m >> s >> t >> a >> b;

    vector<int> x(s), y(t);
    for (int &xi : x) cin >> xi;
    for (int &yi : y) cin >> yi;

    vector<vector<pair<int, int>>> adj_list(n + 1);
    while (m--) {
        int u, v, d;
        cin >> u >> v >> d;

        adj_list[u].emplace_back(v, d);
        adj_list[v].emplace_back(u, d);
    }

    auto dijkstra = [&](int src) {
        vector<long long> dist(n + 1, 1e18);
        dist[src] = 0;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.emplace(0, src);
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d != dist[u]) continue;

            for (auto [v, w] : adj_list[u])
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pq.emplace(d + w, v);
                }
        }
        return dist;
    };
    auto dist_a = dijkstra(a), dist_b = dijkstra(b);

    vector<long long> e_a(s), e_b(s);
    for (int i = 0; i < s; i++) {
        e_a[i] = dist_a[x[i]];
        e_b[i] = dist_b[x[i]];
    }

    auto sum_c_b = 0LL;
    vector<long long> c_diff(t);
    for (int i = 0; i < t; i++) {
        sum_c_b += dist_b[y[i]];
        c_diff[i] = dist_a[y[i]] - dist_b[y[i]];
    }
    sort(c_diff.begin(), c_diff.end());

    vector<long long> pref(t + 1, 0);
    for (int k = 1; k <= t; k++) pref[k] = pref[k - 1] + c_diff[k - 1];

    vector<int> order(s);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return e_b[i] != e_b[j] ? e_b[i] < e_b[j] : i < j; });

    vector<long long> e_diff(s);
    for (int i = 0; i < s; i++) e_diff[i] = e_a[i] - e_b[i];

    auto sorted = [&](const vector<long long> &e) {
        auto ids = order;
        sort(ids.begin(), ids.end(), [&](int i, int j) { return e[i] != e[j] ? e[i] < e[j] : i < j; });
        return ids;
    };
    auto diff_order = sorted(e_diff), a_order = sorted(e_a);
    vector<int> diff_rank(s), a_rank(s), b_rank(s);
    for (int i = 0; i < s; i++) diff_rank[diff_order[i]] = a_rank[a_order[i]] = b_rank[order[i]] = i;

    HierarchicalBitset bs1(s), bs2(s), bs3(s);
    auto sum_e_b = 0LL, sum_e_a = 0LL;
    for (int k = 0; k < t; k++) {
        int i = order[k];
        sum_e_b += e_b[i];
        bs1.insert(diff_rank[i]);
        bs3.insert(k);
    }
    for (int k = t; k < s; k++) bs2.insert(a_rank[order[k]]);

    vector<long long> sum_e(t + 1, 0);
    sum_e[0] = sum_e_b;
    for (int l = 1; l <= t; l++) {
        int i = bs1.any() ? diff_order[bs1.find_first()] : -1, j = bs2.any() ? a_order[bs2.find_first()] : -1, k = bs3.any() ? order[bs3.find_last()] : -1;
        auto d_diff = i < 0 ? LLONG_MAX : e_diff[i], d_a = j < 0 ? LLONG_MAX : e_a[j];
        if (d_diff <= d_a - (k < 0 ? 0 : e_b[k])) {
            bs1.erase(diff_rank[i]);
            bs3.erase(b_rank[i]);
            sum_e_a += e_a[i];
            sum_e_b -= e_b[i];
        } else {
            bs2.erase(a_rank[j]);
            sum_e_a += e_a[j];
            bs3.erase(b_rank[k]);
            bs1.erase(diff_rank[k]);
            sum_e_b -= e_b[k];
            bs2.insert(a_rank[k]);
        }
        sum_e[l] = sum_e_a + sum_e_b;
    }

    auto d = LLONG_MAX;
    for (int k = 0; k <= t; k++) d = min(d, sum_e[k] + sum_c_b + pref[k]);
    cout << d;
}
