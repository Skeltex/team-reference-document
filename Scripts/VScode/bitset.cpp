const int SZ = 6'250'001;

void solve() {
    vi pr(SZ);
    int n, w;
    cin >> n >> w;
    vi a(n);
    cin >> a;
    bitset<SZ> bt, dif;
    bt[0] = 1;
    for (int i = 0; i < n; ++i) {
        dif = bt ^ (bt | bt << a[i]);
        bt |= bt << a[i];
        int ch = dif._Find_first();
        while (ch != SZ) {
            pr[ch] = i + 1;
            ch = dif._Find_next(ch);
        }
    }
    if (!bt[w]) {
        cout << "NO" << nl;
        return;
    }
    cout << "YES" << nl;
    vi ans;
    int cur = pr[w], curs = w;
    while (cur) {
        ans.push_back(cur);
        curs -= a[cur - 1];
        cur = pr[curs];
    }
    cout << sz(ans) << nl;
    for (int i = sz(ans) - 1; i >= 0; --i)
        cout << ans[i] << ' ';
}
