#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct Fraction : array<T, 2> {
    using F = array<T, 2>;

    bool reduced;

    Fraction() = default;
    Fraction(T n, T d, bool reduced = false) : F{n, d}, reduced(reduced) {
        if (!reduced) reduce();
    }

    T & numer() {
        return (*this)[0];
    }

    T & denom() {
        return (*this)[1];
    }

    const T & numer() const {
        return (*this)[0];
    }

    const T & denom() const {
        return (*this)[1];
    }

    void reduce() {
        if (denom() < 0) {
            numer() *= -1;
            denom() *= -1;
        }

        if (!numer() && denom()) denom() = 1;
        else if (numer() && !denom()) numer() = numer() < 0 ? -1 : 1;
        else if (numer() && denom() && abs(numer()) != 1 && denom() != 1) {
            T g = gcd(abs(numer()), denom());
            numer() /= g;
            denom() /= g;
        }
        reduced = true;
    }

    bool operator<(const Fraction &f) const {
        return numer() * f.denom() < f.numer() * denom();
    }

    bool operator<(const T &v) const {
        return numer() < v * denom();
    }

    bool operator>(const Fraction &f) const {
        return numer() * f.denom() > f.numer() * denom();
    }

    bool operator>(const T &v) const {
        return numer() > v * denom();
    }

    bool operator==(const Fraction &f) const {
        return numer() == f.numer() && denom() == f.denom();
    }

    bool operator==(const T &v) const {
        return numer() == v * denom();
    }

    bool operator!=(const Fraction &f) const {
        return numer() != f.numer() || denom() != f.denom();
    }

    bool operator!=(const T &v) const {
        return numer() != v * denom();
    }

    bool operator<=(const Fraction &f) const {
        return *this < f || *this == f;
    }

    bool operator<=(const T &v) const {
        return numer() <= v * denom();
    }

    bool operator>=(const Fraction &f) const {
        return *this > f || *this == f;
    }

    bool operator>=(const T &v) const {
        return numer() >= v * denom();
    }

    Fraction operator+(const Fraction &f) const {
        return {numer() * f.denom() + f.numer() * denom(), denom() * f.denom()};
    }

    Fraction operator+(const T &v) const {
        return {numer() + v * denom(), denom(), reduced};
    }

    Fraction & operator+=(const Fraction &f) {
        numer() = numer() * f.denom() + f.numer() * denom();
        denom() *= f.denom();
        reduce();
        return *this;
    }

    Fraction & operator+=(const T &v) {
        numer() += v * denom();
        if (!reduced) reduce();
        return *this;
    }

    Fraction operator-(const Fraction &f) const {
        return {numer() * f.denom() - f.numer() * denom(), denom() * f.denom()};
    }

    Fraction operator-(const T &v) const {
        return {numer() - v * denom(), denom(), reduced};
    }

    Fraction & operator-=(const Fraction &f) {
        numer() = numer() * f.denom() - f.numer() * denom();
        denom() *= f.denom();
        reduce();
        return *this;
    }

    Fraction & operator-=(const T &v) {
        numer() -= v * denom();
        if (!reduced) reduce();
        return *this;
    }

    Fraction operator*(const Fraction &f) const {
        return {numer() * f.numer(), denom() * f.denom()};
    }

    Fraction operator*(const T &v) const {
        return {numer() * v, denom()};
    }

    Fraction & operator*=(const Fraction &f) {
        numer() *= f.numer();
        denom() *= f.denom();
        reduce();
        return *this;
    }

    Fraction & operator*=(const T &v) {
        numer() *= v;
        reduce();
        return *this;
    }

    Fraction operator/(const Fraction &f) const {
        return {numer() * f.denom(), denom() * f.numer()};
    }

    Fraction operator/(const T &v) const {
        return {numer(), denom() * v};
    }

    Fraction & operator/=(const Fraction &f) {
        T fn = f.numer(), fd = f.denom();
        numer() *= fd;
        denom() *= fn;
        reduce();
        return *this;
    }

    Fraction & operator/=(const T &v) {
        denom() *= v;
        reduce();
        return *this;
    }

    friend Fraction operator+(const T &v, const Fraction &f) {
        return f + v;
    }

    friend Fraction operator-(const T &v, const Fraction &f) {
        return {v * f.denom() - f.numer(), f.denom()};
    }

    friend Fraction operator*(const T &v, const Fraction &f) {
        return f * v;
    }

    friend Fraction operator/(const T &v, const Fraction &f) {
        return {v * f.denom(), f.numer()};
    }

    friend bool operator<(const T &v, const Fraction &f) {
        return v * f.denom() < f.numer();
    }

    friend bool operator>(const T &v, const Fraction &f) {
        return v * f.denom() > f.numer();
    }

    friend bool operator==(const T &v, const Fraction &f) {
        return v * f.denom() == f.numer();
    }

    friend bool operator!=(const T &v, const Fraction &f) {
        return v * f.denom() != f.numer();
    }

    friend bool operator<=(const T &v, const Fraction &f) {
        return v * f.denom() <= f.numer();
    }

    friend bool operator>=(const T &v, const Fraction &f) {
        return v * f.denom() >= f.numer();
    }
};

template <typename T>
struct RURQSegmentTree {
    struct Monoid {
        int value;
        T freq;

        Monoid() : value(0), freq(0) {}

        auto & operator=(const T &v) {
            freq = v;
            return *this;
        }

        auto & operator+=(const int &v) {
            value += v;
            return *this;
        }

        auto & operator+=(const Monoid &monoid) {
            if (value < monoid.value) return *this;
            if (value > monoid.value) return *this = monoid;
            freq += monoid.freq;
            return *this;
        }

        friend auto operator+(Monoid ml, const Monoid &mr) {
            ml += mr;
            return ml;
        }
    };

    int n, h;
    vector<Monoid> ST;
    vector<int> lazy;

    void pull(int i) {
        ST[i] = ST[i << 1] + ST[i << 1 | 1];
    }

    void build() {
        for (int i = n - 1; i; i--) pull(i);
    }

    void apply(int i, const int &v) {
        ST[i] += v;
        if (i < n) lazy[i] += v;
    }

    void push(int i) {
        if (lazy[i]) {
            apply(i << 1, lazy[i]);
            apply(i << 1 | 1, lazy[i]);
            lazy[i] = 0;
        }
    }

    void push_down(int l, int r) {
        for (int lb = countr_zero((unsigned) l), rb = countr_zero((unsigned) r), b = h; b > min(lb, rb); b--) {
            if (b > lb) push(l >> b);
            if (b > rb && (b <= lb || l >> b != (r - 1) >> b)) push((r - 1) >> b);
        }
    }

    void pull_up(int l, int r) {
        for (int lb = countr_zero((unsigned) l), rb = countr_zero((unsigned) r), b = min(lb, rb) + 1; b <= h; b++) {
            if (b > lb) pull(l >> b);
            if (b > rb && (b <= lb || l >> b != (r - 1) >> b)) pull((r - 1) >> b);
        }
    }

    void range_update(int l, int r, const int &v) {
        l += n;
        r += n;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++, v);
            if (r & 1) apply(--r, v);
        }

        pull_up(temp_l, temp_r);
    }

    Monoid range_query(int l, int r) {
        l += n;
        r += n;
        push_down(l, r);

        Monoid ml, mr;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    auto & operator[](int i) {
        return ST[i];
    }

    RURQSegmentTree(int n, const vector<T> &a) : n(n), h(__lg(n)), ST(2 * n), lazy(n, 0) {
        for (int i = 0; i < a.size(); i++) ST[i + n] = a[i];
        build();
    }
};

template <typename T>
T area_of_union_of_rectangles(const vector<array<T, 4>> &rectangles) {
    if (rectangles.empty()) return 0;

    int n = rectangles.size();
    vector<T> ys(2 * n);
    for (int i = 0; i < n; i++) {
        auto [xl, xr, yd, yu] = rectangles[i];
        ys[2 * i] = yd;
        ys[2 * i + 1] = yu;
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    vector<T> y_gaps(ys.size() - 1);
    for (int i = 0; i < ys.size() - 1; i++) y_gaps[i] = ys[i + 1] - ys[i];

    vector<tuple<T, int, int, int>> sweep(2 * n);
    for (int i = 0; i < n; i++) {
        auto [xl, xr, yd, yu] = rectangles[i];
        int l = lower_bound(ys.begin(), ys.end(), yd) - ys.begin(), r = lower_bound(ys.begin(), ys.end(), yu) - ys.begin();
        sweep[2 * i] = {xl, l, r, 1};
        sweep[2 * i + 1] = {xr, l, r, -1};
    }
    sort(sweep.begin(), sweep.end());

    RURQSegmentTree st(bit_ceil(y_gaps.size()), y_gaps);
    T a = 0, y_range = ys.back() - ys.front(), prev = get<0>(sweep[0]);
    for (auto [x, yd, yu, delta] : sweep) {
        if (prev != x) {
            auto [v, f] = st[1];

            if (!v) a += (y_range - f) * (x - prev);
            else a += y_range * (x - prev);

            prev = x;
        }
        st.range_update(yd, yu, delta);
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, L, w;
    cin >> n >> L >> w;

    vector<array<long long, 3>> players(2 * n);
    for (auto &[x, y, r] : players) cin >> x >> y >> r;

    auto union_area = [&](int il, int ir) {
        auto extra = 0ULL;
        auto NE = 0LL, NW = 0LL, SE = 0LL, SW = 0LL;
        for (int i = il; i < ir; i++) {
            auto [x, y, r] = players[i];
            NE = max(NE, r - ((L - x) + y));
            NW = max(NW, r - (x + y));
            SE = max(SE, r - ((L - x) + (w - y)));
            SW = max(SW, r - (x + (w - y)));
        }
        extra -= NE * NE + NW * NW + SE * SE + SW * SW;
        extra *= 2;

        int m = ir - il;
        vector<array<long long, 4>> rectangles(m);
        vector<vector<pair<long long, long long>>> dirs(4);
        for (int i = 0; i < m; i++) {
            auto [x, y, r] = players[il + i];
            rectangles[i] = {x + y - r, x + y + r, x - y - r, x - y + r};
            if (r > y) dirs[0].emplace_back(x - (r - y), x + (r - y));
            if (r > w - y) dirs[1].emplace_back(x - (r - (w - y)), x + (r - (w - y)));
            if (r > L - x) dirs[2].emplace_back(y - (r - (L - x)), y + (r - (L - x)));
            if (r > x) dirs[3].emplace_back(y - (r - x), y + (r - x));
        }

        for (auto &intervals : dirs) {
            if (intervals.empty()) continue;

            sort(intervals.begin(), intervals.end());
            intervals.erase(unique(intervals.begin(), intervals.end()), intervals.end());

            sort(intervals.begin(), intervals.end(), [&](auto i1, auto i2) { return i1.first != i2.first ? i1.first < i2.first : i1.second > i2.second; });
            intervals.erase(unique(intervals.begin(), intervals.end(), [&](auto i1, auto i2) { return i1.first == i2.first; }), intervals.end());

            auto max_r = LLONG_MIN;
            intervals.erase(remove_if(intervals.begin(), intervals.end(), [&](auto i) { return ((max_r = max(max_r, i.second)) != i.second); }), intervals.end());

            auto a = 0ULL;
            if (!intervals.empty()) {
                auto [l, r] = intervals.back();
                a = (r - l) * (r - l);
            }

            auto prev_l = LLONG_MIN, prev_r = LLONG_MIN;
            for (auto [l, r] : intervals) {
                if (prev_l != LLONG_MIN) {
                    a += (prev_r - prev_l) * (prev_r - prev_l);
                    if (prev_r > l) a -= (prev_r - l) * (prev_r - l);
                }
                tie(prev_l, prev_r) = tie(l, r);
            }
            extra += a;
        }

        return 2ULL * area_of_union_of_rectangles(rectangles) - extra;
    };

    auto P = union_area(0, n), Q = union_area(n, 2 * n), PQ = union_area(0, 2 * n);
    Fraction<__int128> f(P + Q - PQ, P);
    cout << (long long) f.numer() << "/" << (long long) f.denom();
}
