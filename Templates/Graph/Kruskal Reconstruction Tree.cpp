// Kruskal 重構樹: 點 0..n-1 是葉子, 每合併一條邊開一個新點
// val[lca(u, v)] = u, v 間所有路徑中「最大邊」的最小值 (瓶頸)
// up_to(u, x): 只走權重 <= x 的邊時 u 所在連通塊 = 該點的子樹
// 求最大邊最大化: 邊權改負, 或 sort 改由大到小
struct KRT {
    int n, cnt, LG = 1;
    vector<int> par, val, dep;
    vector<vector<int>> up;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
    KRT(int n, vector<array<int, 3>> e) // e: {w, u, v}
        : n(n), cnt(n), par(2 * n), val(2 * n, -INF), dep(2 * n) {
        iota(par.begin(), par.end(), 0);
        while((1 << LG) < 2 * n) LG++;
        up.assign(LG, vector<int>(2 * n));
        iota(up[0].begin(), up[0].end(), 0); // 根的父親是自己
        sort(e.begin(), e.end());
        for(auto [w, u, v] : e) {
            u = find(u), v = find(v);
            if(u == v) continue;
            int z = cnt++;
            val[z] = w, par[u] = par[v] = z;
            up[0][u] = up[0][v] = z;
        }
        for(int i = cnt - 1; i >= 0; i--) // 父親編號比較大
            dep[i] = up[0][i] == i ? 0 : dep[up[0][i]] + 1;
        for(int k = 1; k < LG; k++)
            for(int i = 0; i < cnt; i++)
                up[k][i] = up[k - 1][up[k - 1][i]];
    }
    int lca(int a, int b) { // 不連通回傳 -1
        if(find(a) != find(b)) return -1;
        if(dep[a] < dep[b]) swap(a, b);
        for(int k = LG - 1; k >= 0; k--)
            if(dep[a] - (1 << k) >= dep[b]) a = up[k][a];
        if(a == b) return a;
        for(int k = LG - 1; k >= 0; k--)
            if(up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    }
    int up_to(int u, int x) { // 最高且 val <= x 的祖先
        for(int k = LG - 1; k >= 0; k--)
            if(val[up[k][u]] <= x) u = up[k][u];
        return u;
    }
};
