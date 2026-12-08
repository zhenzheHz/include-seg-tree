// 點編號 1..n, 先 init(i, a, w). 操作均攤 O(log n)
// a: 子樹查詢用的點權, w: 路徑查詢用的點權
// mx: splay 子樹 w 最大值, s: splay 子樹 + 虛子樹的 a 總和
// vs: 虛子樹 a 總和
struct LCT {
    int ch[MAXN][2], pa[MAXN], w[MAXN], mx[MAXN];
    int a[MAXN], s[MAXN], vs[MAXN]; bool rev[MAXN];
    void init(int i, int _a, int _w) {
        ch[i][0] = ch[i][1] = pa[i] = vs[i] = rev[i] = 0;
        a[i] = s[i] = _a, w[i] = mx[i] = _w;
    }
    bool isrt(int i) {
        return ch[pa[i]][0] != i && ch[pa[i]][1] != i;
    }
    void pull(int i) {
        s[i] = s[ch[i][0]] + s[ch[i][1]] + a[i] + vs[i];
        mx[i] = w[i];
        for(int c : ch[i]) if(c) mx[i] = max(mx[i], mx[c]);
    }
    void flip(int i) {
        if(i) swap(ch[i][0], ch[i][1]), rev[i] ^= 1;
    }
    void push(int i) {
        if(rev[i]) flip(ch[i][0]), flip(ch[i][1]), rev[i] = 0;
    }
    void rotate(int i) {
        int p = pa[i], g = pa[p];
        int d = ch[p][1] == i, c = ch[i][!d];
        if(!isrt(p)) ch[g][ch[g][1] == p] = i;
        pa[i] = g, ch[i][!d] = p, pa[p] = i, ch[p][d] = c;
        if(c) pa[c] = p;
        pull(p), pull(i);
    }
    void splay(int i) {
        static int stk[MAXN]; int top = 0;
        stk[top++] = i;
        for(int x = i; !isrt(x); x = pa[x])
            stk[top++] = pa[x];
        while(top) push(stk[--top]);
        while(!isrt(i)) {
            int p = pa[i], g = pa[p];
            bool same = (ch[p][1] == i) == (ch[g][1] == p);
            if(!isrt(p)) rotate(same ? p : i);
            rotate(i);
        }
    }
    void access(int i) {
        for(int last = 0; i; last = i, i = pa[i]) {
            splay(i);
            vs[i] += s[ch[i][1]] - s[last];
            ch[i][1] = last, pull(i);
        }
    }
    void makert(int i) { access(i), splay(i), flip(i); }
    // split 後 j 的 splay 即為 i~j 路徑
    void split(int i, int j) {
        makert(i), access(j), splay(j);
    }
    int findrt(int i) {
        access(i), splay(i);
        for(push(i); ch[i][0]; push(i)) i = ch[i][0];
        splay(i);
        return i;
    }
    bool connected(int i, int j) {
        return findrt(i) == findrt(j);
    }
    void link(int i, int j) { // 需不連通
        split(i, j), pa[i] = j, vs[j] += s[i], pull(j);
    }
    void cut(int i, int j) {
        split(i, j);
        if(ch[j][0] == i && !ch[i][1])
            ch[j][0] = pa[i] = 0, pull(j);
    }
    int path_max(int i, int j) { split(i, j); return mx[j]; }
    // 以 i 為根時 j 的子樹 a 總和
    int subtree(int i, int j) {
        split(i, j);
        return a[j] + vs[j];
    }
    void set_w(int i, int v) { splay(i), w[i] = v, pull(i); }
};
// 路徑合成 (例: 點上一次函數, 求 f_v(...f_u(x))): 存兩個方向的合成
// pull: fwd = R.fwd o v o L.fwd, bwd = L.bwd o v o R.bwd
// flip 時多 swap(fwd[i], bwd[i]); split(u, v) 後回傳 fwd[v]
