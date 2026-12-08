struct Trie {
    // cnt: 在這結尾的字串數, pas: 經過的字串數
    struct Node { int nxt[26] = {}, cnt = 0, pas = 0; };
    vector<Node> t = {Node()};
    void insert(const string &s) {
        int u = 0; t[0].pas++;
        for(char c : s) {
            int &v = t[u].nxt[c - 'a'];
            if(!v) v = t.size(), t.emplace_back();
            u = t[u].nxt[c - 'a'], t[u].pas++;
        }
        t[u].cnt++;
    }
    int find(const string &s) { // 回傳節點, 不存在回傳 -1
        int u = 0;
        for(char c : s)
            if(!(u = t[u].nxt[c - 'a'])) return -1;
        return u;
    }
    int count(const string &s) {
        int u = find(s); return u < 0 ? 0 : t[u].cnt;
    }
    int count_prefix(const string &s) {
        int u = find(s); return u < 0 ? 0 : t[u].pas;
    }
};
struct Trie01 { // 最大 xor
    vector<array<int, 2>> t = {{0, 0}};
    void insert(int x) {
        int u = 0;
        for(int i = 30; i >= 0; i--) {
            int b = x >> i & 1;
            if(!t[u][b]) t[u][b] = t.size(), t.push_back({});
            u = t[u][b];
        }
    }
    int max_xor(int x) { // 需先 insert 至少一個
        int u = 0, res = 0;
        for(int i = 30; i >= 0; i--) {
            int b = x >> i & 1;
            if(t[u][!b]) res |= 1LL << i, u = t[u][!b];
            else u = t[u][b];
        }
        return res;
    }
};
