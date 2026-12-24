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
T manhattan_dist(const Point<T> &a, const Point<T> &b = {0, 0}) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c, k, l, x0, y0;
    cin >> r >> c >> k >> l >> x0 >> y0;

    int n = r * c;
    vector<int> times(n);
    vector<Point<int>> points(n);
    vector<vector<int>> fish(l + 1);
    for (int p = 0; p < n; p++) {
        cin >> times[p];

        points[p] = {p / c, p % c};
        for (int t = times[p]; t < times[p] + k && t <= l; t++) fish[t].emplace_back(p);
    }

    vector<int> before(n, -1), after(n * k, -1), most(l + 1, 0);
    vector<vector<int>> candidates(l + 1);
    vector<vector<pair<vector<int>, int>>> dp(n * k);
    for (int t = 1, w = max(1, k - 1); t <= l; t++) {
        most[t] = most[t - 1];
        for (int p : fish[t]) {
            if (manhattan_dist(points[p], Point{x0, y0}) < t) before[p] = max(before[p], 0);
            for (int t1 = t - w; t1 > 0 && most[t1] > before[p]; t1--)
                for (int q : candidates[t1]) {
                    int d = manhattan_dist(points[p], points[q]);
                    if (d && d <= t - t1) before[p] = max(before[p], after[q * k + t1 - times[q]]);
                }

            int i = p * k + t - times[p];
            auto add = [&](vector<int> pos, int caught) {
                erase_if(pos, [&](int q) { return t + (p == q ? 2 : manhattan_dist(points[p], points[q])) >= times[q] + k; });
                auto extra = [&](const auto &a, const auto &b) {
                    return count_if(a.begin(), a.end(), [&](int q) { return find(b.begin(), b.end(), q) == b.end(); });
                };

                for (auto &[other, v] : dp[i])
                    if (v >= caught + extra(other, pos)) return;
                erase_if(dp[i], [&](auto &state) { return caught >= state.second + extra(pos, state.first); });
                dp[i].emplace_back(pos, caught);
            };

            if (t > times[p])
                for (auto &[pos, caught] : dp[i - 1]) add(pos, caught);
            if (~before[p]) add({p}, before[p] + 1);

            auto [x, y] = points[p];
            for (int dx = w - 1, x1 = max(0, x - dx); x1 <= min(r - 1, x + dx); x1++)
                for (int dy = dx - abs(x1 - x), y1 = max(0, y - dy); y1 <= min(c - 1, y + dy); y1++) {
                    int q = x1 * c + y1, t1 = min(t - manhattan_dist(points[p], points[q]), times[q] + k - 1);
                    if (p == q || t - w >= t1 || times[q] > t1) continue;
                    for (auto [pos, caught] : dp[q * k + t1 - times[q]])
                        if (find(pos.begin(), pos.end(), p) == pos.end()) {
                            pos.emplace_back(p);
                            add(pos, caught + 1);
                        }
                }

            for (auto &[_, caught] : dp[i]) after[i] = max(after[i], caught);
            if (after[i] > (t == times[p] ? -1 : after[i - 1])) candidates[t].emplace_back(p);
            most[t] = max(most[t], after[i]);
        }
    }
    cout << most[l];
}