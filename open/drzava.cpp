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
T cross(const Point<T> &a, const Point<T> &b) {
    return (a.x * b.y) - (a.y * b.x);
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
T squared_dist(const Point<T> &a, const Point<T> &b = {0, 0}) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

template <typename T, typename W>
Point<T> circumcenter(const array<pair<Point<T>, int>, 3> &triangle, W &&weight) {
    auto [a, b, c] = triangle;
    auto ab = a.first - b.first, bc = b.first - c.first, ca = c.first - a.first;

    T A = squared_dist(a.first) - weight(a), B = squared_dist(b.first) - weight(b), C = squared_dist(c.first) - weight(c), d = 2 * cross(a.first, b.first, c.first);
    return {(A * bc.y + B * ca.y + C * ab.y) / d, (A * (-bc.x) + B * (-ca.x) + C * (-ab.x)) / d};
}

template <typename T, typename... I>
unsigned long long hilbert_index(T a, I... c) {
    auto h = 0ULL;
    T flip = 0;
    for (int b = bit_width((unsigned long long) max({a, c...})) - 1; ~b; b--) {
        T mask = (((T) 1) << b) - 1, gray = 0;
        auto step = [&](T &v) {
            T bit = (v >> b) & 1, m = (a ^ v) & mask & (bit - 1);
            a ^= m | (mask & -bit);
            v ^= m;
            h = (h << 1) | ((gray ^= bit) ^ flip);
        };
        step(a);
        (step(c), ...);
        flip ^= gray;
    }
    return h;
}

template <typename T>
struct DelaunayTriangulation {
    vector<Point<T>> points, voronoi_vertices;
    vector<pair<int, int>> delaunay_edges;
    vector<int> vertex_match;
    vector<array<int, 3>> triangles, adj_list;

    static int next(int e) {
        return e == 2 ? 0 : e + 1;
    }

    static int prev(int e) {
        return !e ? 2 : e - 1;
    }

    int edge(int i, int t) const {
        return triangles[i][0] == t ? 1 : triangles[i][1] == t ? 2 : 0;
    }

    DelaunayTriangulation(vector<Point<T>> p) : points(p) {
        int n = points.size();
        T xl = points[0].x, xr = xl, yl = points[0].y, yr = yl;
        for (auto [x, y] : points) {
            xl = min(xl, x);
            xr = max(xr, x);
            yl = min(yl, y);
            yr = max(yr, y);
        }

        T span = max(xr - xl, yr - yl), delta = 4 * span, xm = xl + (xr - xl) / 2, ym = yl + (yr - yl) / 2;
        if (!span) {
            for (int i = 1; i < n; i++) delaunay_edges.emplace_back(i, 0);
            return;
        }
        points.emplace_back(xm + delta, ym - delta);
        points.emplace_back(xm, ym + delta);
        points.emplace_back(xm - delta, ym);
        triangles.push_back({n, n + 1, n + 2});
        adj_list.push_back({-1, -1, -1});

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        auto scale = (double) numeric_limits<unsigned>::max() / span;
        vector<unsigned long long> hilbert_order(n);
        for (int i = 0; i < n; i++) hilbert_order[i] = hilbert_index((unsigned) ((points[i].x - xl) * scale), (unsigned) ((points[i].y - yl) * scale));
        sort(order.begin(), order.end(), [&](int i, int j) { return hilbert_order[i] != hilbert_order[j] ? hilbert_order[i] < hilbert_order[j] : points[i] < points[j]; });

        int m = 0;
        for (int i : order) {
            if (m && points[order[m - 1]] == points[i]) delaunay_edges.emplace_back(i, order[m - 1]);
            else order[m++] = i;
        }
        order.resize(m);

        static mt19937 rng(random_device{}());
        array<vector<int>, 33> batches;
        for (int i : order) batches[bit_width((unsigned) rng())].emplace_back(i);
        order.clear();
        for (auto &batch : batches) order.insert(order.end(), batch.begin(), batch.end());
        bowyer_watson(order);

        for (int i = 0; i < triangles.size(); i++) {
            if (triangles[i][0] < 0) continue;

            for (int e = 0; e < 3; e++)
                if (adj_list[i][e] < i) delaunay_edges.emplace_back(triangles[i][next(e)], triangles[i][prev(e)]);

            auto [a, b, c] = triangles[i];
            voronoi_vertices.emplace_back(circumcenter<T>({{{points[a], -1}, {points[b], -1}, {points[c], -1}}}, [](auto) { return 0; }));
            vertex_match.emplace_back(a);
        }
    }

    void bowyer_watson(const vector<int> &order) {
        int n = points.size() - 3;
        vector<pair<int, int>> boundary, outer(n + 3);
        vector<int> cavity, seen(2 * order.size() + 1, -1);
        for (int v = 0; int p : order) {
            for (;;) {
                auto [a, b, c] = triangles[v];
                int e;
                if (cross(points[a], points[b], points[p]) < 0) e = 2;
                else if (cross(points[b], points[c], points[p]) < 0) e = 0;
                else if (cross(points[c], points[a], points[p]) < 0) e = 1;
                else break;
                v = adj_list[v][e];
            }

            auto inside = [&](int u) {
                auto [a, b, c] = triangles[u];
                auto q = points[a] - points[p], r = points[b] - points[p], s = points[c] - points[p];
                auto x = cross(r, s), y = cross(s, q), z = cross(q, r);
                if (a >= n || b >= n || c >= n) {
                    T d = (a >= n ? x : 0) + (b >= n ? y : 0) + (c >= n ? z : 0);
                    if (d) return d > 0;
                }
                return dot(q, q) * x + dot(r, r) * y + dot(s, s) * z > 0;
            };

            cavity = {v};
            seen[v] = p;
            for (int i = 0; i < cavity.size(); i++)
                for (int e = 0; e < 3; e++) {
                    int t = cavity[i], u = adj_list[t][e];
                    if (u < 0 || seen[u] == p) continue;
                    if (cross(points[triangles[t][next(e)]], points[triangles[t][prev(e)]], points[p]) <= 0 || inside(u)) {
                        cavity.emplace_back(u);
                        seen[u] = p;
                    }
                }

            int start = -1;
            for (int t : cavity)
                for (int e = 0; e < 3; e++) {
                    int u = adj_list[t][e];
                    if (u < 0 || seen[u] != p) outer[start = triangles[t][next(e)]] = {u, triangles[t][prev(e)]};
                }

            boundary.clear();
            for (int t = start; boundary.empty() || t != start; t = outer[t].second) boundary.emplace_back(outer[t].first, t);

            int m = boundary.size(), s = triangles.size();
            for (; cavity.size() < m; s++) cavity.emplace_back(s);
            triangles.resize(s);
            adj_list.resize(s);
            for (int i = m; i < cavity.size(); i++) triangles[cavity[i]] = adj_list[cavity[i]] = {-1, -1, -1};
            for (int i = 0; i < m; i++) {
                int j = i + 1 == m ? 0 : i + 1;
                v = cavity[i];
                auto [u, t] = boundary[i];
                if (u >= 0) adj_list[u][edge(u, t)] = v;
                triangles[v] = {p, t, boundary[j].second};
                adj_list[v] = {u, cavity[j], cavity[i ? i - 1 : m - 1]};
            }
        }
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

    bool unite(int u, int v) {
        int u_set = find(u), v_set = find(v);
        if (u_set == v_set) return false;

        if (sets[u_set] > sets[v_set]) swap(u_set, v_set);
        sets[u_set] += sets[v_set];
        sets[v_set] = u_set;
        return true;
    }

    int size(int v) {
        return -sets[find(v)];
    }

    DisjointSets(int n) : sets(n, -1) {}
};

template <typename T>
pair<T, vector<pair<int, int>>> kruskal(int n, vector<tuple<T, int, int>> edges) {
    DisjointSets dsu(n);
    sort(edges.begin(), edges.end());

    T len = 0;
    vector<pair<int, int>> mst;
    for (auto [w, u, v] : edges)
        if (dsu.unite(u, v)) {
            len += w;
            mst.emplace_back(u, v);
            if (mst.size() == n - 1) break;
        }

    return {len, mst};
}

template <typename T>
pair<double, vector<pair<int, int>>> euclidean_mst(int n, const vector<Point<T>> &points) {
    DelaunayTriangulation dt(points);

    vector<tuple<double, int, int>> edges;
    for (auto [u, v] : dt.delaunay_edges)
        if (u < n && v < n) edges.emplace_back(euclidean_dist(points[u], points[v]), u, v);

    return kruskal(n, edges);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K;
    cin >> n >> K;

    vector<int> masks(n);
    vector<Point<double>> points(n);
    for (int i = 0; i < n; i++) {
        int k;
        cin >> points[i].x >> points[i].y >> k;

        k %= K;
        if (!k) {
            cout << 0;
            exit(0);
        } else masks[i] = 1 << k;
    }

    vector<tuple<double, int, int>> edges;
    for (auto [u, v] : euclidean_mst(n, points).second) edges.emplace_back(euclidean_dist(points[u], points[v]), u, v);
    sort(edges.begin(), edges.end());

    DisjointSets dsu(n);
    for (auto [dist, u, v] : edges) {
        int u_set = dsu.find(u), v_set = dsu.find(v);
        if (u_set == v_set) continue;

        int mu = masks[u_set], mv = masks[v_set], muv = mu | mv;
        for (int k = 0; k < K; k++)
            if ((mu >> k) & 1) muv |= ((mv << k) | (mv >> (K - k))) & ((1 << K) - 1);

        dsu.unite(u, v);
        masks[dsu.find(u_set)] = muv;
        if (muv & 1) {
            cout << fixed << setprecision(3) << dist;
            exit(0);
        }
    }
}
