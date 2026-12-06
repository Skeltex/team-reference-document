// 'a'..'z'. Поиск O(|s|), вставка амортизированно O(|s|).
struct Trie {
    struct Node {
        unsigned to[26]{}; // 0 означает отсутствие перехода
        int cnt = 0, cntEnd = 0;
    };
    vector<Node> nodes{1}; // корень имеет индекс 0

    // delta = -1 удаляет одно имеющееся вхождение.
    void add(const string& word, int delta = 1) {
        int v = 0;
        nodes[v].cnt += delta;
        for (char ch : word) {
            int c = ch - 'a';
            if (!nodes[v].to[c]) {
                nodes.emplace_back();
                nodes[v].to[c] = unsigned(nodes.size() - 1);
            }
            v = nodes[v].to[c];
            nodes[v].cnt += delta;
        }
        nodes[v].cntEnd += delta;
    }

    // Возвращает -1, если такого пути нет.
    int find_node(const string& prefix) const {
        int v = 0;
        for (char ch : prefix) {
            v = nodes[v].to[ch - 'a'];
            if (!v) return -1;
        }
        return v;
    }
    int count_with_prefix(const string& prefix) const {
        int v = find_node(prefix);
        return v == -1 ? 0 : nodes[v].cnt;
    }
    int count_exact(const string& word) const {
        int v = find_node(word);
        return v == -1 ? 0 : nodes[v].cntEnd;
    }
};
