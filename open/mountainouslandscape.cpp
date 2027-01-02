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

template <typename T, int sign = -1, bool collinear = false>
struct MonotonicHull : vector<Point<T>> {
    bool violates(const auto &a, const auto &b, const auto &c) {
        auto cp = cross(a, b, c);
        if constexpr (sign < 0) cp = -cp;
        return collinear ? cp >= 0 : cp > 0;
    }

    void add(const auto &p) {
        while (this->size() > 1 && violates((*this)[this->size() - 2], this->back(), p)) this->pop_back();
        this->emplace_back(p);
    }

    T query(const Point<T> &a, const Point<T> &b) {
        while (this->size() > 1 && cross(a, b, this->back()) <= cross(a, b, (*this)[this->size() - 2])) this->pop_back();
        return cross(a, b, this->back());
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<Point<long long>> points(n), dir(n - 1);
        for (auto &[x, y] : points) cin >> x >> y;
        for (int i = 0; i < n - 1; i++) dir[i] = points[i + 1] - points[i];

        vector<int> indices(n - 1), active(n), temp(n);
        MonotonicHull<long long, 1, true> hull;
        auto dnc = [&](auto &&self, int l, int r, int il = 0, int ir = 0) -> int {
            if (l + 1 == r) {
                int k = il;
                for (int j = il; j < ir; j++) {
                    int i = active[j];
                    if (cross(points[i], points[i + 1], points[l]) > 0) indices[i] = l;
                    else active[k++] = i;
                }

                if (0 < l && l < n - 1) {
                    auto it = lower_bound(active.begin() + il, active.begin() + k, l - 1, [&](int i, int j) { return cross(dir[i], dir[j]) > 0; });
                    move_backward(it, active.begin() + k, active.begin() + k + 1);
                    *it = l - 1;
                    k++;
                }
                return k;
            }

            int iml = il, imr = il;
            if (il != ir) {
                hull.clear();
                for (int i = l; i < r; i++) hull.add(points[i]);

                for (int j = il; j < ir; j++) {
                    int i = active[j];
                    if (hull.query(points[i], points[i + 1]) > 0) temp[imr++] = i;
                    else active[iml++] = i;
                }
                if (iml != il && imr != il) copy(temp.begin() + il, temp.begin() + imr, active.begin() + iml);
            }

            int m = l + (r - l) / 2;
            ir = self(self, m, r, iml, self(self, l, m, iml, ir));

            if (il != iml && iml != ir) {
                merge(active.begin() + il, active.begin() + iml, active.begin() + iml, active.begin() + ir, temp.begin() + il, [&](int i, int j) { return cross(dir[i], dir[j]) > 0; });
                copy(temp.begin() + il, temp.begin() + ir, active.begin() + il);
            }
            return ir;
        };
        dnc(dnc, 0, n);

        for (int i : indices) cout << i << " ";
        cout << "\n";
    }
}