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
    cin >> n;

    vector<Point<double>> points(n);
    for (auto &[x, y] : points) cin >> x >> y;

    ConvexHull hull(points, true);
    int m = hull.size();
    if (m < 3) {
        cout << 0;
        exit(0);
    }

    double area = 0;
    for (int i = 0; i < m; i++)
        for (int j = i + 1, k = j + 1; j < m; j++) {
            for (; k != i + m && cross(hull[i], hull[j], hull[k + 1]) >= cross(hull[i], hull[j], hull[k]); k++);
            area = max(area, cross(hull[i], hull[j], hull[k]));
        }

    cout << fixed << setprecision(5) << area / 2;
}
