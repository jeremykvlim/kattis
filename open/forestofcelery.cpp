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

struct DisjointSets {
    vector<int> sets;

    int find(int v) {
        while (sets[v] >= 0) {
            int p = sets[v];
            if (sets[p] >= 0) sets[v] = sets[p];
            v = p;
        }
        return v;
    }

    pair<int, int> unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return {u_set, -1};

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return {u_set, v_set};
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
};

vector<pair<int, int>> monotone_jumps(const vector<int> &next, const vector<pair<int, int>> &queries) {
    int n = next.size();
    vector<vector<int>> adj_list(n + 1);
    vector<int> depth(n + 1, 0);
    for (int v = 0; v < n; v++) adj_list[next[v]].emplace_back(v);
    for (int v = n - 1; ~v; v--) depth[v] = depth[next[v]] + 1;

    DisjointSets dsu(n + 1);
    vector<int> rep(n + 1);
    iota(rep.begin(), rep.end(), 0);

    int q = queries.size();
    vector<pair<int, int>> result(q);
    for (int i = 0, v = 0; i < q; i++) {
        auto [a, bound] = queries[i];
        for (; v <= bound; v++)
            for (int u : adj_list[v]) {
                auto [big, small] = dsu.unite(u, v);
                if (small != -1) rep[big] = max(rep[big], rep[small]);
            }

        int b = rep[dsu.find(a)];
        result[i] = {depth[a] - depth[b], b};
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point<long long>> alexa(n);
    for (auto &[x, y] : alexa) cin >> x >> y;
    if (cross(alexa[0], alexa[1], alexa[2]) < 0) reverse(alexa.begin(), alexa.end());

    int k;
    cin >> k;

    vector<Point<long long>> celery(k);
    for (auto &[x, y] : celery) cin >> x >> y;

    ConvexHull hull(celery, true);
    vector<int> jump(n);
    for (int l = 0, r = 1, d = 0; l < n; l++) {
        for (; cross(alexa[l], hull[d], hull[d + 1]) < 0 || cross(alexa[l], hull[d], hull[d - 1]) < 0; d++);
        for (; cross(alexa[l], hull[d], alexa[r]) < 0; ++r %= n);
        jump[l] = (r - l - 1 + n) % n;
    }

    int m = 2 * n;
    vector<int> next(m, m);
    for (int i = 0; i < m; i++)
        if (jump[i % n]) next[i] = min(next[i], i + jump[i % n]);

    vector<pair<int, int>> queries(n);
    for (int i = 0; i < n; i++) queries[i] = {i, i + n - 1};

    int count = n;
    for (auto [cost, v] : monotone_jumps(next, queries))
        if (jump[v % n]) count = min(count, cost + 1);
    cout << count;
}
