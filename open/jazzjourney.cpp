#include <bits/stdc++.h>
using namespace std;

struct Hash {
    template <typename T>
    static inline void combine(size_t &h, const T &v) {
        h ^= Hash{}(v) + 0x9e3779b9 + (h << 6) + (h >> 2);
    }

    template <typename T>
    size_t operator()(const T &v) const {
        if constexpr (requires { tuple_size<T>::value; })
            return apply([](const auto &...e) {
                size_t h = 0;
                (combine(h, e), ...);
                return h;
            }, v);
        else if constexpr (requires { declval<T>().begin(); declval<T>().end(); } && !is_same_v<T, string>) {
            size_t h = 0;
            for (const auto &e : v) combine(h, e);
            return h;
        } else return hash<T>{}(v);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, D;
    cin >> n >> D;

    vector<int> a(D);
    for (int &ai : a) cin >> ai;

    unordered_map<pair<int, int>, vector<int>, Hash> flights;
    for (int i = 0; i + 1 < D; i++) flights[minmax(a[i], a[i + 1])].emplace_back(a[i]);

    unordered_map<pair<int, int>, long long, Hash> one_way, round_trip;
    auto price = [&](auto &prices, int from, int to) -> long long {
        auto it = prices.find({from, to});
        return it == prices.end() ? 1e18 : it->second;
    };

    int m;
    cin >> m;

    while (m--) {
        int s, d;
        char t;
        long long p;
        cin >> s >> d >> t >> p;

        one_way[{s, d}] = min(price(one_way, s, d), p);
        if (t == 'R') round_trip[{s, d}] = min(price(round_trip, s, d), p);
    }

    auto money = 0LL;
    for (auto &[route, srcs] : flights) {
        auto [a1, a2] = route;
        if (price(round_trip, a1, a2) > price(round_trip, a2, a1)) swap(a1, a2);
        auto two = price(one_way, a1, a2) + price(one_way, a2, a1);
        auto check = [&](int s, int d) {
            auto p = price(round_trip, s, d);
            if (p >= two) return;
            vector<int> temp;
            for (int t : srcs)
                if (t == d && !temp.empty() && temp.back() == s) {
                    temp.pop_back();
                    money += p;
                } else temp.emplace_back(t);
            srcs = temp;
        };
        check(a1, a2);
        check(a2, a1);
        for (int t : srcs) money += price(one_way, t, t == a1 ? a2 : a1);
    }
    cout << money;
}