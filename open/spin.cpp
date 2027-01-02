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

    pair<Point<T>, Point<T>> query(const Point<T> &p) const {
        int i = lower_bound(this->begin(), this->end(), p.x, [](const auto &q, T x) { return q.x < x; }) - this->begin();
        if (i < this->size() && (*this)[i].x == p.x && (*this)[i].y >= p.y) return {{0, 1}, {0, 1}};

        Point<T> pl{INT_MIN, 1}, pr{INT_MAX, 1};
        if (i) {
            int l = -1, r = i - 1, m;
            while (l + 1 < r) {
                m = l + (r - l) / 2;

                if (cross((*this)[m], (*this)[m + 1], p) < 0) l = m;
                else r = m;
            }
            pl = {(*this)[r].y - p.y, p.x - (*this)[r].x};
        }
        if (this->back().x > p.x) {
            int l = i - 1 + ((*this)[i].x == p.x), r = this->size() - 1, m;
            while (l + 1 < r) {
                m = l + (r - l) / 2;

                if (cross((*this)[m], (*this)[m + 1], p) > 0) l = m;
                else r = m;
            }
            pr = {p.y - (*this)[r].y, (*this)[r].x - p.x};
        }
        return {pl, pr};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point<long long>> voters, others;
    for (int _ = 0; _ < n; _++) {
        int a, b, c;
        cin >> a >> b >> c;

        (c ? voters : others).emplace_back(a, b);
    }

    if (voters.size() == 1) {
        cout << 1;
        exit(0);
    }

    vector<pair<Point<long long>, int>> sweep;
    auto process = [&]() {
        sort(voters.rbegin(), voters.rend());
        MonotonicHull<long long, -1, true> hull;
        for (auto p : voters)
            if (hull.empty() || hull.back().x != p.x) hull.add(p);
        reverse(hull.begin(), hull.end());

        for (auto p : others) {
            auto [l, r] = hull.query(p);
            if (cross({0, 0}, l, r) >= 0) continue;
            sweep.emplace_back(l, 1);
            sweep.emplace_back(r, -1);
        }
    };
    process();
    for (auto &p : voters) p = -p;
    for (auto &p : others) p = -p;
    process();
    sort(sweep.begin(), sweep.end(), [&](const auto &p1, const auto &p2) { return cross({0, 0}, p1.first, p2.first) < 0; });

    int most = 0, delta = 0;
    for (int i = 0, j = 0; i < sweep.size(); i = j) {
        for (; j < sweep.size() && !cross({0, 0}, sweep[i].first, sweep[j].first); j++) delta += sweep[j].second;
        most = max(most, delta);
    }
    cout << n - most;
}