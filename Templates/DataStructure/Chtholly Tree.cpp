// 珂朵莉樹 (ODT): 用 set 存值相同的連續段 [l, r] = v
// 需要「區間賦值」且資料隨機才保證快 (段數很快變少), 會被特意卡
// 操作 [l, r]: 先 split(r + 1) 再 split(l), 順序不能反
struct ODT {
    struct Node {
        int l, r;
        mutable int v;
        bool operator<(Node o) const { return l < o.l; }
    };
    set<Node> s;
    ODT(int n, const vector<int> &a) { // a[1..n]
        for(int i = 1; i <= n; i++) s.insert({i, i, a[i]});
        s.insert({n + 1, n + 1, 0}); // 哨兵
    }
    auto split(int x) { // 切成 [l, x-1], [x, r], 回傳後者
        auto it = s.lower_bound({x, 0, 0});
        if(it != s.end() && it->l == x) return it;
        --it;
        auto [l, r, v] = *it;
        s.erase(it), s.insert({l, x - 1, v});
        return s.insert({x, r, v}).first;
    }
    void assign(int l, int r, int v) {
        auto ed = split(r + 1), st = split(l);
        s.erase(st, ed), s.insert({l, r, v});
    }
    void add(int l, int r, int v) {
        auto ed = split(r + 1);
        for(auto it = split(l); it != ed; it++) it->v += v;
    }
    int kth(int l, int r, int k) { // 區間第 k 小 (1-based)
        auto ed = split(r + 1);
        vector<pair<int, int>> seg; // {值, 個數}
        for(auto it = split(l); it != ed; it++)
            seg.push_back({it->v, it->r - it->l + 1});
        sort(seg.begin(), seg.end());
        for(auto [v, c] : seg) if((k -= c) <= 0) return v;
        return -1;
    }
    // sum a[i]^x mod m, 需要 mpow
    int pow_sum(int l, int r, int x, int m) {
        auto ed = split(r + 1);
        int res = 0;
        for(auto it = split(l); it != ed; it++) {
            int len = it->r - it->l + 1;
            res = (res + mpow(it->v % m, x, m) * len) % m;
        }
        return res;
    }
};
