// Литерал i задаёт x[i], а ~i задаёт !x[i], 0 <= i < n.
// sat.add_or(~0, 1) добавляет (!x[0] || x[1]).
// solve() возвращает {true, значения 0/1} или {false, {}}.
// Алгоритм Косарайю. Время и память O(n + m) для m условий.
struct TwoSAT {
private:
    vvi g;
    static int id(int a) {
        return a >= 0 ? 2 * a : 2 * (~a) + 1;
    }

    vi finish_order() const {
        vi order, st, next(sz(g), -1);
        for (int s = 0; s < sz(g); ++s) {
            if (next[s] != -1) continue;
            next[s] = 0;
            st.push_back(s);
            while (!st.empty()) {
                int v = st.back();
                if (next[v] == sz(g[v])) {
                    order.push_back(v);
                    st.pop_back();
                } else {
                    int u = g[v][next[v]++];
                    if (next[u] != -1) continue;
                    next[u] = 0;
                    st.push_back(u);
                }
            }
        }
        return order;
    }

public:
    explicit TwoSAT(int n) : g(2 * n) {}

    void add_or(int a, int b) { // a || b
        a = id(a), b = id(b);
        g[a ^ 1].push_back(b);
        g[b ^ 1].push_back(a);
    }
    void imply(int a, int b) { add_or(~a, b); }
    void force(int a) { add_or(a, a); }

    pair<bool, vi> solve() const {
        vi order = finish_order(), comp(sz(g), -1), st;
        reverse(all(order));
        int cid = 0;
        for (int s : order) {
            if (comp[s] != -1) continue;
            comp[s] = cid;
            st.push_back(s);
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                // У ребра u -> v есть парное (v^1) -> (u^1).
                for (int w : g[v ^ 1]) {
                    int u = w ^ 1;
                    if (comp[u] != -1) continue;
                    comp[u] = cid;
                    st.push_back(u);
                }
            }
            ++cid;
        }
        // Номера компонент возрастают в топологическом порядке.
        vi value(sz(g) / 2);
        for (int i = 0; i < sz(value); ++i) {
            int pos = comp[2 * i], neg = comp[2 * i + 1];
            if (pos == neg) return {false, {}};
            value[i] = pos > neg;
        }
        return {true, move(value)};
    }
};
