// 1-based, 區間加值 / 區間賦值, 查詢 sum, min, max
// SegTree sg(n, a); (a 為 1-based, 可不給)
// sg.upd(l, r, v, is_asg); sg.qry(l, r).sum
struct SegTree {
    struct Node { int sum, mn, mx; };
    int n;
    vector<Node> t;
    vector<int> add, asg;
    vector<bool> has;
    SegTree(int n, const vector<int> &a = {})
        : n(n), t(4 * n), add(4 * n), asg(4 * n), has(4 * n) {
        build(1, 1, n, a);
    }
    static Node pull(Node a, Node b) {
        return {a.sum + b.sum, min(a.mn, b.mn),
                max(a.mx, b.mx)};
    }
    void build(int id, int l, int r, const vector<int> &a) {
        if(l == r) {
            int v = a.empty() ? 0 : a[l];
            t[id] = {v, v, v};
            return;
        }
        int m = (l + r) / 2;
        build(id * 2, l, m, a);
        build(id * 2 + 1, m + 1, r, a);
        t[id] = pull(t[id * 2], t[id * 2 + 1]);
    }
    void do_asg(int id, int len, int v) {
        t[id] = {v * len, v, v};
        asg[id] = v, has[id] = 1, add[id] = 0;
    }
    void do_add(int id, int len, int v) {
        t[id].sum += v * len, t[id].mn += v, t[id].mx += v;
        add[id] += v;
    }
    void push(int id, int l, int r) {
        int m = (l + r) / 2, L = id * 2, R = id * 2 + 1;
        int a = asg[id], d = add[id];
        if(has[id])
            do_asg(L, m - l + 1, a), do_asg(R, r - m, a);
        if(d) do_add(L, m - l + 1, d), do_add(R, r - m, d);
        has[id] = 0, add[id] = 0;
    }
    void upd(int ql, int qr, int v, bool is_asg,
             int id = 1, int l = 1, int r = -1) {
        if(r == -1) r = n;
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr) {
            if(is_asg) do_asg(id, r - l + 1, v);
            else do_add(id, r - l + 1, v);
            return;
        }
        push(id, l, r);
        int m = (l + r) / 2;
        upd(ql, qr, v, is_asg, id * 2, l, m);
        upd(ql, qr, v, is_asg, id * 2 + 1, m + 1, r);
        t[id] = pull(t[id * 2], t[id * 2 + 1]);
    }
    Node qry(int ql, int qr,
             int id = 1, int l = 1, int r = -1) {
        if(r == -1) r = n;
        if(ql <= l && r <= qr) return t[id];
        push(id, l, r);
        int m = (l + r) / 2;
        if(qr <= m) return qry(ql, qr, id * 2, l, m);
        if(ql > m) return qry(ql, qr, id * 2 + 1, m + 1, r);
        return pull(qry(ql, qr, id * 2, l, m),
                    qry(ql, qr, id * 2 + 1, m + 1, r));
    }
    // 線段樹二分: [ql, n] 中第一個 >= x 的位置, 沒有回傳 -1
    // 找 <= x 改用 mn; 找最後一個: 先走右子樹
    int first_ge(int ql, int x,
                 int id = 1, int l = 1, int r = -1) {
        if(r == -1) r = n;
        if(r < ql || t[id].mx < x) return -1;
        if(l == r) return l;
        push(id, l, r);
        int m = (l + r) / 2;
        int res = first_ge(ql, x, id * 2, l, m);
        return res != -1 ? res
                         : first_ge(ql, x, id * 2 + 1, m + 1, r);
    }
};
