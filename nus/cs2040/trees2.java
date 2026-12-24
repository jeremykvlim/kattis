import java.io.*;
import java.util.*;
import java.util.function.Predicate;

public class trees2 {
    public static void main(String[] args) throws IOException {
        var br = new BufferedReader(new InputStreamReader(System.in));
        var pw = new PrintWriter(System.out);

        int q = Integer.parseInt(br.readLine());
        var pos = new ArrayList<Integer>();
        var queries = new ArrayList<Triple<Character, Integer, Integer>>(q);
        for (int i = 0; i < q; i++) {
            var line = br.readLine().split(" ");
            var op = line[0].charAt(0);
            int x = Integer.parseInt(line[1]), y = Integer.parseInt(line[2]);
            queries.add(new Triple<>(op, x, y));
            if (op == 'u') pos.add(x);
        }
        pos.add(0);
        Collections.sort(pos);

        int n = 0;
        for (int i = 0; i < pos.size(); i++) {
            int p = pos.get(i);
            if (n == 0 || pos.get(n - 1) != p) pos.set(n++, p);
        }
        pos.subList(n, pos.size()).clear();

        var st = new PURQSegmentTree(n);
        for (var query : queries) {
            char op = query.first;
            int x = query.second, y = query.third, l = Collections.binarySearch(pos, x);
            if (l < 0) l = -l - 1;
            if (op == 'u') {
                pw.println(st.point_query(l).value);
                st.point_update(l, y);
            } else {
                int r = Collections.binarySearch(pos, y);
                if (r < 0) r = -r - 2;
                pw.println(st.range_query(l, r + 1).value);
            }
        }
        pw.flush();
    }

    record Pair<T, U>(T first, U second) implements Comparable<Pair<T, U>> {
        @Override
        public int compareTo(Pair<T, U> p) {
            int cmp = ((Comparable) first).compareTo(p.first);
            return cmp == 0 ? ((Comparable) second).compareTo(p.second) : cmp;
        }
    }

    record Triple<T, U, V>(T first, U second, V third) implements Comparable<Triple<T, U, V>> {
        @Override
        public int compareTo(Triple<T, U, V> t) {
            int cmp = ((Comparable) first).compareTo(t.first);
            if (cmp != 0) return cmp;
            cmp = ((Comparable) second).compareTo(t.second);
            return cmp == 0 ? ((Comparable) third).compareTo(t.third) : cmp;
        }
    }

    static class PURQSegmentTree {
        static class Monoid {
            int value;

            Monoid() {
                value = 0;
            }

            void assign(int v) {
                value = v;
            }

            void combine(Monoid ml, Monoid mr) {
                value = Math.max(ml.value, mr.value);
            }

            static Monoid add(Monoid ml, Monoid mr) {
                Monoid m = new Monoid();
                m.combine(ml, mr);
                return m;
            }
        }

        int n, size;
        Monoid[] ST;

        PURQSegmentTree(int n) {
            this.n = n;
            size = Integer.highestOneBit(n - 1) << 1;
            ST = new Monoid[2 * size];
            for (int i = 0; i < 2 * size; i++) ST[i] = new Monoid();
        }

        void pull(int i) {
            ST[i].combine(ST[i << 1], ST[i << 1 | 1]);
        }

        void build() {
            for (int i = size - 1; i > 0; i--) pull(i);
        }

        void apply(int i, int v) {
            ST[i].assign(v);
        }

        void point_update(int i, int v) {
            i += size;
            for (apply(i, v); i > 1; i >>= 1) pull(i >> 1);
        }

        Monoid point_query(int i) {
            return ST[i + size];
        }

        Monoid range_query(int l, int r) {
            Monoid ml = new Monoid(), mr = new Monoid();
            for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
                if ((l & 1) == 1) ml = Monoid.add(ml, ST[l++]);
                if ((r & 1) == 1) mr = Monoid.add(ST[--r], mr);
            }

            return Monoid.add(ml, mr);
        }

        Monoid prefix_query(int r) {
            return range_query(0, r);
        }

        Monoid suffix_query(int l) {
            return range_query(l, n);
        }

        Monoid root_query() {
            return ST[1];
        }

        Pair<Integer, Monoid> max_right(int l, Predicate<Monoid> valid) {
            if (l == n) return new Pair<>(n, new Monoid());

            l += size;

            Monoid monoid = new Monoid();
            do {
                for (; (l & 1) == 0; l >>= 1);

                Monoid m = Monoid.add(monoid, ST[l]);
                if (!valid.test(m)) {
                    while (l < size) {
                        l <<= 1;

                        m = Monoid.add(monoid, ST[l]);
                        if (valid.test(m)) {
                            monoid = m;
                            l++;
                        }
                    }
                    return new Pair<>(l - size, monoid);
                }

                monoid = m;
                l++;
            } while ((l & -l) != l);

            return new Pair<>(n, monoid);
        }

        Pair<Integer, Monoid> min_left(int r, Predicate<Monoid> valid) {
            if (r == 0) return new Pair<>(0, new Monoid());

            r += size;

            Monoid monoid = new Monoid();
            do {
                for (r--; r > 1 && (r & 1) == 1; r >>= 1);

                Monoid m = Monoid.add(ST[r], monoid);
                if (!valid.test(m)) {
                    while (r < size) {
                        r = r << 1 | 1;

                        m = Monoid.add(ST[r], monoid);
                        if (valid.test(m)) {
                            monoid = m;
                            r--;
                        }
                    }
                    return new Pair<>(r + 1 - size, monoid);
                }

                monoid = m;
            } while ((r & -r) != r);

            return new Pair<>(0, monoid);
        }
    }
}