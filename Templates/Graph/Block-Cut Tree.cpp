// 圓方樹 (bct 為森林): 圓點 1..n, 方點 n+1..n+sq
// 每個點雙連通分量一個方點. for(i) if(!dfn[i]) dfs(i);
// 點 c 是割點 <=> bct[c].size() >= 2
// 例: a 到 b 是否必經 c (a,b,c 相異) <=> c 在 bct 上 a-b 路徑上
//     <=> dis(a,c) + dis(c,b) == dis(a,b) (用 LCA 求距離)
int n, sq;
vector<int> g[MAXN], bct[MAXN * 2];
int dfn[MAXN], low[MAXN], stk[MAXN], top, timer;
void dfs(int cur) {
    dfn[cur] = low[cur] = ++timer, stk[top++] = cur;
    for(int nxt : g[cur]) {
        if(dfn[nxt])
            { low[cur] = min(low[cur], dfn[nxt]); continue; }
        dfs(nxt), low[cur] = min(low[cur], low[nxt]);
        if(low[nxt] >= dfn[cur]) {
            int id = n + ++sq, x;
            do {
                x = stk[--top];
                bct[id].push_back(x), bct[x].push_back(id);
            } while(x != nxt);
            bct[id].push_back(cur), bct[cur].push_back(id);
        }
    }
}
