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

    int t, n;
    cin >> t >> n;

    vector<pair<int, int>> modes(t);
    for (auto &[dmin, a] : modes) cin >> dmin >> a;
    sort(modes.begin(), modes.end(), [&](auto p1, auto p2) { return p1.first != p2.first ? p1.first < p2.first : p1.second > p2.second; });

    vector<pair<int, int>> candidates;
    for (auto [dmin, a] : modes)
        if (candidates.empty() || candidates.back().second < a) candidates.emplace_back(dmin, a);

    int max_degree = 360000;
    auto normalize = [&](int x) {
        return (x + max_degree) % max_degree;
    };
    vector<long long> pref(n, 0);
    vector<int> angle(n - 1, 0);
    for (int i = 0; i < n - 1; i++) {
        int d, h;
        cin >> d >> h;

        pref[i + 1] = pref[i] + d;
        if (i) angle[i] = normalize(angle[i - 1] + h);
    }

    int k = candidates.size();
    vector<vector<int>> right(k, vector<int>(n - 1, 0));
    vector<int> count(max_degree, 0);
    HierarchicalBitset bs(max_degree);
    for (int i = 0; i < k; i++) {
        int d = max_degree - candidates[i].second, valid = 0;
        auto dist = [&](int x) {
            return (x + max_degree - 1) % max_degree + 1;
        };

        auto add = [&](int a) {
            if (count[a]++) return;

            if (bs.none()) {
                bs.insert(a);
                valid = 1;
                return;
            }

            int b = bs.ceil(a), c = bs.find_prev(a);
            if (b == max_degree) b = bs.find_first();
            if (c < 0) c = bs.find_last();
            valid -= dist(b - c) >= d;
            valid += dist(a - c) >= d;
            valid += dist(b - a) >= d;
            bs.insert(a);
        };

        auto remove = [&](int a) {
            if (--count[a]) return;

            if (bs.count() == 1) {
                bs.erase(a);
                valid = 0;
                return;
            }

            int b = bs.find_next(a), c = bs.find_prev(a);
            if (b == max_degree) b = bs.find_first();
            if (c < 0) c = bs.find_last();
            valid -= dist(a - c) >= d;
            valid -= dist(b - a) >= d;
            valid += dist(b - c) >= d;
            bs.erase(a);
        };

        for (int l = 0, r = 0; l < n - 1; l++) {
            for (; r < n - 1; r++) {
                add(angle[r]);
                if (!valid) {
                    remove(angle[r]);
                    break;
                }
            }

            right[i][l] = r + 1;
            remove(angle[l]);
        }
    }

    vector<int> dp(n, n), left(k, n);
    vector<deque<int>> dqs(k);
    dp[n - 1] = 0;
    for (int l = n - 2; ~l; l--)
        for (int i = 0; i < k; i++) {
            int r = right[i][l];

            while (!dqs[i].empty() && dqs[i].front() >= r) dqs[i].pop_front();
            while (left[i] - 1 > l && pref[left[i] - 1] - pref[l] >= candidates[i].first) {
                int j = --left[i];
                if (j >= r || dp[j] == n) continue;

                while (!dqs[i].empty() && dp[dqs[i].back()] >= dp[j]) dqs[i].pop_back();
                dqs[i].emplace_back(j);
            }

            if (!dqs[i].empty()) dp[l] = min(dp[l], dp[dqs[i].front()] + 1);
        }

    if (dp[0] == n) cout << "IMPOSSIBLE";
    else cout << dp[0];
}
