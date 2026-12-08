struct BIT { // 1-based
    int n; vector<int> t;
    BIT(int n) : n(n), t(n + 1) {}
    void add(int i, int v) {
        for(; i <= n; i += i & -i) t[i] += v;
    }
    int qry(int i) {
        int r = 0;
        for(; i > 0; i -= i & -i) r += t[i];
        return r;
    }
    int qry(int l, int r) { return qry(r) - qry(l - 1); }
    // 最小的 p 使 qry(p) >= k (值皆非負), 不存在回傳 n + 1
    int kth(int k) {
        int p = 0;
        for(int b = 1 << __lg(n); b; b >>= 1)
            if(p + b <= n && t[p + b] < k) p += b, k -= t[p];
        return p + 1;
    }
};
// 區間加值 + 單點查詢: 對差分做 BIT
// [l, r] 加 v: add(l, v), add(r + 1, -v); a[i] = 原值 + qry(i)
// 區間加值 + 區間和: 兩個 BIT,
// sum(1..x) = (x + 1) * sum d[i] - sum i * d[i]
struct RangeBIT { // 1-based
    BIT b1, b2; // b1 存 d[i], b2 存 i * d[i]
    RangeBIT(int n) : b1(n + 1), b2(n + 1) {}
    void add(int l, int r, int v) { // [l, r] 每個加 v
        b1.add(l, v), b1.add(r + 1, -v);
        b2.add(l, v * l), b2.add(r + 1, -v * (r + 1));
    }
    int pre(int x) { return (x + 1) * b1.qry(x) - b2.qry(x); }
    int qry(int l, int r) { return pre(r) - pre(l - 1); }
};
