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
T cross(const Point<T> &a, const Point<T> &b) {
    return (a.x * b.y) - (a.y * b.x);
}

template <typename T>
T cross(const Point<T> &a, const Point<T> &b, const Point<T> &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

template <typename T>
struct ConvexHull : vector<Point<T>> {
    ConvexHull(vector<Point<T>> points, bool collinear = false) {
        sort(points.begin(), points.end());
        points.erase(unique(points.begin(), points.end()), points.end());

        if (points.size() < 3) {
            this->swap(points);
            return;
        }

        auto clockwise = [&](auto p) {
            T cross_product = cross((*this)[this->size() - 2], this->back(), p);
            return collinear ? cross_product <= 0 : cross_product < 0;
        };

        for (auto p : points) {
            while (this->size() > 1 && clockwise(p)) this->pop_back();
            this->emplace_back(p);
        }

        int s = this->size();
        points.pop_back();
        reverse(points.begin(), points.end());
        for (auto p : points) {
            while (this->size() > s && clockwise(p)) this->pop_back();
            this->emplace_back(p);
        }

        this->pop_back();
    }

    int size() const {
        return vector<Point<T>>::size();
    }

    auto & operator[](int i) {
        return vector<Point<T>>::operator[]((i + size()) % size());
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n) {
        vector<Point<long long>> points(n);
        for (auto &[x, y] : points) cin >> x >> y;
        sort(points.begin(), points.end());
        points.erase(unique(points.begin(), points.end()), points.end());

        ConvexHull hull(points);
        vector<int> corners;
        for (int i = 0; i <= 2 * hull.size(); i++)
            if (cross(hull[i - 1], hull[i], hull[i + 1])) corners.emplace_back(i);

        auto bare = [&](int i) {
            return corners[i + 1] - corners[i] == 1;
        };

        auto meet = [&](int i, int j) {
            if (j > i + 2 || j == i + 2 && !bare(i + 1)) return false;
            return cross(hull[corners[i + 1]] - hull[corners[i]], hull[corners[j + 1]] - hull[corners[j]]) > 0;
        };

        auto valid = [&]() {
            if (corners.empty()) return true;
            if (hull.size() < points.size()) return false;

            int size = corners.size() / 2;
            for (int i = 0; i < size; i++)
                for (int j = i + 1; j <= i + 2; j++) {
                    if (!meet(i, j)) continue;
                    if (j + 3 == i + size && bare(j + 1) && bare(j + 2)) return true;
                    for (int k = j + 1; k <= j + 2 && k < i + size; k++)
                        if (meet(j, k) && meet(k, i + size)) return true;
                }
            return false;
        };
        cout << (valid() ? "YES\n" : "NO\n");
    }
}