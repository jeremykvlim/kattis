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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    int xl = -1e9, xr = 1e9;
    vector<int> x(n);
    vector<pair<int, int>> points(n + 1, {0, 0});
    for (int i = 0; i < n; i++) {
        cin >> x[i];

        xl = min(xl, x[i]);
        xr = max(xr, x[i]);
        points[i + 1] = {x[i], i + 1};
    }
    sort(points.begin(), points.end());

    vector<int> kth_dist(n + 1, 1e9), rank(n);
    for (int i = 0; i <= n; i++)
        if (points[i].second) rank[points[i].second - 1] = i;

    HierarchicalBitset bs1(n + 1);
    for (int i = n - 1; ~i; i--) {
        int count = 0, kth = INT_MAX;
        for (int l = bs1.find_prev(rank[i]), r = bs1.ceil(rank[i]); count < k; count++) {
            auto left = x[i] - (l < 0 ? xl - 1 : points[l].first), right = (r > n ? xr + 1 : points[r].first) - x[i];
            if (left <= right) {
                if (l < 0) break;
                kth = left;
                l = bs1.find_prev(l);
            } else {
                if (r > n) break;
                kth = right;
                r = bs1.find_next(r);
            }
        }
        if (count == k) kth_dist[i + 1] = kth;
        bs1.insert(rank[i]);
    }

    auto index = [&](int b, int v) -> int {
        return b * (n + 1) + v;
    };
    int zoom = __lg(xr - xl + 1) + 1;
    vector<int> l(n + 1), r(n + 1), adj_list(zoom * (n + 1) * k, 0);
    for (int b = 0; b < zoom; b++) {
        int radius = 1 << b, left = 0, right = 0;
        for (auto [xi, i] : points)
            if (i) {
                while (left <= n && points[left].first < xi - radius) left++;
                while (right <= n && points[right].first <= xi + radius) right++;
                l[i] = left;
                r[i] = right;
            }

        vector<int> remaining(n + 1, k);
        HierarchicalBitset bs2(n + 1, true);
        for (int i = n; i; i--)
            if (l[i] < r[i])
                for (int j = bs2.ceil(l[i]); j < r[i]; j = bs2.find_next(j))
                    if (remaining[j]) {
                        adj_list[index(b, points[j].second) * k + k - remaining[j]] = i;
                        if (!--remaining[j]) bs2.erase(j);
                    }
    }

    vector<int> dist(zoom * (n + 1), -1), ops(n + 1, 1e9);
    dist[index(0, 0)] = 0;
    queue<pair<int, int>> q;
    q.emplace(0, 0);
    while (!q.empty()) {
        auto [b, v] = q.front();
        q.pop();

        int d = dist[index(b, v)];
        if (v) ops[v] = min(ops[v], d + max(b - (kth_dist[v] <= 1 ? -1 : __lg(kth_dist[v] - 1)), 0));

        if (b + 1 < zoom && !~dist[index(b + 1, v)]) {
            dist[index(b + 1, v)] = d + 1;
            q.emplace(b + 1, v);
        }

        if (b && !~dist[index(b - 1, v)]) {
            dist[index(b - 1, v)] = d + 1;
            q.emplace(b - 1, v);
        }

        int t = index(b, v) * k;
        for (int i = 0; i < k; i++) {
            int u = adj_list[t + i];
            if (!u || u == v) continue;
            if (!~dist[index(b, u)]) {
                dist[index(b, u)] = d + 1;
                q.emplace(b, u);
            }
        }
    }

    for (int i = 1; i <= n; i++) cout << (ops[i] == 1e9 ? -1 : ops[i]) << "\n";
}