// Границы [l, r] с нуля. Построение и память O(n).
struct Manacher {
private:
    vi radii[2]; // 0 для нечётных, 1 для чётных
public:
    // Максимальные палиндромы длины > 1 по порядку центров.
    vector<pair<int, int>> odd, even;

    explicit Manacher(const string& s) {
        int n = sz(s);
        for (int gap = 0; gap <= 1; ++gap) {
            auto& radius = radii[gap];
            radius.resize(n);
            auto& segments = gap ? even : odd;
            int l = 0, r = -1;
            for (int i = 0; i < n; ++i) {
                int j = i + gap, k = 0;
                if (j <= r) // отражение j внутри [l, r]
                    k = min(r - j + 1, radius[l + (r - j)]);
                while (
                    i >= k && j + k < n && s[i - k] == s[j + k])
                    ++k;
                radius[i] = k;
                int a = i - k + 1, b = j + k - 1;
                if (a < b) segments.emplace_back(a, b);
                if (b > r) {
                    l = a;
                    r = b;
                }
            }
        }
    }

    // Центры i и (i, i+1) соответственно. Запросы O(1).
    int odd_len(int i) const { return 2 * radii[0][i] - 1; }
    int even_len(int i) const { return 2 * radii[1][i]; }
    // 0 <= l <= r < n.
    bool is_palindrome(int l, int r) const {
        int len = r - l + 1, mid = l + (r - l) / 2;
        return len <= (len % 2 ? odd_len(mid) : even_len(mid));
    }

    // Массивы по границам пусты до вызова build_bounds().
    vi start_len, end_len; // максимумы по обеим чётностям
    // Минимум учитывает длины > 1. 0 означает отсутствие.
    vi start_odd_min, start_odd_max;
    vi start_even_min, start_even_max;
    vi end_odd_min, end_odd_max;
    vi end_even_min, end_even_max;

    void build_bounds() { // O(n)
        fill_bounds(0, false, end_odd_min, end_odd_max);
        fill_bounds(1, false, end_even_min, end_even_max);
        fill_bounds(0, true, start_odd_min, start_odd_max);
        fill_bounds(1, true, start_even_min, start_even_max);
        int n = sz(radii[0]);
        start_len.resize(n);
        end_len.resize(n);
        for (int i = 0; i < n; ++i) {
            start_len[i] =
                max(start_odd_max[i], start_even_max[i]);
            end_len[i] = max(end_odd_max[i], end_even_max[i]);
        }
    }

private:
    // Для start обходим строку в обратном порядке.
    void fill_bounds(
        int gap, bool reversed, vi& shortest, vi& longest) {
        const vi& radius = radii[gap];
        int n = sz(radius);
        shortest.assign(n, 0);
        longest.assign(n, 1 - gap);
        deque<int> centers;
        auto last_right = [&](int c) {
            int i = reversed ? n - 1 - c - gap : c;
            return c + gap + radius[i] - 1;
        };
        for (int r = 1; r < n; ++r) {
            centers.push_back(r - 1);
            while (!centers.empty()
                && last_right(centers.front()) < r)
                centers.pop_front();
            while (!centers.empty()
                && last_right(centers.back()) < r)
                centers.pop_back();
            if (centers.empty()) continue;
            // Ближайший центр даёт минимум, дальний — максимум.
            int i = reversed ? n - 1 - r : r;
            shortest[i] = 2 * (r - centers.back()) + 1 - gap;
            longest[i] = 2 * (r - centers.front()) + 1 - gap;
        }
    }
};
