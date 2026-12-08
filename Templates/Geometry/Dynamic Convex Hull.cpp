// 動態加入直線 y = kx + m, 查詢某 x 的最大值, O(log n)
// 求最小值: 加入 (-k, -m), 答案取負
struct Line {
    mutable int k, m, p; // p: 此線為最大值的最右 x
    bool operator<(const Line &o) const { return k < o.k; }
    bool operator<(int x) const { return p < x; }
};
struct LineContainer : multiset<Line, less<>> {
    static int div(int a, int b) { // 向下取整
        return a / b - ((a ^ b) < 0 && a % b);
    }
    bool isect(iterator x, iterator y) {
        if(y == end()) return x->p = INF, 0;
        if(x->k == y->k) x->p = x->m > y->m ? INF : -INF;
        else x->p = div(y->m - x->m, x->k - y->k);
        return x->p >= y->p;
    }
    void add(int k, int m) {
        auto z = insert({k, m, 0}), y = z++, x = y;
        while(isect(y, z)) z = erase(z);
        if(x != begin() && isect(--x, y))
            isect(x, y = erase(y));
        while((y = x) != begin() && (--x)->p >= y->p)
            isect(x, erase(y));
    }
    int query(int x) { // 需非空
        auto l = *lower_bound(x);
        return l.k * x + l.m;
    }
};
