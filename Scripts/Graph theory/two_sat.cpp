// Литерал i задаёт x[i], а ~i задаёт !x[i], 0 <= i < n.
// sat.add_or(~0, 1) добавляет (!x[0] || x[1]).
// solve() возвращает {true, значения 0/1} или {false, {}}.
// Перед TwoSAT скопируйте scc() из scc_tarjan.cpp.
// Время и память O(n + m) для m условий.
struct TwoSAT {
private:
    vvi g;
    static int id(int a) {
        return a >= 0 ? 2 * a : 2 * (~a) + 1;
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
        vi comp = scc(g).second;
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
