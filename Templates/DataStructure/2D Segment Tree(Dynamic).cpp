// 動態開點 2D 線段樹: 單點設值, 矩形查詢
// op 需有單位元 0 (例 gcd / sum)
// Seg2D sg(n, m); sg.set(x, y, v); sg.qry(x1, x2, y1, y2);
// 座標 [1,n] x [1,m]
struct Seg2D {
    struct Y { int32_t l, r; int v; };
    struct X { int32_t l, r, rt; };
    int n, m, root = 0;
    vector<Y> ty = {{0, 0, 0}}; vector<X> tx = {{0, 0, 0}};
    Seg2D(int n, int m) : n(n), m(m) {}
    static int op(int a, int b) { return gcd(a, b); }
    int updY(int p, int l, int r, int y, int v) {
        if(!p) p = ty.size(), ty.push_back({0, 0, 0});
        if(l == r) { ty[p].v = v; return p; }
        int mid = (l + r) / 2, c;
        if(y <= mid)
            c = updY(ty[p].l, l, mid, y, v), ty[p].l = c;
        else c = updY(ty[p].r, mid + 1, r, y, v), ty[p].r = c;
        ty[p].v = op(ty[ty[p].l].v, ty[ty[p].r].v);
        return p;
    }
    int qryY(int p, int l, int r, int ql, int qr) {
        if(!p || qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return ty[p].v;
        int mid = (l + r) / 2;
        return op(qryY(ty[p].l, l, mid, ql, qr),
                  qryY(ty[p].r, mid + 1, r, ql, qr));
    }
    int updX(int p, int l, int r, int x, int y, int v) {
        if(!p) p = tx.size(), tx.push_back({0, 0, 0});
        if(l < r) {
            int mid = (l + r) / 2, c;
            if(x <= mid) {
                c = updX(tx[p].l, l, mid, x, y, v);
                tx[p].l = c;
            } else {
                c = updX(tx[p].r, mid + 1, r, x, y, v);
                tx[p].r = c;
            }
            v = op(qryY(tx[tx[p].l].rt, 1, m, y, y),
                   qryY(tx[tx[p].r].rt, 1, m, y, y));
        }
        int c = updY(tx[p].rt, 1, m, y, v); tx[p].rt = c;
        return p;
    }
    int qryX(int p, int l, int r,
             int x1, int x2, int y1, int y2) {
        if(!p || x2 < l || r < x1) return 0;
        if(x1 <= l && r <= x2)
            return qryY(tx[p].rt, 1, m, y1, y2);
        int mid = (l + r) / 2;
        return op(qryX(tx[p].l, l, mid, x1, x2, y1, y2),
                  qryX(tx[p].r, mid + 1, r, x1, x2, y1, y2));
    }
    void set(int x, int y, int v) {
        root = updX(root, 1, n, x, y, v);
    }
    int qry(int x1, int x2, int y1, int y2) {
        return qryX(root, 1, n, x1, x2, y1, y2);
    }
};
