// Tarjan SCC, 1-based. scc 編號 1..scc_cnt 為反拓樸序
// (先編號的是匯點)
vector<int> g[MAXN];
int dfn[MAXN], low[MAXN], scc[MAXN], stk[MAXN];
int top, timer, scc_cnt;
bool in_stk[MAXN];
void tarjan(int cur) {
    dfn[cur] = low[cur] = ++timer;
    stk[top++] = cur, in_stk[cur] = 1;
    for(int nxt : g[cur]) {
        if(!dfn[nxt])
            tarjan(nxt), low[cur] = min(low[cur], low[nxt]);
        else if(in_stk[nxt])
            low[cur] = min(low[cur], dfn[nxt]);
    }
    if(dfn[cur] == low[cur]) {
        int x; scc_cnt++;
        do {
            x = stk[--top];
            in_stk[x] = 0, scc[x] = scc_cnt;
        } while(x != cur);
    }
}
// for(int i = 1; i <= n; i++) if(!dfn[i]) tarjan(i);
