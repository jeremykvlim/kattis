#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct Point {
    T x, y;

    Point() {}
    Point(T x, T y) : x(x), y(y) {}

    template <typename U>
    Point(U x, U y) : x(x), y(y) {}

    template <typename U>
    Point(const Point<U> &p) : x((T) p.x), y((T) p.y) {}

    const auto begin() const {
        return &x;
    }

    const auto end() const {
        return &y + 1;
    }

    Point operator-() const {
        return {-x, -y};
    }

    Point operator!() const {
        return {y, x};
    }

    Point operator~() const {
        return {-y, x};
    }

    bool operator<(const Point &p) const {
        return x != p.x ? x < p.x : y < p.y;
    }

    bool operator>(const Point &p) const {
        return x != p.x ? x > p.x : y > p.y;
    }

    bool operator==(const Point &p) const {
        return x == p.x && y == p.y;
    }

    bool operator!=(const Point &p) const {
        return x != p.x || y != p.y;
    }

    bool operator<=(const Point &p) const {
        return *this < p || *this == p;
    }

    bool operator>=(const Point &p) const {
        return *this > p || *this == p;
    }

    Point operator+(const Point &p) const {
        return {x + p.x, y + p.y};
    }

    Point operator+(const T &v) const {
        return {x + v, y + v};
    }

    Point & operator+=(const Point &p) {
        x += p.x;
        y += p.y;
        return *this;
    }

    Point & operator+=(const T &v) {
        x += v;
        y += v;
        return *this;
    }

    Point operator-(const Point &p) const {
        return {x - p.x, y - p.y};
    }

    Point operator-(const T &v) const {
        return {x - v, y - v};
    }

    Point & operator-=(const Point &p) {
        x -= p.x;
        y -= p.y;
        return *this;
    }

    Point & operator-=(const T &v) {
        x -= v;
        y -= v;
        return *this;
    }

    Point operator*(const T &v) const {
        return {x * v, y * v};
    }

    Point & operator*=(const T &v) {
        x *= v;
        y *= v;
        return *this;
    }

    Point operator/(const T &v) const {
        return {x / v, y / v};
    }

    Point & operator/=(const T &v) {
        x /= v;
        y /= v;
        return *this;
    }
};

template <typename T>
T dot(const Point<T> &a, const Point<T> &b) {
    return (a.x * b.x) + (a.y * b.y);
}

template <typename T>
T cross(const Point<T> &a, const Point<T> &b) {
    return (a.x * b.y) - (a.y * b.x);
}

template <typename T>
T squared_dist(const Point<T> &a, const Point<T> &b = {0, 0}) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

template <typename T>
struct Circle {
    Point<T> origin;
    T radius;

    Circle() {}
    Circle(const Point<T> &o, const T &r) : origin(o), radius(r) {}

    bool operator<(const Circle &c) const {
        return radius != c.radius ? radius < c.radius : origin < c.origin;
    }

    bool operator==(const Circle &c) const {
        return origin == c.origin && radius == c.radius;
    }

    bool contains(const Circle &c) const {
        auto d = radius - c.radius;
        return d > 0 && squared_dist(origin, c.origin) < d * d;
    }

    bool borders(const Circle &c) const {
        auto d = radius - c.radius;
        return d >= 0 && squared_dist(origin, c.origin) == d * d;
    }

    bool encloses(const Circle &c) const {
        return contains(c) || borders(c);
    }
};

template <typename T, typename U>
struct RURQSegmentTree {
    struct Monoid {
        U value;

        Monoid() : value(numeric_limits<U>::max()) {}

        auto & operator=(const T &v) {
            value = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            value = min(value, v);
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = min(ml.value, mr.value);
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size, h;
    vector<Monoid> ST;
    vector<U> lazy;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const U &v) {
        ST[i] += v;
        if (i < size) lazy[i] = lazy[i] ? min(lazy[i], v) : v;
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

    void point_update(int i, const U &v) {
        i += size;
        for (int b = h; b; b--) push(i >> b);
        for (apply(i, v); i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid & point_query(int i) {
        i += size;
        for (int b = h; b; b--) push(i >> b);
        return ST[i];
    }

    void range_update(int l, int r, const U &v) {
        if (l >= r) return;
        l += size;
        r += size;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++, v);
            if (r & 1) apply(--r, v);
        }

        pull_up(temp_l, temp_r);
    }

    Monoid range_query(int l, int r) {
        if (l >= r) return {};
        l += size;
        r += size;
        push_down(l, r);

        Monoid ml, mr;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) {
        return range_query(l, n);
    }

    Monoid & root_query() {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) {
        if (l == n) return {n, {}};

        l += size;
        for (int b = h; b; b--) push(l >> b);

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < size) {
                    push(l);
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return {l - size, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) {
        if (!r) return {0, {}};

        r += size;
        for (int b = h; b; b--) push((r - 1) >> b);

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < size) {
                    push(r);
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return {r + 1 - size, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    RURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), h(__lg(size)), ST(2 * size), lazy(size, 0) {}

    template <template <typename...> typename Container, typename... Args>
    RURQSegmentTree(int n, const Container<T, Args...> &a) : RURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

vector<bool> tarjan(int n, vector<vector<int>> &adj_list) {
    vector<int> order(n, 0), low(n, 0);
    vector<bool> stacked(n, false), bc(n, false);
    stack<int> st;
    int count = 0;

    auto dfs = [&](auto &&self, int v, int prev = -1) -> void {
        order[v] = low[v] = ++count;
        st.emplace(v);
        stacked[v] = true;

        for (int u : adj_list[v])
            if (u != prev) {
                if (!order[u]) {
                    self(self, u, v);
                    low[v] = min(low[v], low[u]);
                    if (low[u] >= order[v])
                        for (int t = -1; t != u;) {
                            t = st.top();
                            st.pop();
                            if (!~prev) bc[t] = true;
                        }
                } else if (stacked[u]) low[v] = min(low[v], order[u]);
            }
    };
    dfs(dfs, n - 1);

    return bc;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int g, h;
    cin >> g >> h;

    vector<pair<Point<long long>, int>> glades(g);
    for (int i = 0; i < g; i++) {
        auto &[p, v] = glades[i];
        cin >> p.x >> p.y;

        v = i;
    }
    sort(glades.begin(), glades.end(), [&](auto &g1, auto &g2) { return !g1.first < !g2.first; });

    vector<Circle<long long>> hills(h);
    for (auto &c : hills) cin >> c.origin.x >> c.origin.y >> c.radius;

    vector<vector<int>> adj_list(g);
    vector<pair<Point<long long>, int>> directions;
    for (int i = 0; i < g - 1; i++) {
        auto [p, v] = glades[i];
        directions.clear();
        for (int j = i + 1; j < g; j++) directions.emplace_back(glades[j].first - p, glades[j].second);
        sort(directions.begin(), directions.end(), [](const auto &d1, const auto &d2) {
            auto c = cross(d1.first, d2.first);
            return c ? c > 0 : squared_dist(d1.first) < squared_dist(d2.first);
        });
        directions.erase(unique(directions.begin(), directions.end(), [](const auto &d1, const auto &d2) { return !cross(d1.first, d2.first); }), directions.end());

        int n = directions.size();
        RURQSegmentTree<long long, long long> st(n);
        for (auto &[origin, radius] : hills) {
            auto o = origin - p;
            if (o.y + radius < 0) continue;

            auto d = squared_dist(o) - radius * radius;
            auto inside = [&](int j) {
                auto &q = directions[j].first;
                auto c = cross(o, q);
                return dot(o, q) > 0 && (__int128) c * c <= (__int128) radius * radius * squared_dist(q);
            };

            auto a = Point<double>(o) * sqrt(d), b = Point<double>(~o) * radius, tl = a - b, tr = a + b;
            auto cmp = [](const auto &d, const auto &t) { return cross(Point<double>(d.first), t) > 0; };
            int l = tl.y < 0 ? 0 : lower_bound(directions.begin(), directions.end(), tl, cmp) - directions.begin(),
                r = tr.y < 0 ? tl.y < 0 ? 0 : n : lower_bound(directions.begin() + l, directions.end(), tr, cmp) - directions.begin();
            for (; l && inside(l - 1); l--);
            for (; r < n && inside(r); r++);
            for (; l < r && !inside(l); l++);
            for (; l < r && !inside(r - 1); r--);
            if (l < r) st.range_update(l, r, d);
        }

        for (int j = 0; j < n; j++) {
            auto &[q, u] = directions[j];
            if (st.point_query(j).value > squared_dist(q)) {
                adj_list[v].emplace_back(u);
                adj_list[u].emplace_back(v);
            }
        }
    }

    auto bc = tarjan(g, adj_list);
    for (int v = 0; v < g - 1; v++)
        if (bc[v]) cout << v + 1 << " ";
}