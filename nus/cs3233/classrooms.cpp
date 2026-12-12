#include <bits/stdc++.h>
using namespace std;

struct HierarchicalBitset {
    int n, c;
    vector<int> freq;
    vector<vector<unsigned long long>> bits;

    HierarchicalBitset(int n, bool full = false) : n(n), c(0), freq(n) {
        int m = n;
        do {
            m = (m >> 6) + !!(m & 63);
            bits.emplace_back(m, 0);
        } while (m > 1);
        if (full) set();
    }

    bool test(int i) const {
        return !!freq[i];
    }

    bool operator[](int i) const {
        return test(i);
    }

    int count(int i) const {
        return freq[i];
    }

    void insert(int i) {
        c++;
        if (freq[i]++) return;
        for (auto &b : bits) {
            auto &w = b[i >> 6];
            auto temp = w;
            w |= 1ULL << (i & 63);
            if (temp) break;
            i >>= 6;
        }
    }

    bool erase(int i) {
        if (!freq[i]) return false;
        c--;
        if (--freq[i]) return true;
        for (auto &b : bits) {
            auto &w = b[i >> 6];
            w &= ~(1ULL << (i & 63));
            if (w) break;
            i >>= 6;
        }
        return true;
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
        return c != 0;
    }

    bool any(int l, int r) const {
        return ceil(l) < r;
    }

    void clear() {
        fill(freq.begin(), freq.end(), 0);
        for (auto &b : bits) fill(b.begin(), b.end(), 0ULL);
        c = 0;
    }

    void set() {
        fill(freq.begin(), freq.end(), 1);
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

    int n, k;
    cin >> n >> k;

    vector<pair<int, int>> activities(n);
    for (auto &[s, f] : activities) cin >> s >> f;
    sort(activities.begin(), activities.end());

    vector<int> deduped;
    for (auto [s, f] : activities) {
        deduped.emplace_back(s);
        deduped.emplace_back(f);
    }
    sort(deduped.begin(), deduped.end());
    deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());

    for (auto &[s, f] : activities) {
        s = lower_bound(deduped.begin(), deduped.end(), s) - deduped.begin();
        f = lower_bound(deduped.begin(), deduped.end(), f) - deduped.begin();
    }

    int m = deduped.size(), count = 0;
    HierarchicalBitset active(m);
    for (auto [s, f] : activities) {
        int l = active.count() == k ? active.find_first() : m;
        if (l == m || l < s) {
            if (l != m) active.erase(l);
            active.insert(f);
            count++;
        } else if (int r = active.find_last(); r > f) {
            active.erase(r);
            active.insert(f);
        }
    }
    cout << count;
}
