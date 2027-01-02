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
    int head = 0;

    int size() const {
        return vector<Point<T>>::size() - head;
    }

    auto & operator[](int i) {
        return vector<Point<T>>::operator[](head + i);
    }

    void clear() {
        vector<Point<T>>::clear();
        head = 0;
    }

    bool violates(const auto &a, const auto &b, const auto &c) {
        auto cp = cross(a, b, c);
        if constexpr (sign < 0) cp = -cp;
        return collinear ? cp >= 0 : cp > 0;
    }

    void add(const auto &p) {
        while (this->size() > 1 && violates((*this)[this->size() - 2], this->back(), p)) this->pop_back();
        this->emplace_back(p);
    }

    T query(T x) {
        auto f = [&](const auto &p) {
            return p.x * x + p.y;
        };

        while (this->size() > 1 && f((*this)[0]) <= f((*this)[1])) head++;
        return f((*this)[0]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d, W;
    cin >> d >> W;

    vector<pair<int, int>> continuous;
    vector<long long> dp(W + 1, -1e18);
    dp[0] = 0;
    while (d--) {
        char type;
        cin >> type;

        if (type == 'C') {
            int t, delta;
            cin >> t >> delta;

            continuous.emplace_back(t, delta);
            continue;
        }

        int wi, t, delta;
        cin >> wi >> t >> delta;

        MonotonicHull<long long, 1, true> hull;
        for (int weight = 0; weight < wi; weight++) {
            hull.clear();
            for (int i = 0, w = weight; w <= W; i++, w += wi) {
                if (dp[w] != -1e18) hull.add(Point<long long>(i, dp[w] - i * t - (long long) i * (i + 1) * delta / 2));
                if (!hull.empty()) dp[w] = i * t - (long long) i * (i - 1) * delta / 2 + hull.query(i * delta);
            }
        }
    }

    double tastiness = dp[W], weight = 0, taste = 0, rate = 0;
    sort(continuous.rbegin(), continuous.rend());
    for (int i = 0, w = 1; i < continuous.size() && w <= W; i++) {
        auto [t, delta] = continuous[i];
        rate += delta ? 1. / delta : 1e20;

        auto temp = !delta || i + 1 == continuous.size() ? W : min((double) W, weight + (t - continuous[i + 1].first) * rate);
        auto gain = [&](auto dw) {
            return dw * (t - dw / (2 * rate));
        };
        for (; w <= temp; w++) tastiness = max(tastiness, dp[W - w] + taste + gain(w - weight));
        taste += gain(temp - weight);
        weight = temp;
    }

    if (tastiness == -1e18) cout << "impossible";
    else cout << fixed << setprecision(6) << tastiness;
}