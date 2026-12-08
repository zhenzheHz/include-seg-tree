// 搭配 SCC. 變數 1..n, 點 i 代表 x_i, 點 i + n 代表 !x_i
int n;
int neg(int x) { return x > n ? x - n : x + n; }
void add_or(int a, int b) { // a or b
    g[neg(a)].push_back(b), g[neg(b)].push_back(a);
}
// a -> b 等價 add_or(neg(a), b); 強制 a 為真: add_or(a, a)
bool two_sat(vector<int> &ans) { // ans[i] = x_i 的值
    for(int i = 1; i <= 2 * n; i++) if(!dfn[i]) tarjan(i);
    ans.assign(n + 1, 0);
    for(int i = 1; i <= n; i++) {
        if(scc[i] == scc[i + n]) return false;
        ans[i] = scc[i] < scc[i + n];
    }
    return true;
}
