#include <bits/stdc++.h>
using namespace std;

struct Scanner {
    static constexpr int size = 1 << 20;
    array<char, size + 1> buf{};
    int pos = 0, len = 0;
    bool valid = true;

    inline bool reload() {
        pos = 0;
        len = fread(buf.data(), 1, size, stdin);
        buf[len] = 0;
        return len;
    }

    inline bool skip_space() {
        for (;;) {
            for (; buf[pos] == ' ' || buf[pos] == '\n' || buf[pos] == '\r' || buf[pos] == '\t'; pos++);
            if (pos < len) return true;
            if (!reload()) return false;
        }
    }

    template <typename T>
    inline bool read(T &v) {
        if (!skip_space()) return false;

        if constexpr (is_integral_v<T> && !is_same_v<T, char>) {
            bool neg = false;
            if (buf[pos] == '+' || buf[pos] == '-') {
                neg = buf[pos] == '-';
                if (++pos == len && !reload()) return false;
            }

            v = 0;
            for (;;) {
                for (; '0' <= buf[pos] && buf[pos] <= '9'; pos++) v = v * 10 + (buf[pos] - '0');
                if (pos < len || !reload()) break;
            }
            if (neg) v = -v;
            return true;
        } else if constexpr (is_floating_point_v<T>) {
            int start = pos;
            for (; buf[pos] && buf[pos] != ' ' && buf[pos] != '\n' && buf[pos] != '\r' && buf[pos] != '\t'; pos++);

            if (pos == len && len == size) {
                int rem = len - start;
                if (rem == size) return false;

                memmove(buf.data(), buf.data() + start, rem);
                len = rem + fread(buf.data() + rem, 1, size - rem, stdin);
                buf[len] = 0;

                start = 0;
                pos = rem;
                for (; buf[pos] && buf[pos] != ' ' && buf[pos] != '\n' && buf[pos] != '\r' && buf[pos] != '\t'; pos++);

                if (pos == size) return false;
            }

            auto first = buf.data() + start, last = buf.data() + pos;
            if (first != last && *first == '+') first++;

            auto [ptr, ec] = from_chars(first, last, v);
            return ec == errc{} && ptr == last;
        } else if constexpr (is_same_v<T, char>) {
            v = buf[pos++];
            return true;
        } else if constexpr (is_same_v<T, string>) {
            v.clear();
            for (;;) {
                int prev = pos;
                for (; buf[pos] && buf[pos] != ' ' && buf[pos] != '\n' && buf[pos] != '\r' && buf[pos] != '\t'; pos++);
                v.append(buf.begin() + prev, buf.begin() + pos);
                if (pos < len || !reload()) break;
            }
            return true;
        }

        return false;
    }

    template <typename T>
    inline bool read(vector<T> &v) {
        for (auto &x : v)
            if (!read(x)) return false;
        return true;
    }

    template <typename T, typename U>
    inline bool read(pair<T, U> &p) {
        return read(p.first) && read(p.second);
    }

    template <typename... T>
    inline bool read(tuple<T...> &t) {
        return apply([&](auto &...x) { return (read(x) && ...); }, t);
    }

    template <typename... T>
    inline bool read(T &...x) requires (sizeof...(T) > 1) {
        return (read(x) && ...);
    }

    template <typename T>
    requires (!requires(Scanner &s, T &v) { operator>>(s, v); })
    inline Scanner & operator>>(T &v) {
        if (valid) valid = read(v);
        return *this;
    }

    explicit operator bool() const {
        return valid;
    }
};

struct Printer {
    static constexpr int size = 1 << 20;
    array<char, size + 1> buf{};
    int pos = 0, precision = 6;
    chars_format format = chars_format::general;

    Printer() = default;
    Printer(const Printer &) = delete;
    Printer & operator=(const Printer &) = delete;

    ~Printer() {
        write();
    }

    inline void drain() {
        if (pos) {
            fwrite(buf.data(), 1, pos, stdout);
            pos = 0;
        }
    }

    inline void write() {
        drain();
        fflush(stdout);
    }

    inline Printer & operator<<(char c) {
        if (pos == size) drain();
        buf[pos++] = c;
        return *this;
    }

    inline Printer & operator<<(bool v) {
        return *this << (v ? '1' : '0');
    }

    template <typename T>
    requires (is_integral_v<T> && !is_same_v<T, char> && !is_same_v<T, bool>)
    inline Printer & operator<<(T v) {
        if (size - pos < numeric_limits<T>::digits10 + 3) drain();
        pos = to_chars(buf.data() + pos, buf.data() + size, v).ptr - buf.data();
        return *this;
    }

    inline Printer & operator<<(string_view s) {
        while (!s.empty()) {
            if (pos == size) drain();

            int n = min(s.size(), (size_t) (size - pos));
            memcpy(buf.data() + pos, s.data(), n);
            pos += n;
            s.remove_prefix(n);
        }
        return *this;
    }

    inline Printer & operator<<(const char *s) {
        return *this << string_view(s);
    }

    template <typename T>
    requires is_floating_point_v<T>
    inline Printer & operator<<(T v) {
        if (size - pos < 128) drain();

        auto [ptr, ec] = to_chars(buf.data() + pos, buf.data() + size, v, format, precision);
        if (ec == errc{}) {
            pos = ptr - buf.data();
            return *this;
        }

        if (pos) {
            drain();
            auto [p, e] = to_chars(buf.data(), buf.data() + size, v, format, precision);
            if (e == errc{}) {
                pos = p - buf.data();
                return *this;
            }
        }

        vector<char> temp(size * 2);
        for (;;) {
            auto [p, e] = to_chars(temp.data(), temp.data() + temp.size(), v, format, precision);
            if (e == errc{}) return *this << string_view(temp.data(), p - temp.data());
            temp.resize(temp.size() * 2);
        }
    }

    inline Printer & operator<<(ios_base &(*f)(ios_base &)) {
        if (f == fixed) format = chars_format::fixed;
        else if (f == scientific) format = chars_format::scientific;
        else if (f == defaultfloat) format = chars_format::general;
        return *this;
    }

    inline Printer & operator<<(decltype(setprecision(0)) p) {
        ostringstream s;
        s << p;
        precision = s.precision();
        return *this;
    }

    inline Printer & operator<<(ostream &(*f)(ostream &)) {
        if (f == flush<char, char_traits<char>>) write();
        else if (f == endl<char, char_traits<char>>) *this << '\n';
        else if (f == ends<char, char_traits<char>>) *this << '\0';
        return *this;
    }
};

int main() {
    Scanner scan;
    Printer print;

    int n, Q;
    scan >> n >> Q;

    auto encode = [](double x) {
        return bit_cast<unsigned long long>(x);
    };

    auto decode = [](unsigned long long x) {
        return bit_cast<double>(x);
    };

    int bits = numeric_limits<double>::digits - 1;
    auto hidden = 1ULL << bits;
    vector<double> a(n);
    vector<int> exponents(n);
    vector<unsigned long long> significand(n);
    for (int i = 0; i < n; i++) {
        scan >> a[i];

        auto x = encode(a[i]);
        exponents[i] = x >> bits;
        significand[i] = hidden | (x & (hidden - 1));
    }

    vector<tuple<int, int, int, unsigned long long>> queries(Q);
    for (int q = 0; q < Q; q++) {
        int l, r;
        scan >> l >> r;

        queries[q] = {l, r, q, encode(a[l])};
    }
    sort(queries.begin(), queries.end());

    vector<double> sums(Q);
    vector<int> indices;
    vector<unsigned long long> pref(n + 1, 0);
    for (int e = encode(1.) >> bits; e <= encode(n * 1e9) >> bits; e++) {
        auto base = (unsigned long long) e << bits;

        indices.clear();
        for (int i = 0; i < n; i++) {
            auto p = pref[i];
            int d = e - exponents[i];
            if (d <= 0) p += hidden;
            else {
                p += significand[i] >> d;
                auto rem = significand[i] % (1ULL << d), half = 1ULL << (d - 1);
                if (rem > half) p++;
                else if (rem == half) {
                    indices.resize(i + 1, p & 1 ? -i - 1 : i + 1);
                    p += p & 1;
                }
            }
            pref[i + 1] = p;
        }
        indices.resize(n + 1, n + 1);

        for (int i = 0; auto &[l, r, q, x] : queries)
            if ((x >> bits) == e) {
                auto delta = [&](int k) {
                    return pref[k] - pref[l + 1] + (k >= abs(indices[l + 1]) && ((pref[l + 1] ^ x) & 1) ? (indices[l + 1] > 0 ? 1 : -1) : 0);
                };
                for (i = max(i, l + 1); i <= r && x + delta(i + 1) < base + hidden; i++);

                if (i > r) {
                    sums[q] = decode(x + delta(r + 1));
                    x = 0;
                } else {
                    x = encode(decode(x + delta(i)) + a[i]);
                    l = i;
                }
            }
    }

    for (auto s : sums) print << fixed << setprecision(17) << s << "\n";
}
