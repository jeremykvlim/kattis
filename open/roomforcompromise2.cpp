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
auto euclidean_dist(const Point<T> &a, const Point<T> &b = {0, 0}) {
    using U = common_type_t<T, double>;
    U x = (U) a.x - b.x, y = (U) a.y - b.y;
    return sqrt(x * x + y * y);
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
T area_of_intersection_of_circles(const vector<Circle<T>> &circles) {
    int n = circles.size();

    T area = 0;
    for (int i = 0; i < n; i++) {
        auto [p, R] = circles[i];
        vector<pair<T, T>> excluded{{2 * M_PI, 2 * M_PI}};
        for (int j = 0; j < n; j++)
            if (i != j) {
                auto v = circles[j].origin - p;
                T d = euclidean_dist(v), sum = R + circles[j].radius, diff = R - circles[j].radius;
                if (circles[j].encloses(circles[i]) && (circles[j].radius > R || j > i)) continue;
                if (circles[i].encloses(circles[j]) || sum <= d) {
                    excluded = {{0, 2 * M_PI}};
                    break;
                }

                T a = angle(v), theta = 2 * atan(sqrt((sum - d) * (d - diff) / ((sum + d) * (d + diff)))), l = a + theta;
                if (l < 0) l += 2 * M_PI;
                T r = l + 2 * (M_PI - theta);
                excluded.emplace_back(l, r);
                if (r > 2 * M_PI) excluded.emplace_back(0, r - 2 * M_PI);
            }
        sort(excluded.begin(), excluded.end());

        T prev = 0;
        for (auto [l, r] : excluded) {
            if (prev < l) area += 0.5 * R * (p.x * (sin(l) - sin(prev)) + p.y * (cos(prev) - cos(l)) + R * (l - prev));
            prev = max(prev, r);
        }
    }
    return area;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Circle<long double>> circles(n);
    for (auto &[p, r] : circles) cin >> p.x >> p.y >> r;
    cout << fixed << setprecision(4) << area_of_intersection_of_circles(circles);
}
