#include <bits/stdc++.h>
using namespace std;

template <typename T>
bool approximately_equal(const T &v1, const T &v2, double epsilon = 1e-5) {
    return abs(v1 - v2) <= epsilon;
}

template <typename T>
int sgn(const T &v) {
    if constexpr (!is_floating_point_v<T>) return (v > 0) - (v < 0);
    else return approximately_equal(v, (T) 0) ? 0 : (v > 0) - (v < 0);
}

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
T cross(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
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
pair<bool, bool> point_in_circle(const Circle<T> &c, const Point<T> &p) {
    auto d = euclidean_dist(p, c.origin) - c.radius;
    return {sgn(d) < 0, !sgn(d)};
}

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Circle<long double>> circles(n);
    for (auto &[p, r] : circles) cin >> p.x >> p.y >> r;

    vector<bool> removed(n, false);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            if (circles[i].encloses(circles[j])) removed[i] = true;
            if (circles[j].encloses(circles[i])) removed[j] = true;
        }

    vector<int> active;
    for (int i = 0; i < n; i++)
        if (!removed[i]) active.emplace_back(i);
    if (active.empty()) {
        cout << "impossible";
        exit(0);
    }

    for (int i : active) {
        for (int j : active)
            if (i != j && !circles[j].encloses(circles[i])) goto next;
        cout << "voter " << i + 1;
        exit(0);
        next:;
    }

    auto enclosed = [&](int a, int b, const auto &p) -> vector<int> {
        vector<int> voters;
        for (int i : active) {
            auto [in, on] = point_in_circle(circles[i], p);
            if (!in && !on || on && i != a && i < b) return {};
            if (on) voters.emplace_back(i);
        }
        return voters;
    };

    vector<pair<vector<int>, Point<long double>>> intersections;
    for (int l = 0; l < active.size(); l++)
        for (int r = l + 1; r < active.size(); r++)
            for (auto p : circle_circle_intersections(circles[active[l]], circles[active[r]])) {
                auto voters = enclosed(active[l], active[r], p);
                if (!voters.empty()) intersections.emplace_back(voters, p);
            }
    if (intersections.empty()) {
        cout << "impossible";
        exit(0);
    }

    stable_sort(intersections.begin(), intersections.end(), [&](const auto &i1, const auto &i2) { return i1.first < i2.first; });

    cout << "compromise " << intersections.size() << "\n";
    for (auto &[voters, p] : intersections) {
        cout << fixed << setprecision(6) << p.x << " " << p.y << " ";
        for (int i : voters) cout << i + 1 << " ";
        cout << "\n";
    }
}
