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

template <typename T>
pair<T, array<T, 4>> minimum_bounding_rectangle(vector<Point<T>> &points) {
    T area = numeric_limits<T>::infinity();
    array<T, 4> rectangle;

    ConvexHull hull(points);
    int n = hull.size();
    T xl = numeric_limits<T>::infinity(), xr = numeric_limits<T>::lowest(), yd = numeric_limits<T>::infinity(), yu = numeric_limits<T>::lowest();
    for (int i = 0, l = -1, r = -1, d = -1, u = -1; i < n; i++) {
        auto v = hull[i + 1] - hull[i];
        auto len = euclidean_dist(v);
        v /= len;

        auto w = ~v;
        if (!i) {
            for (int j = 0; j < n; j++) {
                auto x = dot(hull[j], v), y = dot(hull[j], w);
                if (xl > x) {
                    xl = x;
                    l = j;
                }
                if (xr < x) {
                    xr = x;
                    r = j;
                }
                if (yd > y) {
                    yd = y;
                    d = j;
                }
                if (yu < y) {
                    yu = y;
                    u = j;
                }
            }
        } else {
            while (dot(hull[l], v) > dot(hull[l + 1], v)) l++;
            while (dot(hull[r], v) < dot(hull[r + 1], v)) r++;
            while (dot(hull[d], w) > dot(hull[d + 1], w)) d++;
            while (dot(hull[u], w) < dot(hull[u + 1], w)) u++;
            xl = dot(hull[l], v);
            xr = dot(hull[r], v);
            yd = dot(hull[d], w);
            yu = dot(hull[u], w);
        }

        auto a = (xr - xl) * (yu - yd);
        if (area > a) {
            area = a;
            rectangle = {xl, xr, yd, yu};
        }
    }
    return {area, rectangle};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point<long double>> coords(n);
    for (auto &[x, y] : coords) cin >> x >> y;
    cout << fixed << setprecision(5) << minimum_bounding_rectangle(coords).first;
}
