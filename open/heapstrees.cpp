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

    int n;
    cin >> n;

    vector<int> V(n + 1), p(n + 1), deduped;
    vector<vector<int>> adj_list(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> V[i] >> p[i];

        adj_list[p[i]].emplace_back(i);
        deduped.emplace_back(V[i]);
    }
    sort(deduped.begin(), deduped.end());
    deduped.erase(unique(deduped.begin(), deduped.end()), deduped.end());

    for (int i = 1; i <= n; i++) V[i] = lower_bound(deduped.begin(), deduped.end(), V[i]) - deduped.begin();
    vector<int> size(n + 1, 1), heavy(n + 1, 0);
    for (int i = n; i; i--) {
        size[p[i]] += size[i];
        if (!heavy[p[i]] || size[i] > size[heavy[p[i]]]) heavy[p[i]] = i;
    }

    int m = deduped.size();
    HierarchicalBitset bs(m);
    vector<int> temp;
    auto dfs = [&](auto &&self, int v = 1) -> void {
        int r = temp.size();
        for (int u : adj_list[v])
            if (u != heavy[v]) self(self, u);
        if (heavy[v]) self(self, heavy[v]);

        for (int i = r; i < temp.size(); i++) bs.insert(temp[i]);
        temp.resize(r);
        
        int u = bs.ceil(V[v]);
        if (u < m) bs.erase(u);
        bs.insert(V[v]);
        if (v != heavy[p[v]])
            for (int t = bs.find_first(); t < m; t = bs.ceil(t)) {
                temp.emplace_back(t);
                bs.erase(t);
            }
    };
    dfs(dfs);
    cout << bs.count();
}
