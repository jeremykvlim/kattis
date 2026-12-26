#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U = int>
struct RURQSegmentTree {
    struct Monoid {
        U value;
        T freq;

        Monoid() : value(numeric_limits<U>::max()), freq(0) {}

        auto & operator=(const T &v) {
            value = 0;
            freq = v;
            return *this;
        }

        auto & operator+=(const U &v) {
            if (value != numeric_limits<U>::max()) value += v;
            return *this;
        }

        void combine(const Monoid &ml, const Monoid &mr) {
            value = min(ml.value, mr.value);
            freq = (ml.value == value ? ml.freq : 0) + (mr.value == value ? mr.freq : 0);
        }

        friend Monoid operator+(Monoid &ml, Monoid &mr) {
            Monoid m;
            m.combine(ml, mr);
            return m;
        }
    };

    int n, size, h;
    vector<Monoid> ST;
    vector<U> lazy;

    void pull(int i) {
        ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
    }

    void build() {
        for (int i = size - 1; i; i--) pull(i);
    }

    void apply(int i, const U &v) {
        ST[i] += v;
        if (i < size) lazy[i] += v;
    }

    void push(int i) {
        if (lazy[i]) {
            apply(i << 1, lazy[i]);
            apply(i << 1 | 1, lazy[i]);
            lazy[i] = 0;
        }
    }

    void push_down(int l, int r) {
        for (int lb = countr_zero((unsigned) l), rb = countr_zero((unsigned) r), b = h; b > min(lb, rb); b--) {
            if (b > lb) push(l >> b);
            if (b > rb && (b <= lb || l >> b != (r - 1) >> b)) push((r - 1) >> b);
        }
    }

    void pull_up(int l, int r) {
        for (int lb = countr_zero((unsigned) l), rb = countr_zero((unsigned) r), b = min(lb, rb) + 1; b <= h; b++) {
            if (b > lb) pull(l >> b);
            if (b > rb && (b <= lb || l >> b != (r - 1) >> b)) pull((r - 1) >> b);
        }
    }

    void point_update(int i, const U &v) {
        i += size;
        for (int b = h; b; b--) push(i >> b);
        for (apply(i, v); i > 1; i >>= 1) pull(i >> 1);
    }

    Monoid & point_query(int i) {
        i += size;
        for (int b = h; b; b--) push(i >> b);
        return ST[i];
    }

    void range_update(int l, int r, const U &v) {
        if (l >= r) return;
        l += size;
        r += size;
        push_down(l, r);

        int temp_l = l, temp_r = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) apply(l++, v);
            if (r & 1) apply(--r, v);
        }

        pull_up(temp_l, temp_r);
    }

    Monoid range_query(int l, int r) {
        if (l >= r) return {};
        l += size;
        r += size;
        push_down(l, r);

        Monoid ml, mr;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ml = ml + ST[l++];
            if (r & 1) mr = ST[--r] + mr;
        }

        return ml + mr;
    }

    Monoid prefix_query(int r) {
        return range_query(0, r);
    }

    Monoid suffix_query(int l) {
        return range_query(l, n);
    }

    Monoid & root_query() {
        return ST[1];
    }

    template <typename F>
    pair<int, Monoid> max_right(int l, F valid) {
        if (l == n) return {n, {}};

        l += size;
        for (int b = h; b; b--) push(l >> b);

        Monoid monoid;
        do {
            for (; !(l & 1); l >>= 1);

            auto m = monoid + ST[l];
            if (!valid(m)) {
                while (l < size) {
                    push(l);
                    l <<= 1;

                    m = monoid + ST[l];
                    if (valid(m)) {
                        monoid = m;
                        l++;
                    }
                }
                return {l - size, monoid};
            }

            monoid = m;
            l++;
        } while ((l & -l) != l);

        return {n, monoid};
    }

    template <typename F>
    pair<int, Monoid> min_left(int r, F valid) {
        if (!r) return {0, {}};

        r += size;
        for (int b = h; b; b--) push((r - 1) >> b);

        Monoid monoid;
        do {
            for (r--; r > 1 && (r & 1); r >>= 1);

            auto m = ST[r] + monoid;
            if (!valid(m)) {
                while (r < size) {
                    push(r);
                    r = r << 1 | 1;

                    m = ST[r] + monoid;
                    if (valid(m)) {
                        monoid = m;
                        r--;
                    }
                }
                return {r + 1 - size, monoid};
            }

            monoid = m;
        } while ((r & -r) != r);

        return {0, monoid};
    }

    RURQSegmentTree(int n) : n(n), size(bit_ceil((unsigned) n)), h(__lg(size)), ST(2 * size), lazy(size, 0) {}

    template <template <typename...> typename Container, typename... Args>
    RURQSegmentTree(int n, const Container<T, Args...> &a) : RURQSegmentTree(n) {
        for (int i = 0; i < a.size(); i++) ST[i + size] = a[i];
        build();
    }
};

template <typename T>
T area_of_union_of_rectangles(const vector<array<T, 4>> &rectangles) {
    if (rectangles.empty()) return 0;

    int n = rectangles.size();
    vector<T> ys(2 * n);
    for (int i = 0; i < n; i++) {
        auto [xl, xr, yd, yu] = rectangles[i];
        ys[2 * i] = yd;
        ys[2 * i + 1] = yu;
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    vector<T> y_gaps(ys.size() - 1);
    for (int i = 0; i < ys.size() - 1; i++) y_gaps[i] = ys[i + 1] - ys[i];

    vector<tuple<T, int, int, int>> sweep(2 * n);
    for (int i = 0; i < n; i++) {
        auto [xl, xr, yd, yu] = rectangles[i];
        int l = lower_bound(ys.begin(), ys.end(), yd) - ys.begin(), r = lower_bound(ys.begin(), ys.end(), yu) - ys.begin();
        sweep[2 * i] = {xl, l, r, 1};
        sweep[2 * i + 1] = {xr, l, r, -1};
    }
    sort(sweep.begin(), sweep.end());

    RURQSegmentTree st(y_gaps.size(), y_gaps);
    T a = 0, y_range = ys.back() - ys.front(), prev = get<0>(sweep[0]);
    for (auto [x, yd, yu, delta] : sweep) {
        if (prev != x) {
            auto [v, f] = st.root_query();

            if (!v) a += (y_range - f) * (x - prev);
            else a += y_range * (x - prev);

            prev = x;
        }
        st.range_update(yd, yu, delta);
    }
    return a;
}

template <typename T>
vector<complex<T>> quadratic_roots(T a, T b, T c) {
    if (abs(a) < 1e-8 && abs(b) < 1e-8) return {};
    if (abs(a) < 1e-8) return {(-c / b)};

    complex<T> discriminant(b * b - 4 * a * c, 0);
    return {(-b + sqrt(discriminant)) / (2 * a), (-b - sqrt(discriminant)) / (2 * a)};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    double W, H, E;
    cin >> n >> W >> H >> E;

    vector<array<double, 6>> objects(n);
    vector<pair<double, double>> xs, ys;
    for (auto &[w, h, sx, sy, vx, vy] : objects) {
        cin >> w >> h >> sx >> sy >> vx >> vy;

        xs.emplace_back(sx, vx);
        xs.emplace_back(sx + w, vx);
        ys.emplace_back(sy, vy);
        ys.emplace_back(sy + h, vy);
    }
    xs.emplace_back(0, 0);
    xs.emplace_back(W, 0);
    ys.emplace_back(0, 0);
    ys.emplace_back(H, 0);

    vector<double> times{0, E};
    auto add_events = [&](const auto &coords) {
        for (int i = 0; i < coords.size(); i++)
            for (int j = i + 1; j < coords.size(); j++) {
                auto [si, vi] = coords[i];
                auto [sj, vj] = coords[j];

                if (vi != vj) {
                    auto t = (sj - si) / (vi - vj);
                    if (0 < t && t < E) times.emplace_back(t);
                }
            }
    };
    add_events(xs);
    add_events(ys);
    sort(times.begin(), times.end());
    vector<double> temp;
    for (auto t : times)
        if (temp.empty() || abs(t - temp.back()) > 1e-14L) temp.emplace_back(t);
    times = temp;

    auto area = [&](double t) {
        vector<array<double, 4>> rectangles;
        for (auto [w, h, sx, sy, vx, vy] : objects) {
            auto xl = max(0., sx + vx * t), xr = min(W, sx + vx * t + w), yd = max(0., sy + vy * t), yu = min(H, sy + vy * t + h);
            if (xl < xr && yd < yu) rectangles.push_back({xl, xr, yd, yu});
        }
        return area_of_union_of_rectangles(rectangles);
    };
    auto A = W * H;
    int m = times.size();
    vector<double> areas(m);
    for (int i = 0; i < m; i++) A = min(A, areas[i] = area(times[i]));

    for (int i = 0; i + 1 < m; i++) {
        auto tl = times[i], tr = times[i + 1], tm = tl + (tr - tl) / 2,
             a1 = areas[i], a2 = areas[i + 1], a3 = area(tm);

        A = min(A, a3);
        auto a = 2 * (a1 + a2 - 2 * a3), b = a2 - a1 - a, c = a1;
        for (auto r : quadratic_roots(0., 2 * a, b))
            if (abs(r.imag()) <= 1e-8) {
                auto x = r.real();
                if (0 <= x && x <= 1) A = min(A, a * x * x + b * x + c);
            }
    }
    cout << fixed << setprecision(15) << A;
}
