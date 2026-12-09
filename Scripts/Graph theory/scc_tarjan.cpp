// Возвращает {число КСС, номер КСС каждой вершины}.
// Номера 0..k-1 идут в топологическом порядке.
pair<int, vi> scc(const vvi& g) {
    int n = sz(g), timer = 0, k = 0;
    vi tin(n, -1), low(n), next(n), comp(n, -1);
    vi dfs, active;
    auto enter = [&](int v) {
        tin[v] = low[v] = timer++;
        dfs.push_back(v);
        active.push_back(v);
    };
    for (int s = 0; s < n; ++s) {
        if (tin[s] != -1) continue;
        enter(s);
        while (!dfs.empty()) {
            int v = dfs.back();
            if (next[v] < sz(g[v])) {
                int u = g[v][next[v]++];
                if (tin[u] == -1) enter(u);
                else if (comp[u] == -1)
                    low[v] = min(low[v], tin[u]);
                continue;
            }
            dfs.pop_back();
            if (!dfs.empty()) {
                int p = dfs.back();
                low[p] = min(low[p], low[v]);
            }
            if (low[v] != tin[v]) continue;
            int u;
            do {
                u = active.back();
                active.pop_back();
                comp[u] = k;
            } while (u != v);
            ++k;
        }
    }
    // Тарьян завершает компоненты от стоков к истокам.
    for (int& c : comp) c = k - 1 - c;
    return {k, move(comp)};
}
