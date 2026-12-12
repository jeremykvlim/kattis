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

    int n, P, h, F;
    cin >> n >> P >> h >> F;

    vector<int> before_AC(n, 0), before_tries(n, 0);
    vector<vector<int>> before_WA(n, vector<int>(P, 0));
    while (h--) {
        int w, p;
        string r;
        cin >> w >> p >> r;
        w--;
        p--;

        if (r == "AC") {
            before_AC[w]++;
            before_tries[w] += before_WA[w][p];
        } else before_WA[w][p]++;
    }

    vector<pair<int, int>> submissions(F);
    vector<bool> AC(F, false);
    vector<vector<int>> attempts(n, vector<int>(P, 0)), last_attempt(n, vector<int>(P, -1));
    for (int f = 0; f < F; f++) {
        int w, p;
        string r;
        cin >> w >> p >> r;
        w--;
        p--;

        submissions[f] = {w, p};
        AC[f] = r == "AC";
        attempts[w][p]++;
        last_attempt[w][p] = f;
    }

    vector<vector<int>> t(n, vector<int>(P, 0));
    for (int w = 0; w < n; w++)
        for (int p = 0; p < P; p++)
            if (attempts[w][p]) t[w][p] = before_WA[w][p] + attempts[w][p] - 1;

    auto after_AC = before_AC, after_tries = before_tries;
    for (int w = 0; w < n; w++)
        for (int p = 0; p < P; p++)
            if (attempts[w][p])
                if (~last_attempt[w][p] && AC[last_attempt[w][p]]) {
                    after_AC[w]++;
                    after_tries[w] += t[w][p];
                }

    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int w1, int w2) {
        if (after_AC[w1] != after_AC[w2]) return after_AC[w1] > after_AC[w2];
        if (after_tries[w1] != after_tries[w2]) return after_tries[w1] < after_tries[w2];
        return w1 < w2;
    });

    vector<vector<int>> ACs_by_tries(P + 1), ACs_by_order(P + 1);
    for (int i = 0; i < n; i++) {
        int w = order[i];
        ACs_by_tries[after_AC[w]].emplace_back(after_tries[w]);
        ACs_by_order[after_AC[w]].emplace_back(i);
    }

    HierarchicalBitset bs(n, true);
    vector<int> reveals(n, -1), AC_l = after_AC, AC_r = after_AC, t_l = after_tries, t_r = after_tries;
    for (int f = F - 1; ~f; f--) {
        auto [w, p] = submissions[f];
        if (last_attempt[w][p] != f) continue;

        if (AC[f]) {
            AC_l[w]--;
            t_l[w] -= t[w][p];
        } else {
            AC_r[w]++;
            t_r[w] += t[w][p];
        }
        if (AC_l[w] >= AC_r[w]) continue;

        int l = n, r = -1, a = AC_r[w];
        if (0 <= a && a <= P && !ACs_by_tries[a].empty()) {
            int i = upper_bound(ACs_by_tries[a].begin(), ACs_by_tries[a].end(), t_r[w]) - ACs_by_tries[a].begin();
            if (i < ACs_by_tries[a].size()) {
                l = min(l, ACs_by_order[a][i]);
                r = max(r, ACs_by_order[a].back());
            }
        }

        for (a = AC_l[w] + 1; a <= AC_r[w] - 1; a++)
            if (0 <= a && a <= P && !ACs_by_order[a].empty()) {
                l = min(l, ACs_by_order[a][0]);
                r = max(r, ACs_by_order[a].back());
            }

        a = AC_l[w];
        if (0 <= a && a <= P && !ACs_by_tries[a].empty()) {
            int i = upper_bound(ACs_by_tries[a].begin(), ACs_by_tries[a].end(), t_l[w]) - ACs_by_tries[a].begin();
            if (i) {
                l = min(l, ACs_by_order[a][0]);
                r = max(r, ACs_by_order[a][i - 1]);
            }
        }
        if (r == -1) continue;

        for (int i = bs.ceil(l); i <= r;) {
            if (order[i] == w) {
                i = bs.find_next(i);
                continue;
            }

            reveals[order[i]] = f;
            bs.erase(i);
            i = bs.ceil(i);
        }
    }
    for (int f : reveals) cout << f + 1 << " ";
}
