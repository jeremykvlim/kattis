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
auto angle(const Point<T> &p) {
    return atan2(p.y, p.x);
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

template <typename T>
vector<Point<long double>> circle_circle_intersections(const Circle<T> &c1, const Circle<T> &c2) {
    if (c1 == c2) return {};

    T d = squared_dist(c1.origin, c2.origin), sum = c1.radius + c2.radius, diff = c1.radius - c2.radius;
    if (d > sum * sum || d < diff * diff) return {};

    Point<long double> v = c2.origin - c1.origin, p = Point<long double>(c1.origin) + v * (d + c1.radius * c1.radius - c2.radius * c2.radius) / (2 * d);
    if (d == sum * sum) return {p};

    auto q = ~v * sqrtl(sum * sum - d) * sqrtl(d - diff * diff) / (2 * d);
    return {p + q, p - q};
}

template <typename T, typename U = int>
struct RURQSegmentTree {
    struct Monoid {
        U value;
        T freq;

        Monoid() : value(numeric_limits<U>::max()), freq(0) {}

        auto & operator=(const T &v) {
            value = 0;
            freq = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (value != numeric_limits<U>::max()) value += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = min(ml.value, mr.value);
            freq = (ml.value == value ? ml.freq : 0) + (mr.value == value ? mr.freq : 0);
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
        if (i < size) lazy[i] += v;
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

    RURQSegmentTree st(y_gaps.size(), y_gaps);
    T a = 0, y_range = ys.back() - ys.front(), prev = get<0>(sweep[0]);
    for (auto [x, yd, yu, delta] : sweep) {
        if (prev != x) {
            auto [v, f] = st.root_query();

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

    int n, q;
    cin >> n >> q;

    vector<Circle<long long>> circles(n);
    for (auto &c : circles) cin >> c.origin.x >> c.origin.y >> c.radius;

    vector<bool> removed(n, false);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j)
                if (circles[j].encloses(circles[i]) && (circles[j].radius > circles[i].radius || j < i)) {
                    removed[i] = true;
                    break;
                }

    vector<Circle<long long>> temp;
    for (int i = 0; i < n; i++)
        if (!removed[i]) temp.emplace_back(circles[i]);
    circles = temp;

    vector<vector<pair<double, double>>> open(circles.size());
    for (int i = 0; i < circles.size(); i++) {
        vector<pair<double, double>> closed;
        for (int j = 0; j < circles.size(); j++)
            if (i != j) {
                auto v = circles[j].origin - circles[i].origin;
                auto d = squared_dist(v), sum = circles[i].radius + circles[j].radius, diff = circles[i].radius - circles[j].radius;
                if (diff * diff < d && d < sum * sum) {
                    auto points = circle_circle_intersections<long long>({{0, 0}, circles[i].radius}, {v, circles[j].radius});
                    auto l = angle(points[1]), r = angle(points[0]);
                    if (l < r) closed.emplace_back(l, r);
                    else {
                        closed.emplace_back(-M_PI, r);
                        closed.emplace_back(l, M_PI);
                    }
                }
            }
        sort(closed.begin(), closed.end());

        auto a = -M_PI;
        for (auto [l, r] : closed) {
            if (a < l) open[i].emplace_back(a, l);
            a = max(a, r);
        }
        if (a < M_PI) open[i].emplace_back(a, M_PI);
    }

    while (q--) {
        long long x, y, w, h;
        cin >> x >> y >> w >> h;

        vector<array<double, 4>> rectangles;
        for (auto &[o, r] : circles) {
            auto dy = y + h - o.y;
            if (abs(dy) >= r) continue;

            auto dx = sqrt(r * r - dy * dy), xl = max((double) x, o.x - dx), xr = min((double) x + w, o.x + dx);
            if (xl < xr) rectangles.push_back({xl, xr, (double) y, (double) y + h});
        }

        auto area = area_of_union_of_rectangles(rectangles);
        for (int i = 0; i < circles.size(); i++) {
            auto &[o, R] = circles[i];
            if (x - R < o.x && o.x < x + w + R && y - R < o.y && o.y < y + h + R) {
                int outside = 0;
                vector<pair<double, int>> sweep;
                if (x + R > o.x) {
                    auto a = acos((double) (x - o.x) / R);
                    sweep.emplace_back(-a, -1);
                    sweep.emplace_back(a, 1);
                    outside++;
                }

                if (x + w - R < o.x) {
                    auto a = acos((double) (x + w - o.x) / R);
                    sweep.emplace_back(-a, 1);
                    sweep.emplace_back(a, -1);
                }

                if (y + R > o.y) {
                    auto a = asin((double) (y - o.y) / R);
                    if (a > 0) {
                        sweep.emplace_back(M_PI - a, 1);
                        outside++;
                    } else sweep.emplace_back(-M_PI - a, 1);

                    sweep.emplace_back(a, -1);
                }

                if (y + h - R < o.y) {
                    auto a = asin((double) (y + h - o.y) / R);
                    if (a < 0) {
                        sweep.emplace_back(-M_PI - a, -1);
                        outside++;
                    } else sweep.emplace_back(M_PI - a, -1);

                    sweep.emplace_back(a, 1);
                }
                sort(sweep.begin(), sweep.end());
                sweep.emplace_back(M_PI + 1, 0);

                for (int j = 0; auto [l, r] : open[i]) {
                    for (; sweep[j].first < l; j++) outside += sweep[j].second;

                    for (auto a = l;; j++) {
                        auto b = min(r, sweep[j].first);
                        if (!outside && a < b) area -= R * (o.y - y) * (cos(b) - cos(a)) + 0.5 * R * R * (sin(b) * cos(b) - sin(a) * cos(a) - b + a);
                        if (sweep[j].first >= r) break;

                        a = sweep[j].first;
                        outside += sweep[j].second;
                    }
                }
            }
        }
        cout << fixed << setprecision(5) << 100 * area / (w * h) << "\n";
    }
}
