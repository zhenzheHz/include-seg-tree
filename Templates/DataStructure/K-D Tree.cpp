// 2D 最近點 (回傳平方距離), 建樹 O(n log n), 查詢期望 O(sqrt n)
// 若要排除自己: 在 query 中跳過距離為 0 的點
struct KDTree {
    vector<array<int, 2>> p;
    vector<array<int, 4>> bx; // bx: x1, x2, y1, y2
    KDTree(const vector<array<int, 2>> &pts)
        : p(pts), bx(pts.size()) {
        build(0, (int)p.size() - 1, 0);
    }
    void build(int l, int r, int d) {
        if(l > r) return;
        int m = (l + r) / 2;
        nth_element(p.begin() + l, p.begin() + m,
            p.begin() + r + 1,
            [&](auto &a, auto &b) { return a[d] < b[d]; });
        build(l, m - 1, d ^ 1), build(m + 1, r, d ^ 1);
        bx[m] = {p[m][0], p[m][0], p[m][1], p[m][1]};
        for(int c : {(l + m - 1) / 2, (m + 1 + r) / 2}) {
            if(c < l || c > r || c == m) continue;
            bx[m][0] = min(bx[m][0], bx[c][0]);
            bx[m][1] = max(bx[m][1], bx[c][1]);
            bx[m][2] = min(bx[m][2], bx[c][2]);
            bx[m][3] = max(bx[m][3], bx[c][3]);
        }
    }
    int box_dis(int m, int x, int y) {
        int dx = max({(int)0, bx[m][0] - x, x - bx[m][1]});
        int dy = max({(int)0, bx[m][2] - y, y - bx[m][3]});
        return dx * dx + dy * dy;
    }
    void query(int l, int r, int d, int x, int y, int &best) {
        if(l > r) return;
        int m = (l + r) / 2;
        if(box_dis(m, x, y) >= best) return;
        int dx = p[m][0] - x, dy = p[m][1] - y;
        best = min(best, dx * dx + dy * dy);
        bool left = (d ? y : x) < p[m][d];
        for(int k = 0; k < 2; k++) {
            if(left ^ k) query(l, m - 1, d ^ 1, x, y, best);
            else query(m + 1, r, d ^ 1, x, y, best);
        }
    }
    int nearest(int x, int y) {
        int best = INF;
        query(0, (int)p.size() - 1, 0, x, y, best);
        return best;
    }
};
