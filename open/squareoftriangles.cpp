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
T cross(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

template <typename T>
T squared_dist(const Point<T> &a, const Point<T> &b = {0, 0}) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

template <typename T>
bool triangles_intersect(const array<Point<T>, 3> &t1, const array<Point<T>, 3> &t2) {
    auto check = [&](const auto &t1, const auto &t2) {
        for (int i = 0; i < 3; i++)
            if (all_of(t2.begin(), t2.end(), [&](const auto &p) { return cross(t1[i], t1[(i + 1) % 3], p) <= 0; })) return true;
        return false;
    };
    return !check(t1, t2) && !check(t2, t1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    vector<array<long long, 3>> sides(4);
    while (t--) {
        auto len = 0LL;
        bool valid = true;
        vector<long long> area(4);
        for (int i = 0; i < 4; i++) {
            auto &[a, b, c] = sides[i];
            cin >> a >> b >> c;

            auto d = 4 * a * b - (a + b - c) * (a + b - c);
            len += area[i] = llround(sqrtl(d));
            if (area[i] * area[i] != d) valid = false;
            sort(sides[i].begin(), sides[i].end());
        }

        if (!valid || len % 4) {
            cout << "0\n";
            continue;
        }
        len /= 4;

        vector<Point<long long>> points{{0, 0}, {len, 0}, {len, len}, {0, len}};
        vector<array<Point<long long>, 3>> prev;
        auto dfs = [&](auto &&self, int mask = 0) -> bool {
            if (mask == 15) return true;

            int n = points.size();
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (mask || !(i || j != 1)) {
                        auto p = points[i], q = points[j], v = q - p;
                        for (int k = 0; k < 4; k++)
                            if (!((mask >> k) & 1)) {
                                auto side = sides[k];
                                do {
                                    auto [a, b, c] = side;
                                    if (squared_dist(v) != len * a) continue;

                                    auto d = v * (a + b - c) + ~v * area[k];
                                    if (d.x % (2 * a) || d.y % (2 * a)) continue;

                                    auto r = p + d / (2 * a);
                                    if (r.x < 0 || r.x > len || r.y < 0 || r.y > len) continue;

                                    array<Point<long long>, 3> triangle{p, q, r};
                                    if (any_of(prev.begin(), prev.end(), [&](const auto &tri) { return triangles_intersect(tri, triangle); })) continue;

                                    points.emplace_back(r);
                                    prev.emplace_back(triangle);
                                    if (self(self, mask | (1 << k))) return true;
                                    points.pop_back();
                                    prev.pop_back();
                                } while (next_permutation(side.begin(), side.end()));
                            }
                    }
            return false;
        };
        cout << dfs(dfs) << "\n";
    }
}